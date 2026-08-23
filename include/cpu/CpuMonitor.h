#include <cstdint>
#include <vector>

namespace lperf {

struct CpuInfo {
  uint64_t user{0};
  uint64_t nice{0};
  uint64_t system{0};
  uint64_t idle{0};
  uint64_t iowait{0};
  uint64_t irq{0};
  uint64_t softirq{0};
  uint64_t steal{0};
  uint64_t guest{0};
  uint64_t guestNice{0};
};
class CpuMonitor {
public:
  CpuInfo Collect() const;
  std::vector<CpuInfo> CollectAll() const;

  double CalculateUsage(const CpuInfo &first, const CpuInfo &second) const;
};

} // namespace lperf