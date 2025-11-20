#ifndef CONSOLELOGGER_HPP
#define CONSOLELOGGER_HPP

#include "ILogger.hpp"

class ConsoleLogger : public ILogger
{
private:
	bool silent;

public:
	explicit ConsoleLogger(bool isSilent = false);
	void info(const std::string &message) override;
	void error(const std::string &message) override;
};

#endif