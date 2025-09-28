#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
OUTPUT_DIR="$PROJECT_ROOT/firmware/3rdparty/cantools_generated"

python -m venv "$SCRIPT_DIR/.venv"
. "$SCRIPT_DIR/.venv/bin/activate"
pip install -r "$SCRIPT_DIR/requirements.txt"

mkdir -p "$OUTPUT_DIR"
python "$SCRIPT_DIR/generate_dbc.py" "${OUTPUT_DIR}/wibbly_wobbly_imu_can.dbc"
python -m cantools generate_c_source --use-float -o "$OUTPUT_DIR" "${OUTPUT_DIR}/wibbly_wobbly_imu_can.dbc"
