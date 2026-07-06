#include "common/PrintUtils.h"
#include <iostream>

namespace lperf {
void PrintCpuInfo(const CpuInfo &info) {
  std::cout << "User		:" << info.user << '\n';
  std::cout << "Nice		:" << info.nice << '\n';
  std::cout << "System		:" << info.system << '\n';
  std::cout << "Idle		:" << info.idle << '\n';
  std::cout << "Iowait		:" << info.iowait << '\n';
  std::cout << "Irq		:" << info.irq << '\n';
  std::cout << "Softirq		:" << info.softirq << '\n';
  std::cout << "Steal		:" << info.steal << '\n';
  std::cout << "Guest		:" << info.guest << '\n';
  std::cout << "GuestNice	:" << info.guestNice << '\n';
}
} // namespace lperf