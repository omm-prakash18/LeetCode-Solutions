#!/usr/bin/env bash
# Syntax- and type-check every solution against the prelude.
fail=0; total=0
while IFS= read -r f; do
  total=$((total+1))
  extra=(); h="ci/node/$(basename "$f" | cut -c1-4).h"; [ -f "$h" ] && extra=(-include "$h")
  g++ -std=c++20 -fsyntax-only -include ci/leetcode_prelude.h "${extra[@]}" -x c++ "$f" || { echo "FAILED: $f"; fail=$((fail+1)); }
done < <(git ls-files '*.cpp')
echo "$((total-fail))/$total compiled"
[ "$fail" -eq 0 ]
