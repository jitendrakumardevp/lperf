#include <fstream>
#include <iostream>
#include <memory/MemoryMonitor.h>
#include <sstream>

namespace {
constexpr const char *kProcMemInfoPath = "/proc/meminfo";
}

namespace lperf {

MemoryInfo MemoryMonitor::Collect() const {

  MemoryInfo info{};

  std::ifstream file(kProcMemInfoPath);
  std::string line;
  if (!file) {
    return info;
  }

  while (std::getline(file, line)) {
    std::istringstream iss(line);
    std::string key;
    std::string unit;
    uint64_t value;
    if (!(iss >> key >> value >> unit)) {
      continue;
    }

    if (key == "MemTotal:") {
      info.memTotal = value;
    } else if (key == "MemFree:") {
      info.memFree = value;
    } else if (key == "MemAvailable:") {
      info.memAvailable = value;
    } else if (key == "Buffers:") {
      info.buffers = value;
    } else if (key == "Cached:") {
      info.cached = value;
    } else if (key == "SwapTotal:") {
      info.swapTotal = value;
    } else if (key == "SwapFree:") {
      info.swapFree = value;
    }
  }

  //   std::cout << info.memTotal << '\n';
  //   std::cout << info.memFree << '\n';
  //   std::cout << info.memAvailable << '\n';
  //   std::cout << info.buffers << '\n';
  //   std::cout << info.cached << '\n';
  //   std::cout << info.swapTotal << '\n';
  //   std::cout << info.swapFree << '\n';

  return info;
}

} // namespace lperf