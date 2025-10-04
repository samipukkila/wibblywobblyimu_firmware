#!/bin/bash


set -euo pipefail

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "Building firmware..."

pushd "${SCRIPT_DIR}/../firmware" > /dev/null

echo "Configuring CMake..."
cmake --preset Release

echo "Building firmware..."
cmake --build build --preset Release

echo "Firmware build completed successfully!"

popd > /dev/null

