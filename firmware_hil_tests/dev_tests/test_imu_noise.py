"""Per-axis IMU noise against the LSM6DSR datasheet.

The board must be still: these measure the sensor at rest, so any vibration
reaching it shows up in the spectrum.

The datasheet quotes noise as a spectral *density* per axis, so that is what is
measured here: Welch's method gives the power spectral density of the axis at
rest, and its square root is the noise density in datasheet units - ug/sqrt(Hz)
for the accelerometer, mdps/sqrt(Hz) for the gyroscope. The figure compared
against the limit is the mean of that density over the band, following
https://mwrona.com/posts/imu-psd/.

The RMS of the samples is not the same thing and cannot be compared against the
datasheet: it is the noise density integrated over whatever bandwidth the sensor
happens to run at, so it moves with the ODR, and it counts rig vibration and
sensor noise alike. In the spectrum the two are told apart - vibration is peaks
at low frequency, sensor noise is the flat floor.

The samples come from the `g_test_*` variables the IMU task publishes one axis
per variable, so each read is a single atomic 32-bit transfer. All six axes are
recorded together in a single pass when the module starts; each test then only
analyses and plots its own axis.
"""
import logging
import math
import statistics
import time
from dataclasses import dataclass

import numpy as np
import pytest
from scipy import signal

# Longer than a single-axis recording needs, because every round now reads all
# six axes plus the counter, so the probe catches fewer IMU samples per second.
RECORD_SECONDS = 2.0

# Segment length for Welch's method: at ~880 samples/s a 0.5s recording splits
# into three half-overlapping segments, averaging out the per-bin variance while
# keeping the bins ~3.5Hz apart.
WELCH_SEGMENT = 256

# LSM6DSR datasheet, high-performance mode: the accelerometer's acceleration
# noise density at +-2g and the gyroscope's rate noise density at +-125dps.
ACCEL_NOISE_DENSITY_UG = 60.0
GYRO_NOISE_DENSITY_MDPS = 5.0

# The datasheet densities are typical, not maximum, and are quoted for the
# sensor on its own: this covers part-to-part spread and the vibration a bench
# rig picks up.
MARGIN = 2.0

G_IN_MS2 = 9.80665
DEG_IN_RAD = math.pi / 180.0

# Native firmware units to datasheet units: m/s^2 -> ug, rad/s -> mdps.
MS2_TO_UG = 1e6 / G_IN_MS2
RAD_S_TO_MDPS = 1e3 / DEG_IN_RAD

ACCEL_NOISE_LIMIT_UG = ACCEL_NOISE_DENSITY_UG * MARGIN
GYRO_NOISE_LIMIT_MDPS = GYRO_NOISE_DENSITY_MDPS * MARGIN

# Incremented by the IMU task each time it publishes a new set of g_test_*
# values, so a round that sees it change is a round holding a new sample.
SAMPLE_COUNTER = "g_test_sample_counter"

# axis, variable, datasheet density (typical, from the LSM6DSR datasheet), test
# limit (datasheet x MARGIN), native->datasheet unit scale, native unit, density unit.
AXES = [
    ("acceleration_x", "g_test_acceleration_x", ACCEL_NOISE_DENSITY_UG, ACCEL_NOISE_LIMIT_UG,
     MS2_TO_UG, "m/s^2", "ug"),
    ("acceleration_y", "g_test_acceleration_y", ACCEL_NOISE_DENSITY_UG, ACCEL_NOISE_LIMIT_UG,
     MS2_TO_UG, "m/s^2", "ug"),
    ("acceleration_z", "g_test_acceleration_z", ACCEL_NOISE_DENSITY_UG, ACCEL_NOISE_LIMIT_UG,
     MS2_TO_UG, "m/s^2", "ug"),
    ("angular_velocity_x", "g_test_angular_velocity_x", GYRO_NOISE_DENSITY_MDPS,
     GYRO_NOISE_LIMIT_MDPS, RAD_S_TO_MDPS, "rad/s", "mdps"),
    ("angular_velocity_y", "g_test_angular_velocity_y", GYRO_NOISE_DENSITY_MDPS,
     GYRO_NOISE_LIMIT_MDPS, RAD_S_TO_MDPS, "rad/s", "mdps"),
    ("angular_velocity_z", "g_test_angular_velocity_z", GYRO_NOISE_DENSITY_MDPS,
     GYRO_NOISE_LIMIT_MDPS, RAD_S_TO_MDPS, "rad/s", "mdps"),
]

_LOG = logging.getLogger("hil")


@dataclass(frozen=True)
class NoiseRecording:
    """One at-rest recording of every IMU axis, shared by the whole module."""

    recording: object
    sample_rate_hz: float


@pytest.fixture(scope="module")
def noise_recording(wiggler) -> NoiseRecording:
    """Record every IMU axis once, at rest, for all the tests to analyse.

    Every `g_test_*` axis and the sample counter are recorded together in a
    single pass, so the board is only sampled once no matter how many axes are
    checked. The counter also gives the IMU's real output data rate: the nominal
    rate is 833Hz, but the LSM6DSR's internal oscillator is only good to a few
    percent and the spectrum's frequency axis follows the real rate, so it is
    measured here rather than assumed.
    """
    variables = [variable for _, variable, *_ in AXES]
    wiggler.start_recording([*variables, SAMPLE_COUNTER])
    time.sleep(RECORD_SECONDS)
    recording = wiggler.stop_recording()

    counts = recording.values(SAMPLE_COUNTER)
    sample_rate_hz = (counts[-1] - counts[0]) / recording.duration_s
    _LOG.info(
        "IMU noise recording\n"
        f"  rounds: {len(recording.samples)}\n"
        f"  duration_s: {recording.duration_s:.2f}\n"
        f"  sample_rate_hz: {sample_rate_hz:.1f}\n"
        f"  nominal_hz: 833.0"
    )
    return NoiseRecording(recording, sample_rate_hz)


