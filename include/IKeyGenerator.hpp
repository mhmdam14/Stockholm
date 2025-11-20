#ifndef IKEYGENERATOR_HPP
#define IKEYGENERATOR_HPP

#include <string>

class IKeyGenerator
{
public:
	virtual ~IKeyGenerator() = default;
	virtual std::string generateKey() = 0;
	virtual bool validateKey(const std::string &key) const = 0;
};

#endif