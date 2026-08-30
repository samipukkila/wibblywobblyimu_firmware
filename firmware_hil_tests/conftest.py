"""Shared configuration for the hardware-in-the-loop suites.

Two suites live side by side and share this configuration:

``dev_tests``   development tests, free to prod the firmware however they like
                (writing variables, flashing special builds, ...).
``prod_tests``  the acceptance suite. It observes the board only and never
                modifies the program under test.

Which suite runs is chosen by the ini file (``pytest -c pytest_dev.ini``),
which also decides where the report and the run log are written, so the two
suites never overwrite each other's results.

Every test's docstring summary becomes a Description column in the HTML
report, so the report says what each test checks without opening the source.
"""
import base64
import html
import inspect
import logging
import os
from pathlib import Path

import pytest

from lib.microdatawiggler_py import MicroDataWiggler

REPORT_NAME = "report.html"

# The firmware the wiggler flashes and resolves variable names from. Override
# with HIL_ELF to test a different build.
ELF_PATH = os.environ.get(
    "HIL_ELF",
    str(Path(__file__).resolve().parents[1] / "firmware" / "build" / "Debug" / "firmware.elf"),
)

# Serial number of the ST-Link to use, when more than one is plugged in.
PROBE_ID = os.environ.get("HIL_PROBE_ID") or None

def pytest_addoption(parser):
    parser.addini(
        "hil_results_dir",
        help="Where the HTML report and the run log are written, relative to rootdir.",
        default="results",
    )


_pending_artifacts = []


def pytest_configure(config):
    # pyocd narrates the whole ROM table and CPU discovery at INFO on every
    # connect, which would bury the values the tests log.
    logging.getLogger("pyocd").setLevel(logging.WARNING)

    results_dir = Path(config.rootpath) / config.getini("hil_results_dir")
    results_dir.mkdir(parents=True, exist_ok=True)
    # Produce a self-contained HTML report by default when pytest-html is
    # installed, without making it a hard dependency of running the suite.
    if config.pluginmanager.hasplugin("html") and not getattr(config.option, "htmlpath", None):
        config.option.htmlpath = str(results_dir / REPORT_NAME)
        config.option.self_contained_html = True


# -- the board ----------------------------------------------------------
@pytest.fixture(scope="session")
def wiggler():
    """The board over SWD, attached to without resetting or halting it.

    Attaching does not disturb the running firmware, so this is safe for both
    suites; flashing and resetting are left to whoever asks for them.
    """
    with MicroDataWiggler(ELF_PATH, unique_id=PROBE_ID) as wiggler:
        yield wiggler


@pytest.fixture
def results_dir(request) -> Path:
    """The directory this suite writes its report, log and plots into."""
    return Path(request.config.rootpath) / request.config.getini("hil_results_dir")


@pytest.fixture
def report_plot(results_dir):
    """Save a matplotlib figure and embed it in the HTML report."""
    import matplotlib

    matplotlib.use("Agg")
    from matplotlib import pyplot

    plots_dir = results_dir / "plots"
    plots_dir.mkdir(parents=True, exist_ok=True)

    def save(figure, name: str) -> Path:
        path = plots_dir / f"{name}.png"
        figure.savefig(path, dpi=120, bbox_inches="tight")
        pyplot.close(figure)
        _pending_artifacts.append((path, name))
        return path

    return save


# -- test descriptions in the HTML report -------------------------------
def _describe(item):
    """The test's docstring summary: everything up to the first blank line,
    collapsed onto one line so it fits a table cell."""
    doc = inspect.getdoc(getattr(item, "function", None)) or ""
    summary = doc.split("\n\n", 1)[0]
    return " ".join(summary.split())


@pytest.hookimpl(hookwrapper=True)
def pytest_runtest_makereport(item, call):
    outcome = yield
    report = outcome.get_result()
    report.description = _describe(item)
    if call.when != "setup" and _pending_artifacts:
        _attach(report, _pending_artifacts)
        _pending_artifacts.clear()


def _attach(report, artifacts):
    """Embed the plots as base64 images, keeping report.html self-contained."""
    try:
        from pytest_html import extras
    except ImportError:
        return
    report_extras = getattr(report, "extras", [])
    for path, name in artifacts:
        encoded = base64.b64encode(path.read_bytes()).decode("ascii")
        report_extras.append(extras.png(encoded, name=name))
    report.extras = report_extras


def pytest_html_results_table_header(cells):
    cells.insert(2, '<th class="sortable" data-column-type="description">Description</th>')


def pytest_html_results_table_row(report, cells):
    description = html.escape(getattr(report, "description", "") or "")
    cells.insert(2, f'<td class="col-description">{description}</td>')
