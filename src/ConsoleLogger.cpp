#include "ConsoleLogger.hpp"
#include <iostream>

using std::string;

ConsoleLogger::ConsoleLogger(bool isSilent) : silent(isSilent) {}

void ConsoleLogger::info(const string& message)
{
	if (!silent)
		std::cout << message << std::endl;
}

void ConsoleLogger::error(const string& message)
{
	std::cerr << message << std::endl;
}