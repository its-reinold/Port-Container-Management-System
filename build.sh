#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
command -v cmake >/dev/null 2>&1 || { echo "ERROR: CMake tidak ditemukan." >&2; exit 1; }
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build --parallel 2
printf '\nBUILD SUCCESS: build/port_console\n'
