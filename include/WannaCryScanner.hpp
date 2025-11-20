#ifndef WANNACRYSCANNER_HPP
#define WANNACRYSCANNER_HPP

#include "IFileScanner.hpp"

class WannaCryScanner : public IFileScanner
{
private:
	std::string infectionPath;

	bool hasVulnerableExtension(const std::string &filename) const;
	bool hasFtExtension(const std::string &filename) const;
	void loadWannaCryExtensions();

	static std::vector<std::string> wannacryExts;

public:
	WannaCryScanner();
	explicit WannaCryScanner(const std::string &path);

	std::vector<std::string> scan(bool reverseMode);
	bool isValidTarget(const std::string &filename, bool reverseMode) const;
	std::string getInfectionPath() const { return infectionPath; }
};

#endif