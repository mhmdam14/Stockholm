#ifndef APPCONFIG_HPP
#define APPCONFIG_HPP

#include <string>

class AppConfig
{
public:
	enum class Mode
	{
		ENCRYPT,
		DECRYPT,
		HELP,
		VERSION
	};

private:
	Mode mode;
	bool silent;
	std::string key;

public:
	AppConfig();

	bool parseArguments(int argc, char **argv);

	Mode getMode() const { return mode; }
	bool isSilent() const { return silent; }
	std::string getKey() const { return key; }

	void displayHelp() const;
	void displayVersion() const;
};

#endif