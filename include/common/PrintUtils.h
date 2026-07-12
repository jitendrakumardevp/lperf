#include "cpu/CpuMonitor.h"
#include "disk/DiskMonitor.h"
#include "memory/MemoryMonitor.h"
#include <string>

namespace lperf {
void PrintCpuInfo(const CpuInfo &info);
void PrintMemoryInfo(const MemoryInfo &info);
void PrintDiskInfo(const DiskInfo &info);

} // namespace lperf