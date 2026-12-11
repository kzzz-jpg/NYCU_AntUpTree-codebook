#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cxx=${CXX:-g++}
"$cxx" -std=c++23 -O2 -Wall -Wextra -I . tests/string/stress.cpp -o "$build/stress23"
"$build/stress23" 20261211 | tee tests/string/results.txt
"$cxx" -std=c++17 -O2 -Wall -Wextra -I . tests/string/stress.cpp -o "$build/stress17"
"$build/stress17" 817236 | tee tests/string/cpp17-results.txt
"$cxx" -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -I . tests/string/stress.cpp -o "$build/sanitize"
ASAN_OPTIONS=detect_leaks=0 "$build/sanitize" 31415926 2>&1 | tee tests/string/sanitizer-results.txt
for header in string/*.hpp; do
    printf '#include "%s"\nint main() {}\n' "$header" > "$build/header.cpp"
    "$cxx" -std=c++17 -Wall -Wextra -I . -fsyntax-only "$build/header.cpp"
    "$cxx" -std=c++23 -Wall -Wextra -I . -fsyntax-only "$build/header.cpp"
done
echo "Standalone header checks (C++17 & C++23): PASS"
