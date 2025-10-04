#!/bin/bash

set -euo pipefail

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "Generating documentation..."

pushd "${SCRIPT_DIR}/.." > /dev/null

if [ ! -f "Doxyfile" ]; then
    echo "Error: Doxyfile not found in project root!"
    exit 1
fi

doxygen Doxyfile

echo "Documentation generated successfully in doxygen_output/"

popd > /dev/null
