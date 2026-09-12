#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cxx=${CXX:-g++}
"$cxx" -std=c++23 -O2 -Wall -Wextra tests/math/stress.cpp -o "$build/stress"
"$build/stress" 20260912 | tee tests/math/results.txt
"$cxx" -std=c++23 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer tests/math/stress.cpp -o "$build/sanitize"
ASAN_OPTIONS=detect_leaks=0 "$build/sanitize" 817236 2>&1 | tee tests/math/sanitizer-results.txt
"$cxx" -std=c++23 -O2 tests/math/oracle_driver.cpp -o "$build/oracle"
python tests/math/oracle.py "$build/oracle" | tee tests/math/oracle-results.txt
"$cxx" -std=c++23 -O2 -include cassert tests/graph/test.cpp -o "$build/graph"
"$build/graph" > tests/math/graph-regression.txt 2>&1
"$cxx" -std=c++23 -O2 -include cassert tests/graph/test_short_lca.cpp -o "$build/lca"
"$build/lca" > tests/math/lca-regression.txt 2>&1
"$cxx" -std=c++23 -O2 -include cassert tests/data_structure/stress.cpp -o "$build/ds"
"$build/ds" 20260912 > tests/math/data-structure-regression.txt 2>&1
for header in math/*.hpp; do
    printf '#include "%s"\nint main() {}\n' "$header" > "$build/header.cpp"
    "$cxx" -std=c++23 -Wall -Wextra -I . -fsyntax-only "$build/header.cpp"
done

"$cxx" -std=c++17 -O2 -Wall -Wextra tests/math/stress.cpp -o "$build/cpp17"
"$build/cpp17" 20260912 > tests/math/cpp17-results.txt
