#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug \
  -DPORT_ENABLE_SANITIZERS=ON -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build-sanitized --parallel 2
ctest --test-dir build-sanitized --output-on-failure
