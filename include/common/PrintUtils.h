#include "cpu/CpuMonitor.h"
#include "memory/MemoryMonitor.h"
#include <string>

namespace lperf {
void PrintCpuInfo(const CpuInfo &info);
void PrintMemoryInfo(const MemoryInfo &info);
} // namespace lperf