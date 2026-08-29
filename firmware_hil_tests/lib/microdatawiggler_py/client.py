"""Drive the target board over SWD via pyocd."""
import logging
import threading
from pathlib import Path

from .elf import ElfSymbolResolver, Symbol
from .recording import Recording, VariableRecorder
from .types import pack, unpack, unpack_array

DEFAULT_TARGET_TYPE = "stm32f103rc"

_LOG = logging.getLogger(__name__)


class MicroDataWiggler:
    """The board under test: flash it, reset it, read and write its variables.

        with MicroDataWiggler("firmware.elf") as wiggler:
            wiggler.load_firmware()
            count = wiggler.read_variable("s_imu_accelerometer_counter")
            wiggler.write_variable("some_flag", True)
    """

    def __init__(
        self,
        elf_path,
        target_type: str = DEFAULT_TARGET_TYPE,
        connect_mode: str = "attach",
        unique_id: str | None = None,
        frequency_hz: int | None = None,
    ):
        """`elf_path` is the firmware to load and to resolve variable names from.

        `connect_mode="attach"` leaves the running firmware alone; anything else
        halts or resets the core, defeating the point of a live read.
        `unique_id` picks a specific probe when more than one is plugged in.
        `frequency_hz` pins the SWD clock; the default is the fastest the probe
        offers.
        """
        self.elf_path = Path(elf_path)
        self._target_type = target_type
        self._connect_mode = connect_mode
        self._unique_id = unique_id
        self._frequency_hz = frequency_hz
        self._session = None
        self._target = None
        self._resolver = None
        self._clock_hz = frequency_hz
        self._lock = threading.RLock()
        self._recorder = None

    # -- session ---------------------------------------------------------
    def connect(self) -> "MicroDataWiggler":
        """Open a session with the probe and attach to the running target."""
        from pyocd.core.helpers import ConnectHelper

        self._session = ConnectHelper.session_with_chosen_probe(
            unique_id=self._unique_id,
            target_override=self._target_type,
            connect_mode=self._connect_mode,
            blocking=False,
            options={"frequency": self._frequency_hz} if self._frequency_hz else {},
        )
        if self._session is None:
            raise RuntimeError(
                "No debug probe found - is the ST-Link connected, and is anything else "
                "(a debug session, STM32_Programmer_CLI) holding it?"
            )
        self._session.open()
        self._target = self._session.board.target

        if self._frequency_hz is None:
            self._clock_hz = self._detect_probe_max_freq()
            self._session.probe.set_clock(self._clock_hz)

        info = self._get_probe_info()
        details = "\n".join(f"  {key}: {value}" for key, value in info.items())
        _LOG.info(f"Connected to the target\n{details}")
        return self

    def _detect_probe_max_freq(self) -> int:
        """The fastest SWD clock the probe offers, or the session's own default."""
        link = getattr(self._session.probe, "_link", None)
        if link is None:
            return self._session.options.get("frequency")
        try:
            _, supported_khz = link.get_com_frequencies(link.Protocol.SWD)
        except Exception:
            return self._session.options.get("frequency")
        return max(supported_khz) * 1000

    def _get_probe_info(self) -> dict:
        """What the probe and the target report about themselves."""
        probe = self._session.probe
        board = self._session.board
        target = board.target

        info = {
            "probe": f"{probe.product_name} ({probe.vendor_name})",
            "probe_id": probe.unique_id,
            "protocol": str(probe.wire_protocol).removeprefix("Protocol."),
            "swd_clock_hz": self._clock_hz,
            "target_type": board.target_type,
            "part_number": target.part_number,
        }
        info.update(self._get_stlink_info())
        for index, core in target.cores.items():
            info[f"core_{index}"] = f"{core.name} ({core.architecture.name})"
        for region in target.memory_map:
            info[region.name] = (
                f"{region.start:#010x}-{region.end:#010x} ({region.length // 1024} KiB)"
            )
        info["connect_mode"] = self._connect_mode
        info["elf"] = self.elf_path
        return info

    def _get_stlink_info(self) -> dict:
        """Probe firmware and target voltage, which only an ST-Link reports."""
        link = getattr(self._session.probe, "_link", None)
        if link is None:
            return {}

        info = {"probe_firmware": link.version_str}
        try:
            link.get_target_voltage()
            info["target_voltage_v"] = round(link.target_voltage, 2)
        except Exception:
            info["target_voltage_v"] = "unavailable"
        return info

    def disconnect(self) -> None:
        """Close the session, leaving the target as it is."""
        if self.is_recording:
            self.stop_recording()
        if self._session is not None:
            self._session.close()
        self._session = None
        self._target = None

    def __enter__(self) -> "MicroDataWiggler":
        return self.connect()

    def __exit__(self, *args) -> None:
        self.disconnect()

    @property
    def target(self):
        """The underlying pyocd target, for anything this wrapper doesn't cover."""
        if self._target is None:
            raise RuntimeError("Not connected. Call connect() first.")
        return self._target

    # -- the board -------------------------------------------------------
    def load_firmware(self, elf_path=None) -> None:
        """Flash the firmware onto the target and leave it running.

        The core is stopped first: programming a running target leaves its
        interrupts firing out of the flash being erased underneath them, which
        drags the write down from ~2s to ~30s.
        """
        from pyocd.flash.file_programmer import FileProgrammer

        path = Path(elf_path) if elf_path is not None else self.elf_path
        if not path.is_file():
            raise FileNotFoundError(f"No firmware to load: {path}")

        session = self._require_session()
        with self._lock:
            self.target.reset_and_halt()
            FileProgrammer(session).program(str(path), file_format="elf")
        if elf_path is not None:
            self.elf_path = path
        self._resolver = None
        self.reset_and_run()

    def reset_and_run(self) -> None:
        """Reset the target and let it run, as a power cycle would."""
        with self._lock:
            self.target.reset_and_halt()
            self.target.resume()

    def halt(self) -> None:
        """Stop the core where it stands."""
        with self._lock:
            self.target.halt()

    # -- variables -------------------------------------------------------
    @property
    def resolver(self) -> ElfSymbolResolver:
        """The ELF's DWARF symbols, read on first use."""
        if self._resolver is None:
            self._resolver = ElfSymbolResolver(self.elf_path)
        return self._resolver

    def resolve(self, name: str) -> Symbol:
        """The variable's address, C type, size and element count."""
        return self.resolver.resolve(name)

    def variable_names(self) -> list[str]:
        """Every variable the firmware exposes, sorted."""
        return self.resolver.names()

    def read_variable(self, name: str):
        """Read a named firmware variable as a Python value; arrays as a list."""
        symbol = self.resolve(name)

        with self._lock:
            if symbol.count != 1:
                data = bytes(self.target.read_memory_block8(symbol.address, symbol.size))
                return unpack_array(symbol.dtype, data, symbol.count)

            if symbol.size == 1:
                data = self.target.read8(symbol.address).to_bytes(1, "little")
            elif symbol.size == 2:
                data = self.target.read16(symbol.address).to_bytes(2, "little")
            elif symbol.size == 4:
                data = self.target.read32(symbol.address).to_bytes(4, "little")
            else:
                data = bytes(self.target.read_memory_block8(symbol.address, symbol.size))

        return unpack(symbol.dtype, data)

    def write_variable(self, name: str, value) -> None:
        """Write a named firmware variable; arrays take exactly `count` elements."""
        symbol = self.resolve(name)

        if symbol.count != 1:
            values = list(value)
            if len(values) != symbol.count:
                raise ValueError(f"{name!r} holds {symbol.count} elements, got {len(values)}")
            payload = b"".join(pack(symbol.dtype, v) for v in values)
            with self._lock:
                self.target.write_memory_block8(symbol.address, list(payload))
            return

        payload = pack(symbol.dtype, value)
        word = int.from_bytes(payload, "little")
        with self._lock:
            if symbol.size == 1:
                self.target.write8(symbol.address, word)
            elif symbol.size == 2:
                self.target.write16(symbol.address, word)
            elif symbol.size == 4:
                self.target.write32(symbol.address, word)
            else:
                self.target.write_memory_block8(symbol.address, list(payload))

    # -- recording -------------------------------------------------------
    @property
    def is_recording(self) -> bool:
        """Whether a recording is currently running."""
        return self._recorder is not None and self._recorder.is_recording

    def start_recording(self, names, interval_s: float = 0.0) -> None:
        """Start sampling the named variables on a background thread.

        `interval_s` paces the loop; the default samples as fast as the probe
        allows. Reads share the session lock with everything else, so writes and
        resets keep working while a recording runs. Names are resolved here, so
        an unknown one fails before the thread starts.
        """
        if self.is_recording:
            raise RuntimeError("Already recording. Call stop_recording() first.")

        names = tuple(names)
        for name in names:
            self.resolve(name)

        self._recorder = VariableRecorder(self.read_variable, names, interval_s)
        self._recorder.start()

    def stop_recording(self) -> Recording:
        """Stop the recording and return what it collected."""
        if self._recorder is None:
            raise RuntimeError("Not recording.")
        return self._recorder.stop()

    @property
    def last_recording(self) -> Recording | None:
        """The most recent recording, or None if there has not been one."""
        return self._recorder.recording if self._recorder is not None else None

    def _require_session(self):
        if self._session is None:
            raise RuntimeError("Not connected. Call connect() first.")
        return self._session
