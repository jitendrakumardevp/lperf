#include "common/PrintUtils.h"
#include <iomanip>
#include <iostream>

namespace {
std::string FormatMemory(uint64_t kiloBytes) {

  std::ostringstream oss;

  oss << std::fixed << std::setprecision(2);
  if (kiloBytes >= 1024 * 1024) {
    double gb = static_cast<double>(kiloBytes) / (1024.0 * 1024.0);
    oss << gb << " GB";
  } else {
    double mb = static_cast<double>(kiloBytes) / (1024.0);

    oss << mb << " MB";
  }

  std::string text = oss.str();
  return text;
}
} // namespace

namespace lperf {
void PrintCpuInfo(const CpuInfo &info) {
  std::cout << "CPU Statistics\n";
  std::cout << "--------------\n";
  std::cout << "User        : " << info.user << '\n';
  std::cout << "Nice        : " << info.nice << '\n';
  std::cout << "System      : " << info.system << '\n';
  std::cout << "Idle        : " << info.idle << '\n';
  std::cout << "I/O Wait    : " << info.iowait << '\n';
  std::cout << "IRQ         : " << info.irq << '\n';
  std::cout << "Soft IRQ    : " << info.softirq << '\n';
  std::cout << "Steal       : " << info.steal << '\n';
  std::cout << "Guest       : " << info.guest << '\n';
  std::cout << "Guest Nice  : " << info.guestNice << '\n';
}
void PrintMemoryInfo(const MemoryInfo &info) {
  std::cout << "Linux Performance Toolkit (lperf)\n";
  std::cout << "=================================\n\n";
  std::cout << "Memory Information\n";
  std::cout << "------------------\n";
  std::cout << "Total Memory : " << FormatMemory(info.memTotal) << '\n';
  std::cout << "Free Memory  : " << FormatMemory(info.memFree) << '\n';
  std::cout << "Available    : " << FormatMemory(info.memAvailable) << '\n';
  std::cout << "Buffers      : " << FormatMemory(info.buffers) << '\n';
  std::cout << "Cached       : " << FormatMemory(info.cached) << '\n';
  std::cout << "Swap Total   : " << FormatMemory(info.swapTotal) << '\n';
  std::cout << "Swap Free    : " << FormatMemory(info.swapFree) << '\n';
}
} // namespace lperf