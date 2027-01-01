#!/usr/bin/env bash
set -o errexit -o nounset -o pipefail

coverage="compile/sanitize/coverage"
rm --recursive --force "${coverage}"
tools/compile.sh sanitize

llvm-profdata merge --output="${coverage}/merged.profdata" "${coverage}"/*.profraw
report=(compile/sanitize/*.so --instr-profile="${coverage}/merged.profdata")
uncovered="$(llvm-cov export "${report[@]}" --summary-only src \
  | jq '.data[0].totals | [.branches, .functions, .lines, .regions] | map(.count - .covered) | add')"

if [[ "${uncovered}" != 0 ]]; then
  llvm-cov show "${report[@]}" --show-branches=count src
  echo "coverage: the tests must cover every line and branch of src"
  exit 1
fi
echo "coverage: 100 %"
