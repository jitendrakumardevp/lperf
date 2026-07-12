#include "common/PrintUtils.h"
#include <iomanip>
#include <iostream>

namespace {
std::string FormatBytes(uint64_t bytes) {

  std::ostringstream oss;

  oss << std::fixed << std::setprecision(2);
  if (bytes >= 1024 * 1024 * 1024) {
    double gb = static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);
    oss << gb << " GB";
  } else {
    double mb = static_cast<double>(bytes) / (1024.0 * 1024.0);

    oss << mb << " MB";
  }

  return oss.str();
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
  std::cout << "Total Memory : " << FormatBytes(info.memTotal * 1024) << '\n';
  std::cout << "Free Memory  : " << FormatBytes(info.memFree * 1024) << '\n';
  std::cout << "Available    : " << FormatBytes(info.memAvailable * 1024)
            << '\n';
  std::cout << "Buffers      : " << FormatBytes(info.buffers * 1024) << '\n';
  std::cout << "Cached       : " << FormatBytes(info.cached * 1024) << '\n';
  std::cout << "Swap Total   : " << FormatBytes(info.swapTotal * 1024) << '\n';
  std::cout << "Swap Free    : " << FormatBytes(info.swapFree * 1024) << '\n';
}

void PrintDiskInfo(const DiskInfo &info) {
  std::cout << "Linux Performance Toolkit (lperf)\n";
  std::cout << "=================================\n\n";
  std::cout << "Disk Information\n";
  std::cout << "--------------------\n";
  std::cout << "Mount Point        : " << info.mountPoint << '\n';
  std::cout << "Total Space        : " << FormatBytes(info.totalSpace) << '\n';
  std::cout << "Used Space         : " << FormatBytes(info.usedSpace) << '\n';
  std::cout << "Available Space    : " << FormatBytes(info.availableSpace)
            << '\n';
  std::cout << std::fixed << std::setprecision(2);
  std::cout << "Usage              : " << info.usedPercent << "%\n";
}
} // namespace lperf