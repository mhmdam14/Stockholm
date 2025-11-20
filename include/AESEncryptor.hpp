#ifndef AESENCRYPTOR_HPP
#define AESENCRYPTOR_HPP

#include "IEncryptor.hpp"

class AESEncryptor : public IEncryptor
{
private:
	void deriveKey(const std::string &password, unsigned char *derivedKey) const;

public:
	std::vector<unsigned char> encrypt(const std::vector<unsigned char> &data, const std::string &key);
	std::vector<unsigned char> decrypt(const std::vector<unsigned char> &data, const std::string &key);
};

#endif