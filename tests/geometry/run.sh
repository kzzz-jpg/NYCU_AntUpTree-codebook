#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cxx=${CXX:-g++}
"$cxx" -std=c++23 -O2 -Wall -Wextra tests/geometry/stress.cpp -o "$build/stress"
"$build/stress" 20260912 | tee tests/geometry/results.txt
"$cxx" -std=c++17 -O2 -Wall -Wextra tests/geometry/stress.cpp -o "$build/cpp17"
"$build/cpp17" 817236 | tee tests/geometry/cpp17-results.txt
"$cxx" -std=c++23 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer tests/geometry/stress.cpp -o "$build/sanitize"
ASAN_OPTIONS=detect_leaks=0 "$build/sanitize" 31415926 2>&1 | tee tests/geometry/sanitizer-results.txt
for header in geometry/*.hpp; do
    printf '#include "%s"\nint main() {}\n' "$header" > "$build/header.cpp"
    "$cxx" -std=c++17 -Wall -Wextra -I . -fsyntax-only "$build/header.cpp"
done
