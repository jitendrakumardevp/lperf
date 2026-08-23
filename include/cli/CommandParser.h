#pragma once
#include <string>

namespace lperf {

enum class Command { Cpu, Memory, Disk, Help, Version, Invalid };

struct ParsedCommand {
  Command command = Command::Invalid;
  bool watch = false;
  bool perCore = false;
  // bool perCoreWatch = false;

  bool hasError = false;
  std::string errorMessage;
};

class CommandParser {
public:
  ParsedCommand Parse(int argc, char *argv[]) const;
};

} // namespace lperf