#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

tools/compile.sh release
cmake --install compile/release --prefix plugins --strip
