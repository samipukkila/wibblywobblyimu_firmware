#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
OUTPUT_DIR="$PROJECT_ROOT/firmware/base/generated"

python -m venv "$SCRIPT_DIR/.venv"
. "$SCRIPT_DIR/.venv/bin/activate"
pip install -r "$SCRIPT_DIR/requirements.txt"

python "$SCRIPT_DIR/base_gen.py" generate -m firmware/application/task_signal_conf.yaml -o "${OUTPUT_DIR}" --formatter "clang-format --style=file -i"
python "$SCRIPT_DIR/base_gen.py" graph -m firmware/application/task_signal_conf.yaml -o "${OUTPUT_DIR}/signal_graph/signal_graph.png"
