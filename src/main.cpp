#include "cli/CommandParser.h"
#include "cpu/CpuMonitor.h"
#include <cstdlib>
#include <iostream>

void printCpuInfo(const lperf::CpuInfo &info) {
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

int main(int argc, char *argv[]) {
  // std::cout<< "Linux Performance Toolkit  (iperf)\n";
  lperf::CommandParser parser;
  lperf::Command command = parser.Parse(argc, argv);

  switch (command) {
  case lperf::Command::Cpu: {
    // std::cout << "CPU command selected\n";
    lperf::CpuMonitor cpu;
    const lperf::CpuInfo info = cpu.Collect();
    printCpuInfo(info);
    break;
  }
  case lperf::Command::Memory: {
    std::cout << "Memory command selected\n";
    break;
  }
  case lperf::Command::Disk: {
    std::cout << "Disk command selected\n";
    break;
  }
  case lperf::Command::Help: {
    std::cout << "Help command selected\n";
    break;
  }
  case lperf::Command::Version: {
    std::cout << "Version command selected\n";
    break;
  }
  case lperf::Command::Invalid: {
    std::cout << "Invalid command\n";
    break;
  }
  default: {
    std::cout << "Unknown command\n";
    return EXIT_FAILURE;
  }
  }

  return EXIT_SUCCESS;
}
