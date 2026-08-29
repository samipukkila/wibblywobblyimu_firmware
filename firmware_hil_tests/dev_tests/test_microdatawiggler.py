"""microdatawiggler-py against the real board: flash it, reset it, read and
write its variables.

A development test, not an acceptance one: it reflashes the target and writes
into the running firmware's memory, which is exactly what `prod_tests` must
never do.
"""
import time

# The status LED's pattern (hal/utils/src/status_led.c) is a one-byte enum that
# the firmware only writes once a second, so it is somewhere a write survives
# long enough to be read back.
PATTERN_VARIABLE = "current_pattern"
PATTERN_BLINK_FAST = 3

# The FreeRTOS tick: 1kHz, counting up from zero since the last reset. The
# status LED's own counter wraps every second, so it cannot tell a fresh boot
# from a wrap.
TICK_VARIABLE = "xTickCount"

# Incremented once per IMU sample, at 833Hz.
IMU_COUNTER_VARIABLE = "s_imu_accelerometer_counter"


def test_loads_firmware(wiggler):
    """The firmware under test is flashed onto the board and left running."""
    wiggler.load_firmware()
    time.sleep(0.2)

    assert wiggler.read_variable(TICK_VARIABLE) > 0, "firmware is not running after the load"


def test_resolves_a_variable(wiggler):
    """A variable name resolves to an address and its C type, from the ELF's DWARF info."""
    symbol = wiggler.resolve(IMU_COUNTER_VARIABLE)

    assert symbol.type == "uint8_t"
    assert symbol.size == 1
    assert symbol.count == 1
    assert 0x20000000 <= symbol.address < 0x20010000, f"not in SRAM: {symbol.address:#x}"


def test_reads_a_live_variable(wiggler):
    """A variable read while the board runs tracks the firmware's own progress."""
    first = wiggler.read_variable(TICK_VARIABLE)
    time.sleep(0.2)
    second = wiggler.read_variable(TICK_VARIABLE)

    assert second > first, f"{TICK_VARIABLE} did not advance: {first} -> {second}"


def test_reads_an_array_variable(wiggler):
    """An array variable reads back as a list of its elements."""
    symbol = wiggler.resolve("g_ImuPhysical_data")
    values = wiggler.read_variable("g_ImuPhysical_data")

    assert isinstance(values, list)
    assert len(values) == symbol.count


def test_writes_a_variable(wiggler):
    """A write lands in the running firmware's memory and reads back."""
    original = wiggler.read_variable(PATTERN_VARIABLE)
    try:
        wiggler.write_variable(PATTERN_VARIABLE, PATTERN_BLINK_FAST)
        assert wiggler.read_variable(PATTERN_VARIABLE) == PATTERN_BLINK_FAST
    finally:
        wiggler.write_variable(PATTERN_VARIABLE, original)


def test_resets_and_runs(wiggler):
    """A reset restarts the firmware: its counters start over and keep counting."""
    time.sleep(0.2)
    before = wiggler.read_variable(TICK_VARIABLE)

    wiggler.reset_and_run()
    time.sleep(0.1)
    after = wiggler.read_variable(TICK_VARIABLE)
    time.sleep(0.1)
    later = wiggler.read_variable(TICK_VARIABLE)

    assert after < before, f"{TICK_VARIABLE} did not restart: {before} -> {after}"
    assert later > after, f"firmware is not running after the reset: {after} -> {later}"


def test_records_variables(wiggler):
    """A recording collects timestamped samples of every variable it was given."""
    wiggler.start_recording([TICK_VARIABLE, IMU_COUNTER_VARIABLE])
    time.sleep(0.3)
    recording = wiggler.stop_recording()

    assert recording.names == (TICK_VARIABLE, IMU_COUNTER_VARIABLE)
    assert len(recording.samples) > 1

    timestamps = recording.timestamps
    assert timestamps == sorted(timestamps)
    assert 0.0 <= timestamps[0] < timestamps[-1] <= recording.duration_s
    for name in recording.names:
        assert len(recording.values(name)) == len(timestamps), (
            f"{name} does not have one value per timestamped round"
        )

    ticks = recording.values(TICK_VARIABLE)
    assert ticks[-1] > ticks[0], "the firmware did not advance during the recording"


def test_writes_while_recording(wiggler):
    """Writing a variable keeps working while a recording runs on its own thread."""
    original = wiggler.read_variable(PATTERN_VARIABLE)
    wiggler.start_recording([TICK_VARIABLE])
    try:
        wiggler.write_variable(PATTERN_VARIABLE, PATTERN_BLINK_FAST)
        assert wiggler.read_variable(PATTERN_VARIABLE) == PATTERN_BLINK_FAST
    finally:
        wiggler.write_variable(PATTERN_VARIABLE, original)
        recording = wiggler.stop_recording()

    assert len(recording.samples) > 1, "recording stalled while writing"


def test_keeps_the_last_recording(wiggler):
    """The last recording stays available after it has been stopped."""
    wiggler.start_recording([TICK_VARIABLE], interval_s=0.01)
    time.sleep(0.2)
    recording = wiggler.stop_recording()

    assert wiggler.last_recording is recording
    assert not wiggler.is_recording
    assert recording.started_at > 0
    assert recording.rate_hz > 0
