"""Sample firmware variables on a background thread."""
import threading
import time
from dataclasses import dataclass, field
from typing import Any


@dataclass(frozen=True)
class Sample:
    """One round of reads: every recorded variable under a single timestamp.

    The variables in a round are read one after another, microseconds apart,
    and share the timestamp taken as the round began.
    """

    timestamp: float
    values: dict[str, Any]


@dataclass
class Recording:
    """The rounds one recording session collected."""

    started_at: float
    names: tuple[str, ...] = ()
    samples: list[Sample] = field(default_factory=list)
    duration_s: float = 0.0

    @property
    def timestamps(self) -> list[float]:
        """When each round was taken, in seconds from the start."""
        return [sample.timestamp for sample in self.samples]

    def values(self, name: str) -> list:
        """Just the values recorded for one variable, in order."""
        return [sample.values[name] for sample in self.samples]

    @property
    def rate_hz(self) -> float:
        """How often the variables were sampled."""
        if not self.duration_s:
            return 0.0
        return len(self.samples) / self.duration_s


class VariableRecorder:
    """Reads a set of variables in a loop until stopped.

    The reads go through the caller's `read` function, which is expected to
    serialise access to the probe so that the rest of the session keeps working
    while a recording runs.
    """

    def __init__(self, read, names, interval_s: float = 0.0):
        self._read = read
        self._names = tuple(names)
        self._interval_s = interval_s
        self._stop = threading.Event()
        self._thread = None
        self._recording = None
        self._started_monotonic = 0.0
        self._error = None

    @property
    def is_recording(self) -> bool:
        """Whether the sampling thread is running."""
        return self._thread is not None

    def start(self) -> None:
        """Begin sampling on a background thread."""
        if self._thread is not None:
            raise RuntimeError("Already recording. Call stop() first.")
        if not self._names:
            raise ValueError("Nothing to record: no variable names given.")

        self._recording = Recording(started_at=time.time(), names=self._names)
        self._error = None
        self._stop.clear()
        self._started_monotonic = time.monotonic()
        self._thread = threading.Thread(target=self._run, name="microdatawiggler", daemon=True)
        self._thread.start()

    def stop(self) -> Recording:
        """Stop sampling and return what was collected."""
        if self._thread is None:
            raise RuntimeError("Not recording.")

        self._stop.set()
        self._thread.join(timeout=10.0)
        self._recording.duration_s = time.monotonic() - self._started_monotonic
        self._thread = None

        if self._error is not None:
            raise self._error
        return self._recording

    @property
    def recording(self) -> Recording | None:
        """The last recording, still growing if one is running."""
        return self._recording

    def _run(self) -> None:
        try:
            while not self._stop.is_set():
                timestamp = time.monotonic() - self._started_monotonic
                values = {name: self._read(name) for name in self._names}
                self._recording.samples.append(Sample(timestamp, values))
                if self._interval_s:
                    self._stop.wait(self._interval_s)
        except Exception as error:
            self._error = error
