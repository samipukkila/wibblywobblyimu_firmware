#!/usr/bin/env python3
import logging
import subprocess
import sys
from ci_utils import UNIT_TESTS_DIR

logging.basicConfig(level=logging.INFO, format="%(message)s")

logging.info("Running unit tests...")
try:
    logging.info(f"Configuring unit tests in {UNIT_TESTS_DIR}")
    subprocess.run(["cmake", "--preset", "Test"], cwd=UNIT_TESTS_DIR, check=True)

    logging.info("Building unit tests...")
    subprocess.run(
        ["cmake", "--build", "build", "--preset", "Test"],
        cwd=UNIT_TESTS_DIR,
        check=True,
    )

    logging.info("Running tests...")
    subprocess.run(
        [
            "ctest",
            "--preset",
            "Test",
            "--output-on-failure",
            "--no-tests=error",
            "--output-junit",
            "results.xml",
        ],
        cwd=UNIT_TESTS_DIR,
        check=True,
    )
    logging.info("Unit tests completed successfully!")
except subprocess.CalledProcessError as e:
    logging.error(f"Unit tests failed with exit code {e.returncode}")
    sys.exit(e.returncode)
except Exception as e:
    logging.error(f"Unexpected error: {e}")
    sys.exit(1)
