#!/usr/bin/env python3
import logging
import subprocess
import sys
from ci_utils import FIRMWARE_DIR
import re

logging.basicConfig(level=logging.INFO, format="%(message)s")

logging.info("Checking code formatting...")

exclude = [
    "firmware/cubemx",
    "3rdparty",
    "build",
]
files = []
for ext in ("*.c", "*.h"):
    for f in FIRMWARE_DIR.rglob(ext):
        if not any(re.search(pattern, str(f)) for pattern in exclude):
            files.append(str(f))

if not files:
    logging.info("No source files found to format.")
    sys.exit(0)

logging.info("Found files to check:")
for f in files:
    logging.info(f)

try:
    subprocess.run(["clang-format", "--Werror", "--dry-run", *files], check=True)
    logging.info("Code formatting check passed!")
except subprocess.CalledProcessError as e:
    logging.error(f"Formatting check failed with exit code {e.returncode}")
    sys.exit(e.returncode)
