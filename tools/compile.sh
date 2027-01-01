#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

preset="${1}"
shift

cmake --preset "${preset}" > /dev/null
cmake --build --preset "${preset}"
ctest --preset "${preset}" "$@"
