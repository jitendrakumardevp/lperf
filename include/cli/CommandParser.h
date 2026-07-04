#pragma once

#include <string>

namespace lperf
{

enum class Command
{
    Cpu,
    Memory,
    Disk,
    Help,
    Version,
    Invalid
};

class CommandParser
{
public:
    Command Parse(int argc, char* argv[]) const;

    static void PrintHelp();

    static void PrintVersion();
};

}