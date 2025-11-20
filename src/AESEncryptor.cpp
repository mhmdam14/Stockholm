#include "AESEncryptor.hpp"
#include <stdexcept>
#include <algorithm>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/sha.h>

using std::string;
using std::vector;

void AESEncryptor::deriveKey(const string &password, unsigned char *derivedKey) const
{
	SHA256(reinterpret_cast<const unsigned char *>(password.c_str()),
		   password.length(), derivedKey);
}

vector<unsigned char> AESEncryptor::encrypt(const vector<unsigned char> &data, const string &key)
{
	unsigned char derivedKey[32];
	deriveKey(key, derivedKey);

	unsigned char iv[16];
	if (RAND_bytes(iv, 16) != 1)
		throw std::runtime_error("Failed to generate IV");

	EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
	if (!ctx)
		throw std::runtime_error("Failed to create cipher context");

	if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, derivedKey, iv) != 1)
	{
		EVP_CIPHER_CTX_free(ctx);
		throw std::runtime_error("Failed to initialize encryption");
	}

	vector<unsigned char> ciphertext(data.size() + EVP_CIPHER_block_size(EVP_aes_256_cbc()));
	int len = 0;
	int ciphertext_len = 0;

	if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len, data.data(), data.size()) != 1)
	{
		EVP_CIPHER_CTX_free(ctx);
		throw std::runtime_error("Encryption failed");
	}
	ciphertext_len = len;

	if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len) != 1)
	{
		EVP_CIPHER_CTX_free(ctx);
		throw std::runtime_error("Encryption finalization failed");
	}
	ciphertext_len += len;

	EVP_CIPHER_CTX_free(ctx);

	vector<unsigned char> result(iv, iv + 16);
	result.insert(result.end(), ciphertext.begin(), ciphertext.begin() + ciphertext_len);

	return result;
}

vector<unsigned char> AESEncryptor::decrypt(const vector<unsigned char> &data, const string &key)
{
	if (data.size() < 16)
		throw std::runtime_error("Invalid encrypted data (too short)");

	unsigned char derivedKey[32];
	deriveKey(key, derivedKey);

	unsigned char iv[16];
	std::copy(data.begin(), data.begin() + 16, iv);

	EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
	if (!ctx)
		throw std::runtime_error("Failed to create cipher context");

	if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, derivedKey, iv) != 1)
	{
		EVP_CIPHER_CTX_free(ctx);
		throw std::runtime_error("Failed to initialize decryption");
	}

	vector<unsigned char> plaintext(data.size());
	int len = 0;
	int plaintext_len = 0;

	if (EVP_DecryptUpdate(ctx, plaintext.data(), &len, data.data() + 16, data.size() - 16) != 1)
	{
		EVP_CIPHER_CTX_free(ctx);
		throw std::runtime_error("Decryption failed");
	}
	plaintext_len = len;

	if (EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len) != 1)
	{
		EVP_CIPHER_CTX_free(ctx);
		throw std::runtime_error("Decryption finalization failed (wrong key?)");
	}
	plaintext_len += len;

	EVP_CIPHER_CTX_free(ctx);

	plaintext.resize(plaintext_len);
	return plaintext;
}
