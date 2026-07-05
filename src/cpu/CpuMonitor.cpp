#include <cpu/CpuMonitor.h>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
constexpr const char *kProcStatPath = "/proc/stat";
}

namespace lperf {

CpuInfo CpuMonitor::Collect() const {
  CpuInfo info{};
  std::ifstream file(kProcStatPath);

  if (!file) {
    return {};
  }
  std::string line;
  if (!std::getline(file, line)) {
    return {};
  }

  std::istringstream iss(line);
  std::string cpuLabel;
  if (!(iss >> cpuLabel >> info.user >> info.nice >> info.system >> info.idle >>
        info.iowait >> info.irq >> info.softirq >> info.steal >> info.guest >>
        info.guestNice)) {
    return {};
  }

  return info;
}

} // namespace lperf
