#!/usr/bin/env python3
import logging
import subprocess
import sys
from ci_utils import FIRMWARE_DIR

logging.basicConfig(level=logging.INFO, format="%(message)s")

logging.info("Building firmware...")
try:
    logging.info(f"Configuring CMake in {FIRMWARE_DIR}")
    subprocess.run(["cmake", "--preset", "Release"], cwd=FIRMWARE_DIR, check=True)

    logging.info("Building firmware...")
    subprocess.run(
        ["cmake", "--build", "build", "--preset", "Release"],
        cwd=FIRMWARE_DIR,
        check=True,
    )

    logging.info("Firmware build completed successfully!")
except subprocess.CalledProcessError as e:
    logging.error(f"Command failed with exit code {e.returncode}")
    sys.exit(e.returncode)
except Exception as e:
    logging.error(f"Unexpected error: {e}")
    sys.exit(1)
