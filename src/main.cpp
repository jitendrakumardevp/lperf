#include <iostream>
#include "cli/CommandParser.h" 

int main(int args, char *argv[])
{

	

	//std::cout<< "Linux Performance Toolkit  (iperf)\n"; 

	lperf::CommandParser parser;

	switch (parser.Parse(args, argv))
	{
		case lperf::Command::Cpu:
			std::cout << "CPU command selected\n";
			break;
		case lperf::Command::Memory:
			std::cout << "Memory command selected\n";
			break;
		case lperf::Command::Disk:
			std::cout << "Disk command selected\n";
			break;
		case lperf::Command::Help:
			lperf::CommandParser::PrintHelp();
			break;
		case lperf::Command::Version:
			lperf::CommandParser::PrintVersion();
			break;
		default:
			std::cout << "Unknown command\n";
			//lperf::CommandParser::PrintHelp();
			return EXIT_FAILURE;

	}





	return EXIT_SUCCESS;
	 
}
