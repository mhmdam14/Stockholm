#include "AppConfig.hpp"
#include <iostream>

using std::string;

AppConfig::AppConfig()
	: mode(Mode::ENCRYPT), silent(false) {}

bool AppConfig::parseArguments(int argc, char *argv[])
{
	for (int i = 1; i < argc; ++i)
	{
		string arg = argv[i];

		if (arg == "-h" || arg == "--help")
		{
			mode = Mode::HELP;
			return true;
		}
		else if (arg == "-v" || arg == "--version")
		{
			mode = Mode::VERSION;
			return true;
		}

		else if (arg == "-s" || arg == "--silent")
			silent = true;

		else if (arg == "-r" || arg == "--reverse")
		{
			if (i + 1 >= argc)
			{
				std::cerr << "Error: --reverse requires a key argument" << std::endl;
				return false;
			}
			mode = Mode::DECRYPT;
			key = argv[++i];
		}
		else
		{
			std::cerr << "Error: Unknown option '" << arg << "'" << std::endl;
			std::cerr << "Use --help for usage information" << std::endl;
			return false;
		}
	}

	return true;
}

void AppConfig::displayHelp() const
{
	std::cout << "Stockholm - Ransomware Simulator (Educational Purpose Only)\n\n"
			  << "USAGE:\n"
			  << "  stockholm [OPTIONS]\n\n"
			  << "OPTIONS:\n"
			  << "  -h, --help              Display this help message\n"
			  << "  -v, --version           Display version information\n"
			  << "  -r, --reverse <key>     Decrypt files using the provided key\n"
			  << "  -s, --silent            Run without displaying file operations\n\n"
			  << "DESCRIPTION:\n"
			  << "  Simulates ransomware behavior for educational purposes.\n"
			  << "  Encrypts files in ~/infection/ with WannaCry-affected extensions.\n"
			  << "  Files are renamed with .ft extension after encryption.\n\n"
			  << "WARNING:\n"
			  << "  For educational purposes only. Use only in controlled environments.\n";
}

void AppConfig::displayVersion() const
{
	std::cout << "Stockholm version 1.0.0\n"
			  << "Educational ransomware simulator\n"
			  << "Built with SOLID principles\n";
}