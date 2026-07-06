#include "cli/CommandParser.h"
#include "common/PrintUtils.h"
#include "common/Version.h"
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <thread>

int main(int argc, char *argv[]) {

  lperf::CommandParser parser;
  lperf::Command command = parser.Parse(argc, argv);

  switch (command) {
  case lperf::Command::Cpu: {

    lperf::CpuMonitor cpu;

    const lperf::CpuInfo first = cpu.Collect();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    const lperf::CpuInfo second = cpu.Collect();

    const double usage = cpu.CalculateUsage(first, second);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "CPU usage: " << usage << "%\n\n";

    lperf::PrintCpuInfo(second);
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
    std::cout << lperf::GetVersion() << "\n";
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
