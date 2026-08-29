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
import html
import inspect
from pathlib import Path

import pytest

REPORT_NAME = "report.html"

def pytest_addoption(parser):
    parser.addini(
        "hil_results_dir",
        help="Where the HTML report and the run log are written, relative to rootdir.",
        default="results",
    )


def pytest_configure(config):
    results_dir = Path(config.rootpath) / config.getini("hil_results_dir")
    results_dir.mkdir(parents=True, exist_ok=True)
    # Produce a self-contained HTML report by default when pytest-html is
    # installed, without making it a hard dependency of running the suite.
    if config.pluginmanager.hasplugin("html") and not getattr(config.option, "htmlpath", None):
        config.option.htmlpath = str(results_dir / REPORT_NAME)
        config.option.self_contained_html = True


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
    outcome.get_result().description = _describe(item)


def pytest_html_results_table_header(cells):
    cells.insert(2, '<th class="sortable" data-column-type="description">Description</th>')


def pytest_html_results_table_row(report, cells):
    description = html.escape(getattr(report, "description", "") or "")
    cells.insert(2, f'<td class="col-description">{description}</td>')
