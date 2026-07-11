#pragma once

#include <cstdint>

namespace lperf {

struct MemoryInfo {
  uint64_t memTotal;
  uint64_t memFree;
  uint64_t memAvailable;
  uint64_t buffers;
  uint64_t cached;
  uint64_t swapTotal;
  uint64_t swapFree;
};

class MemoryMonitor {
public:
  MemoryInfo Collect() const;
};
} // namespace lperf