from pathlib import Path
import logging

SCRIPT_DIR = Path(__file__).resolve().parent
PROJECT_ROOT = SCRIPT_DIR.parent
FIRMWARE_DIR = PROJECT_ROOT / "firmware"
UNIT_TESTS_DIR = PROJECT_ROOT / "firmware_unit_tests"
DOXYFILE = PROJECT_ROOT / "Doxyfile"
DOXYGEN_OUTPUT = PROJECT_ROOT / "doxygen_output"
