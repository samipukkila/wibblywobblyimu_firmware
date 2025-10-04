#!/bin/bash

set -euo pipefail

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "Checking code formatting..."

pushd "${SCRIPT_DIR}/.." > /dev/null

# Find all C/C++ source files, excluding generated code and third-party libraries
FILES=$(find . \( -iname "*.c" -o -iname "*.h" \) \
    -not -path "./firmware/cubemx/*" \
    -not -path "*/3rdparty/*" \
    -not -path "*/build/*" \
    -print0 | tr '\0' ' ')

if [ -z "$FILES" ]; then
    echo "No source files found to format."
    popd > /dev/null
    exit 0
fi

echo "Found files to check:"
echo "$FILES" | tr ' ' '\n'

echo "$FILES" | xargs clang-format --Werror --dry-run

echo "Code formatting check passed!"

popd > /dev/null
