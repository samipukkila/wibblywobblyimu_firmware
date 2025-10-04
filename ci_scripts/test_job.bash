#!/bin/bash

set -euo pipefail

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "Running unit tests..."

pushd "${SCRIPT_DIR}/../firmware_unit_tests" > /dev/null

echo "Configuring unit tests..."
cmake --preset Test

echo "Building unit tests..."
cmake --build build --preset Test

echo "Running tests..."
ctest --preset Test --output-on-failure --no-tests=error --output-junit results.xml

echo "Unit tests completed successfully!"

popd > /dev/null

