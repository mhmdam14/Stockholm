#ifndef SECUREKEYGENERATOR_HPP
#define SECUREKEYGENERATOR_HPP

#include "IKeyGenerator.hpp"

class SecureKeyGenerator : public IKeyGenerator
{
private:
	static constexpr size_t KEY_SIZE = 32;
	static constexpr size_t MIN_KEY_LENGTH = 16;

public:
	std::string generateKey() override;
	bool validateKey(const std::string &key) const override;
};

#endif