#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#include "benchmark/benchmark_api.h"

namespace {

void BM_First(benchmark::State& state) {
  for (auto _ : state) {
  }
}
BENCHMARK(BM_First);

void BM_Second(benchmark::State& state) {
  for (auto _ : state) {
  }
}
BENCHMARK(BM_Second);

void BM_Third(benchmark::State& state) {
  for (auto _ : state) {
  }
}
BENCHMARK(BM_Third);

}  // end namespace

int main(int argc, char** argv) {
  benchmark::MaybeReenterWithoutASLR(argc, argv);

  bool list_only = false;
  bool json_format = false;
  for (int i = 0; i < argc; ++i) {
    list_only |= std::string(argv[i]).find("--benchmark_list_tests") !=
                 std::string::npos;
    json_format |= std::string(argv[i]).find("--benchmark_format=json") !=
                   std::string::npos;
  }

  benchmark::Initialize(&argc, argv);

  if (list_only && json_format) {
    std::cout << "JSON list mode detected\n";
  }

  const size_t returned_count = benchmark::RunSpecifiedBenchmarks();

  if (argc == 2) {
    std::stringstream ss(argv[1]);
    size_t expected_return = 0;
    ss >> expected_return;

    if (returned_count != expected_return) {
      std::cerr << "ERROR: Expected " << expected_return
                << " tests to match the filter but returned_count = "
                << returned_count << '\n';
      return 1;
    }
  }

  return 0;
}
