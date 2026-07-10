#include "common/Help.h"
#include <iostream>

namespace lperf {

void PrintHelp() {
  std::cout << "Linux Performance Toolkit (lperf)\n\n";
  std::cout << "Usage:\n";
  std::cout << "  lperf <command> [options]\n";
  std::cout << "Commands:\n";
  std::cout << "  cpu     Show CPU usage\n";
  std::cout << "  mem     Show memory usage\n";
  std::cout << "  disk    Show disk usage\n";
  std::cout << "Options:\n";
  std::cout << "  -h, --help      Show this help message\n";
  std::cout << "  --version       Show application version\n";

  std::cout << "\nExamples:\n";
  std::cout << "  lperf cpu\n";
  std::cout << "  lperf cpu --watch\n";
  std::cout << "  lperf --version\n";
  std::cout << "  lperf --help \n";
  std::cout << "  lperf -h\n";
}
} // namespace lperf