@pytest.mark.parametrize(
    "axis, variable, datasheet, limit, to_datasheet_units, unit, density_unit",
    AXES,
    ids=[axis for axis, *_ in AXES],
)
def test_axis_noise(
    report_plot, noise_recording, axis, variable, datasheet, limit, to_datasheet_units,
    unit, density_unit,
):
    """The axis' noise density at rest stays within the datasheet's figure."""
    recording = noise_recording.recording
    sample_rate_hz = noise_recording.sample_rate_hz

    series, skipped = _filter_duplicate_samples(recording, variable)

    frequencies, density = _noise_density(series, sample_rate_hz, to_datasheet_units)
    mean_density = float(density.mean())

    offset = statistics.mean(series)
    _LOG.info(
        f"IMU noise density, {axis}\n"
        f"  samples: {len(series)}\n"
        f"  rounds: {len(recording.samples)}\n"
        f"  skipped_samples: {skipped}\n"
        f"  sample_rate_hz: {sample_rate_hz:.1f}\n"
        f"  offset_{unit}: {offset:.5f}\n"
        f"  noise_density_{density_unit}/rtHz: {mean_density:.2f}\n"
        f"  median_density_{density_unit}/rtHz: {float(np.median(density)):.2f}\n"
        f"  datasheet_{density_unit}/rtHz: {datasheet:.2f}\n"
        f"  limit_{density_unit}/rtHz: {limit:.2f}\n"
        f"  headroom: {100.0 * (1.0 - mean_density / limit):.0f}%"
    )

    figure = _plot(axis, unit, density_unit, series, offset, sample_rate_hz,
                   frequencies, density, mean_density, datasheet, limit)
    report_plot(figure, f"noise_{axis}")

    assert mean_density <= limit, (
        f"{axis} noise density {mean_density:.2f} {density_unit}/rtHz "
        f"exceeds the {limit:.2f} {density_unit}/rtHz limit"
    )


def _filter_duplicate_samples(recording, variable):
    """One value per IMU sample, picked out with the firmware's sample counter.

    The probe reads several times faster than the IMU produces samples, so most
    rounds hold a value that was already recorded. The counter says which rounds
    hold a new one, without having to guess from the values themselves - two
    consecutive samples are occasionally identical, and those are real samples
    too.

    Returns the series and the number of samples the probe was too slow to
    catch, which would leave gaps in an otherwise evenly spaced series.
    """
    counts = recording.values(SAMPLE_COUNTER)
    values = recording.values(variable)

    series = [values[0]]
    skipped = 0
    for index in range(1, len(counts)):
        new_samples = counts[index] - counts[index - 1]
        if new_samples == 0:
            continue
        skipped += new_samples - 1
        series.append(values[index])
    return series, skipped


def _noise_density(series, sample_rate_hz, to_datasheet_units):
    """Noise spectral density per frequency bin, in datasheet units per sqrt(Hz).

    Welch detrends each segment, which is what takes gravity out of an
    accelerometer axis. The DC bin is dropped: it holds what the detrending
    removed, not noise.
    """
    frequencies, power = signal.welch(
        np.asarray(series),
        fs=sample_rate_hz,
        nperseg=min(WELCH_SEGMENT, len(series)),
        scaling="density",
    )
    above_dc = frequencies > 0
    return frequencies[above_dc], np.sqrt(power[above_dc]) * to_datasheet_units


def _plot(axis, unit, density_unit, series, offset, sample_rate_hz,
          frequencies, density, mean_density, datasheet, limit):
    """The samples themselves, and the noise density they add up to."""
    from matplotlib import pyplot

    figure, (time_plot, density_plot) = pyplot.subplots(2, 1, figsize=(10, 7))

    times = [index / sample_rate_hz for index in range(len(series))]
    time_plot.plot(times, [value - offset for value in series],
                   linewidth=0.7, color="#1f77b4", label="measured (mean removed)")
    time_plot.set_title(f"IMU noise: {axis}")
    time_plot.set_xlabel("time since start of recording (s)")
    time_plot.set_ylabel(f"deviation from mean ({unit})")
    time_plot.legend(loc="upper right", fontsize="small")
    time_plot.grid(alpha=0.3)

    density_plot.plot(frequencies, density, linewidth=0.8, color="#1f77b4",
                      label="measured density")
    density_plot.axhline(datasheet, color="#e6b800", linestyle="--",
                         label=f"datasheet {datasheet:.1f} {density_unit}/rtHz")
    density_plot.axhline(limit, color="#d62728", linestyle="--",
                         label=f"test limit {limit:.1f} {density_unit}/rtHz")
    density_plot.axhline(mean_density, color="#2ca02c", linestyle=":",
                         label=f"mean {mean_density:.1f} {density_unit}/rtHz")
    density_plot.set_xlabel("frequency (Hz)")
    density_plot.set_ylabel(f"noise density ({density_unit}/rtHz)")
    density_plot.set_ylim(bottom=0.0)
    density_plot.legend(loc="upper right", fontsize="small")
    density_plot.grid(alpha=0.3)

    figure.tight_layout()
    return figure
