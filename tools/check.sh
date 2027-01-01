#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

tools/parallel.sh tools/format.sh tools/lint.sh "tools/compile.sh release" "tools/compile.sh gcc" tools/coverage.sh
