#!/bin/bash

set -e

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

pushd ${SCRIPT_DIR}/../firmware_unit_tests

cmake --preset Test
cmake --build build --preset Test
ctest --preset Test --output-on-failure --no-tests=error --output-junit results.xml

popd

