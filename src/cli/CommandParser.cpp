#include "cli/CommandParser.h"
#include <iostream>

namespace lperf {

ParsedCommand CommandParser::Parse(int argc, char *argv[]) const {

  ParsedCommand result;

  if (argc < 2) {
    result.command = Command::Help;
    return result;
  }

  std::string cmd = argv[1];

  if (cmd == "cpu") {
    result.command = Command::Cpu;
    if (argc >= 3) {
      const std::string option = argv[2];

      if (option == "--watch") {
        result.watch = true;
      } else if (option == "--per-core") {
        result.perCore = true;
        const std::string opWatch = argv[3];
        if (opWatch == "--watch") {
          result.watch = true;
        } else {
          result.hasError = true;
          result.errorMessage = "Error: Unknown option '" + option + "'";
        }
      } else {
        result.hasError = true;
        result.errorMessage = "Error: Unknown option '" + option + "'";
      }
    }
    return result;
  }

  if (cmd == "mem") {
    result.command = Command::Memory;
    return result;
  }

  if (cmd == "disk") {

    result.command = Command::Disk;
    return result;
  }
  if (cmd == "--help" || cmd == "-h") {
    result.command = Command::Help;
    return result;
  }

  if (cmd == "--version") {
    result.command = Command::Version;
    return result;
  }

  result.command = Command::Invalid;
  result.hasError = true;
  result.errorMessage = "Error: Unknown command '" + cmd + "'";
  return result;
}

} // namespace lperf