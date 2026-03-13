#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"

void BM_Test1(benchmark::State& state) {
  for (auto _ : state) {
  }
}
BENCHMARK(BM_Test1);

void BM_Test2(benchmark::State& state) {
  for (auto _ : state) {
  }
}
BENCHMARK(BM_Test2);

void BM_Test3(benchmark::State& state) {
  for (auto _ : state) {
  }
}
BENCHMARK(BM_Test3);

int main(int argc, char** argv) {
  // Check if we are in list tests mode
  bool list_tests = false;
  bool json_format = false;
  for (int i = 0; i < argc; ++i) {
    if (std::string(argv[i]).find("--benchmark_list_tests") !=
        std::string::npos) {
      list_tests = true;
    }
    if (std::string(argv[i]).find("--benchmark_format=json") !=
        std::string::npos) {
      json_format = true;
    }
  }

  if (!list_tests || !json_format) {
    std::cerr << "ERROR: This test must be run with --benchmark_list_tests "
                 "and --benchmark_format=json\n";
    return -1;
  }

  benchmark::Initialize(&argc, argv);

  // Capture stdout
  std::streambuf* oldCoutStreamBuf = std::cout.rdbuf();
  std::ostringstream strCout;
  std::cout.rdbuf(strCout.rdbuf());

  const size_t returned_count = benchmark::RunSpecifiedBenchmarks();

  // Restore stdout
  std::cout.rdbuf(oldCoutStreamBuf);

  const std::string output = strCout.str();

  // Verify JSON format
  if (output.find("{\n") == std::string::npos) {
    std::cerr << "ERROR: Expected JSON object start not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("\"benchmarks\"") == std::string::npos) {
    std::cerr << "ERROR: Expected 'benchmarks' key not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("\"name\"") == std::string::npos) {
    std::cerr << "ERROR: Expected 'name' key not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("BM_Test1") == std::string::npos) {
    std::cerr << "ERROR: Expected BM_Test1 not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("BM_Test2") == std::string::npos) {
    std::cerr << "ERROR: Expected BM_Test2 not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("BM_Test3") == std::string::npos) {
    std::cerr << "ERROR: Expected BM_Test3 not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("]") == std::string::npos) {
    std::cerr << "ERROR: Expected array end not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  if (output.find("}") == std::string::npos) {
    std::cerr << "ERROR: Expected JSON object end not found\n";
    std::cerr << "Output: " << output << "\n";
    return -1;
  }

  // Verify all benchmarks are listed
  if (returned_count != 3) {
    std::cerr << "ERROR: Expected 3 benchmarks but got " << returned_count
              << "\n";
    return -1;
  }

  std::cout << "JSON list test passed!\n";
  std::cout << "Output:\n" << output << "\n";

  return 0;
}
