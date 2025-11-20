#ifndef IENCRYPTOR_HPP
#define IENCRYPTOR_HPP

#include <string>
#include <vector>

class IEncryptor
{
public:
	virtual ~IEncryptor() = default;
	virtual std::vector<unsigned char> encrypt(const std::vector<unsigned char> &data, const std::string &key) = 0;
	virtual std::vector<unsigned char> decrypt(const std::vector<unsigned char> &data, const std::string &key) = 0;
};

#endif