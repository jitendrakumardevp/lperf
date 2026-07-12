#include "disk/DiskMonitor.h"
#include <iostream>
#include <sys/statvfs.h>

namespace lperf {

DiskInfo DiskMonitor::Collect() const {
  DiskInfo info{};

  struct statvfs fs {};

  if (statvfs("/", &fs) != 0) {
    return info;
  }

  info.totalSpace = fs.f_blocks * fs.f_frsize;
  info.availableSpace = fs.f_bavail * fs.f_frsize;
  info.usedSpace = info.totalSpace - info.availableSpace;
  info.usedPercent =
      (static_cast<double>(info.usedSpace) / info.totalSpace) * 100.0;
  info.mountPoint = "/";

  //   std::cout << "Total Space     : " << info.totalSpace << '\n';
  //   std::cout << "Available Space : " << info.availableSpace << '\n';
  //   std::cout << "Used Space : " << info.usedSpace << '\n';
  //   std::cout << "Usage : " << info.usedPercent << '\n';
  //   std::cout << "Mout Point : " << info.mountPoint << '\n';
  return info;
}
} // namespace lperf