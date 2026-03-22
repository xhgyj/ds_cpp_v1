#include <chrono>
#include <cstddef>
#include <iostream>
#include <random>

#include "ds/linear/vector.hpp"

namespace {

void bench_vector_push_back(std::size_t n) {
  ds::vector<int> v;
  v.reserve(n);

  auto start = std::chrono::steady_clock::now();
  for (std::size_t i = 0; i < n; ++i) {
    v.push_back(static_cast<int>(i));
  }
  auto end = std::chrono::steady_clock::now();

  auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
  std::cout << "vector push_back n=" << n << " elapsed_us=" << us << '\n';
}

}  // namespace

int main() {
  for (std::size_t n : {1'000u, 10'000u, 100'000u, 1'000'000u}) {
    bench_vector_push_back(n);
  }
  return 0;
}
