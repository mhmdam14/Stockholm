#include "SecureKeyGenerator.hpp"
#include <stdexcept>
#include <openssl/rand.h>

using std::string;

string SecureKeyGenerator::generateKey()
{
	unsigned char randomBytes[KEY_SIZE];

	if (RAND_bytes(randomBytes, KEY_SIZE) != 1)
		throw std::runtime_error("Failed to generate random key");

	string key;
	key.reserve(KEY_SIZE * 2);

	for (size_t i = 0; i < KEY_SIZE; i++)
	{
		char hex[3];
		snprintf(hex, sizeof(hex), "%02x", randomBytes[i]);
		key += hex;
	}

	return key;
}

bool SecureKeyGenerator::validateKey(const string &key) const
{
	return key.length() >= MIN_KEY_LENGTH;
}