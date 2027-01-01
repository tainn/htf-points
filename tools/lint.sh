#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

cmake --preset sanitize -B compile/lint > /dev/null
run-clang-tidy -quiet -p compile/lint "$@"
