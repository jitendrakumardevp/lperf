#include "cli/CommandParser.h"

#include <iostream>

namespace lperf
{

Command CommandParser::Parse(int argc, char* argv[]) const
{
    if (argc < 2)
        return Command::Help;

    std::string cmd = argv[1];

    if (cmd == "cpu")
        return Command::Cpu;

    if (cmd == "mem")
        return Command::Memory;

    if (cmd == "disk")
        return Command::Disk;

    if (cmd == "--help" || cmd == "-h")
        return Command::Help;

    if (cmd == "--version")
        return Command::Version;

    return Command::Invalid;
}

void CommandParser::PrintHelp()
{
    std::cout
        << "Usage:\n"
        << "  lperf cpu\n"
        << "  lperf mem\n"
        << "  lperf disk\n"
        << "  lperf --help\n"
        << "  lperf --version\n";
}

void CommandParser::PrintVersion()
{
    std::cout << "lperf v0.1.0\n";
}

}