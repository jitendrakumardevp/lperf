#include "cli/CommandParser.h"
#include "common/Help.h"
#include "common/PrintUtils.h"
#include "common/Version.h"
#include "disk/DiskMonitor.h"
#include "memory/MemoryMonitor.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <thread>

namespace {

void clearScreen() { std::cout << "\033[2J\033[H"; }

void RunCpuOnce(lperf::CpuMonitor &cpu) {

  const lperf::CpuInfo first = cpu.Collect();

  std::this_thread::sleep_for(std::chrono::seconds(1));

  const lperf::CpuInfo second = cpu.Collect();

  const double usage = cpu.CalculateUsage(first, second);

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "Linux Performance Toolkit (lperf)\n";
  std::cout << "=================================\n\n";
  std::cout << "CPU Usage : " << usage << "%\n\n";

  lperf::PrintCpuInfo(second);
}
void RunCpuPerCore(lperf::CpuMonitor &cpu) {
  const auto first = cpu.CollectAll();
  std::this_thread::sleep_for(std::chrono::seconds(1));
  const auto second = cpu.CollectAll();

  const size_t coreCount = std::min(first.size(), second.size());

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "Linux Performance Toolkit (lperf)\n";
  std::cout << "=================================\n\n";
  std::cout << "CPU Usage Per Core"
            << "\n";
  std::cout << "------------------"
            << "\n";

  for (size_t i = 0; i < coreCount; i++) {
    const double usage = cpu.CalculateUsage(first[i], second[i]);
    std::cout << "Core " << i << " : " << usage << "%\n";
  }
}

void RunCpuWatch(lperf::CpuMonitor &cpu) {

  while (true) {
    clearScreen();
    RunCpuOnce(cpu);
    std::cout << '\n';
  }
}
void RunCpuPerCoreWatch(lperf::CpuMonitor &cpu) {
  while (true) {
    clearScreen();
    RunCpuPerCore(cpu);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << '\n';
  }
}
} // namespace

int main(int argc, char *argv[]) {

  lperf::CommandParser parser;
  lperf::ParsedCommand parsed = parser.Parse(argc, argv);

  if (parsed.hasError) {
    std::cerr << parsed.errorMessage << "\n";
    std::cout << "Try:\n  lperf --help"
              << "\n";
    return EXIT_FAILURE;
  }

  switch (parsed.command) {
  case lperf::Command::Cpu: {
    lperf::CpuMonitor cpu;
    if (parsed.perCore) {
      if (parsed.watch) {
        RunCpuPerCoreWatch(cpu);
      } else {
        RunCpuPerCore(cpu);
      }
      /// RunCpuPerCoreWatch(cpu);
    } else {
      if (parsed.watch) {
        RunCpuWatch(cpu);
      } else {
        RunCpuOnce(cpu);
      }
    }

    break;
  }
  case lperf::Command::Memory: {
    lperf::MemoryMonitor mem;
    const lperf::MemoryInfo info = mem.Collect();
    lperf::PrintMemoryInfo(info);
    break;
  }
  case lperf::Command::Disk: {
    lperf::DiskMonitor disk;
    const lperf::DiskInfo info = disk.Collect();
    lperf::PrintDiskInfo(info);
    break;
  }
  case lperf::Command::Help: {
    lperf::PrintHelp();
    break;
  }
  case lperf::Command::Version: {
    std::cout << "lperf version " << lperf::GetVersion() << "\n";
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
