#ifndef IFILESCANNER_HPP
#define IFILESCANNER_HPP

#include <vector>
#include <string>

class IFileScanner
{
public:
	virtual ~IFileScanner() = default;
	virtual std::vector<std::string> scan(bool reverseMode) = 0;
	virtual bool isValidTarget(const std::string &filename, bool reverseMode) const = 0;
};

#endif