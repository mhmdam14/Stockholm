#ifndef FILEPROCESSOR_HPP
#define FILEPROCESSOR_HPP

#include <memory>
#include <vector>
#include "ILogger.hpp"
#include "IEncryptor.hpp"

class FileProcessor
{
private:
	std::shared_ptr<IEncryptor> encryptor;
	std::shared_ptr<ILogger> logger;

	std::vector<unsigned char> readFile(const std::string &filepath);
	void writeFile(const std::string &filepath, const std::vector<unsigned char> &data);

public:
	FileProcessor(std::shared_ptr<IEncryptor> enc, std::shared_ptr<ILogger> logger);

	bool encryptFile(const std::string &filepath, const std::string &key);
	bool decryptFile(const std::string &filepath, const std::string &key);
};

#endif