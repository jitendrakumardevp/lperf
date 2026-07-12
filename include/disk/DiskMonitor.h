#pragma once

#include <cstdint>
#include <string>

namespace lperf {

struct DiskInfo {

  uint64_t totalSpace;
  uint64_t usedSpace;
  uint64_t availableSpace;
  double usedPercent;
  std::string mountPoint;
};

class DiskMonitor {
public:
  DiskInfo Collect() const;
};
} // namespace lperf