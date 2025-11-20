#ifndef STOCKHOLM_HPP
#define STOCKHOLM_HPP

#include <memory>
#include "AppConfig.hpp"
#include "FileProcessor.hpp"
#include "WannaCryScanner.hpp"
#include "IKeyGenerator.hpp"
#include "ILogger.hpp"
#include "IFileScanner.hpp"
#include "IEncryptor.hpp"

class Stockholm
{
private:
	std::shared_ptr<ILogger> logger;
	std::shared_ptr<IEncryptor> encryptor;
	std::shared_ptr<IFileScanner> scanner;
	std::shared_ptr<IKeyGenerator> keyGenerator;
	std::shared_ptr<FileProcessor> fileProcessor;

	AppConfig config;

	int runEncryption();
	int runDecryption(const std::string &key);

public:
	Stockholm(std::shared_ptr<ILogger> log,
			  std::shared_ptr<IEncryptor> enc,
			  std::shared_ptr<IFileScanner> scan,
			  std::shared_ptr<IKeyGenerator> keyGen);

	int run(int argc, char *argv[]);
};

#endif