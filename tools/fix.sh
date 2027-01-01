#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

tools/lint.sh -fix || true
clang-format -i src/* tests/*.?pp
