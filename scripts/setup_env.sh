#!/usr/bin/env bash
set -euo pipefail

log() {
  printf "\n[%s] %s\n" "$1" "$2"
}

die() {
  printf "[ERROR] %s\n" "$1" >&2
  exit 1
}

require_cmd() {
  command -v "$1" >/dev/null 2>&1 || die "Missing required command: $1"
}

version_ge() {
  # Usage: version_ge <current> <minimum>
  # return 0 when current >= minimum
  local current="$1"
  local minimum="$2"
  [ "$(printf "%s\n%s\n" "$minimum" "$current" | sort -V | tail -n1)" = "$current" ]
}

check_platform() {
  log "Check" "Checking platform prerequisites"

  [ "$(uname -s)" = "Linux" ] || die "This script only supports Linux/WSL."
  require_cmd apt-get
  require_cmd sudo

  if [ -f /etc/os-release ]; then
    # shellcheck disable=SC1091
    . /etc/os-release
    if [ "${ID:-}" != "ubuntu" ] || [ "${VERSION_ID:-}" != "22.04" ]; then
      printf "[WARN] Recommended target is Ubuntu 22.04. Current: %s %s\n" "${ID:-unknown}" "${VERSION_ID:-unknown}" >&2
      printf "[WARN] Continue anyway...\n" >&2
    fi
  else
    printf "[WARN] /etc/os-release not found; cannot verify distro version. Continue anyway...\n" >&2
  fi
}

install_deps() {
  log "Install" "Installing system dependencies via apt"

  sudo apt-get update
  sudo apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    git \
    pkg-config \
    ca-certificates
}

check_cmake() {
  log "Check" "Validating CMake version >= 3.20"

  require_cmd cmake
  local cmake_ver
  cmake_ver="$(cmake --version | awk "NR==1 {print \$3}")"

  if ! version_ge "$cmake_ver" "3.20"; then
    die "CMake version ${cmake_ver} is too old. Need >= 3.20"
  fi

  printf "[Check] CMake version OK: %s\n" "$cmake_ver"
}

check_cpp20() {
  log "Check" "Validating g++ and C++20 support"

  require_cmd g++

  local tmp_src
  local tmp_bin
  tmp_src="$(mktemp /tmp/ds_cpp_v1_cxx20_XXXXXX.cpp)"
  tmp_bin="$(mktemp /tmp/ds_cpp_v1_cxx20_XXXXXX.out)"

  cat > "$tmp_src" << "EOT"
int main() { return 0; }
EOT

  if ! g++ -std=c++20 "$tmp_src" -o "$tmp_bin" >/dev/null 2>&1; then
    rm -f "$tmp_src" "$tmp_bin"
    die "g++ exists but C++20 compile test failed"
  fi

  rm -f "$tmp_src" "$tmp_bin"
  printf "[Check] g++ C++20 support OK\n"
}

configure_build_test() {
  local build_dir="build"

  log "Configure" "Running CMake configure"
  cmake -S . -B "$build_dir" -G Ninja -DDS_BUILD_TESTS=ON -DDS_BUILD_BENCH=ON

  log "Build" "Building targets"
  cmake --build "$build_dir" -j "$(nproc)"

  log "Test" "Running CTest"
  ctest --test-dir "$build_dir" --output-on-failure
}

main() {
  check_platform
  install_deps
  check_cmake
  check_cpp20
  configure_build_test
  log "Done" "Environment setup completed successfully"
}

main "$@"
