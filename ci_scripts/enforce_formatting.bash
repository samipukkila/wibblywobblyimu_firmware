#!/bin/bash

set -e

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

pushd ${SCRIPT_DIR}/..

FILES=$(find ./firmware \( -iname "*.c" -o -iname "*.h" \) -not -path "./firmware/cubemx/*" -not -path "*/3rdparty/*" -not -path "*/build/*")

echo $FILES | xargs clang-format --style=file:.clang-format --Werror --dry-run

popd
