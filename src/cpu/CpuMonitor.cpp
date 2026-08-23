#include <cpu/CpuMonitor.h>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
constexpr const char *kProcStatPath = "/proc/stat";
}
namespace {
constexpr const char *kCpuPrefix = "cpu";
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

double CpuMonitor::CalculateUsage(const CpuInfo &first,
                                  const CpuInfo &second) const {

  const uint64_t userDelta = second.user - first.user;
  const uint64_t niceDelta = second.nice - first.nice;
  const uint64_t systemDelta = second.system - first.system;
  const uint64_t idleDelta = second.idle - first.idle;
  const uint64_t iowaitDelta = second.iowait - first.iowait;
  const uint64_t irqDelta = second.irq - first.irq;
  const uint64_t softirqDelta = second.softirq - first.softirq;
  const uint64_t stealDelta = second.steal - first.steal;

  // Calculate Busy Delta
  const uint64_t busyDelta = userDelta + niceDelta + systemDelta + irqDelta +
                             softirqDelta + stealDelta;
  // Calculate Idle Delta
  const uint64_t idleTimeDelta = idleDelta + iowaitDelta;

  // Calculate Total Delta
  const uint64_t totalDelta = busyDelta + idleTimeDelta;

  if (totalDelta == 0)
    return 0.0;

  const double usage = (static_cast<double>(busyDelta) / totalDelta) * 100.0;

  return usage;
}

std::vector<CpuInfo> CpuMonitor::CollectAll() const {
  std::vector<CpuInfo> cpuInfos;
  std::ifstream file(kProcStatPath);

  if (!file.is_open()) {
    return cpuInfos;
  }
  std::string line;
  while (std::getline(file, line)) {

    /// std::cout << line << '\n';
    std::istringstream iss(line);
    std::string cpuName;

    if (!(iss >> cpuName)) {
    }
    if (cpuName.compare(0, 3, kCpuPrefix, 0, 3) == 0 && cpuName.size() > 3) {
      CpuInfo info{};
      if (!(iss >> info.user >> info.nice >> info.system >> info.idle >>
            info.iowait >> info.irq >> info.softirq >> info.steal >>
            info.guest >> info.guestNice)) {

        return cpuInfos;
      }
      cpuInfos.push_back(info);
    }
  }

  // std::cout << cpuInfos.size() << '\n';
  return cpuInfos;
}

} // namespace lperf
