#!/usr/bin/env bash
# Syntax- and type-check every solution against the prelude.
fail=0; total=0
while IFS= read -r f; do
  total=$((total+1))
  g++ -std=c++20 -fsyntax-only -include ci/leetcode_prelude.h -x c++ "$f" || { echo "FAILED: $f"; fail=$((fail+1)); }
done < <(git ls-files '*.cpp')
echo "$((total-fail))/$total compiled"
[ "$fail" -eq 0 ]
