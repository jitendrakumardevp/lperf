#include "common/Help.h"
#include <iostream>

namespace lperf {

void PrintHelp() {
  std::cout << "Linux Performance Toolkit (lperf)\n\n";
  std::cout << "Usage:\n";
  std::cout << "  lperf <command> [options]\n\n";
  std::cout << "Commands:\n";
  std::cout << "  cpu     Show current CPU usage\n";
  std::cout << "  mem     Show memory usage\n";
  std::cout << "  disk    Show disk usage\n\n";
  std::cout << "Global Options:\n";
  std::cout << " -h, --help      Show this help message\n";
  std::cout << " --version       Show application version\n\n";
  std::cout << "CPU Options:\n";
  std::cout << " --watch     Continuously monitor CPU usage\n";
  std::cout << " --per-core  Show CPU usage per core\n";
  std::cout << "\nExamples:\n";
  std::cout << "  lperf cpu\n";
  std::cout << "  lperf cpu --watch\n";
  std::cout << "  lperf cpu --per-core\n";
  std::cout << "  lperf cpu --per-core --watch\n";
  std::cout << "  lperf --version\n";
  std::cout << "  lperf -h\n\n";
}
} // namespace lperf