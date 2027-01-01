#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

clang-format --dry-run --Werror src/* tests/*.?pp
