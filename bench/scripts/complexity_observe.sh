#!/usr/bin/env bash
set -euo pipefail

build_dir="${1:-build}"

cmake -S . -B "${build_dir}" -DDS_BUILD_TESTS=ON -DDS_BUILD_BENCH=ON
cmake --build "${build_dir}" -j
"${build_dir}/bench/ds_bench"
