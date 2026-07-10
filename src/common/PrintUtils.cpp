#include "common/PrintUtils.h"
#include <iostream>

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
} // namespace lperf