#!/usr/bin/env python3
import logging
import subprocess
import sys
from ci_utils import PROJECT_ROOT, DOXYFILE

logging.basicConfig(level=logging.INFO, format="%(message)s")

logging.info("Generating documentation...")

if not DOXYFILE.exists():
    logging.error("Error: Doxyfile not found in project root!")
    sys.exit(1)

try:
    subprocess.run(["doxygen", str(DOXYFILE)], cwd=PROJECT_ROOT, check=True)
    logging.info("Documentation generated successfully in doxygen_output/")
except subprocess.CalledProcessError as e:
    logging.error(f"Doxygen failed with exit code {e.returncode}")
    sys.exit(e.returncode)
