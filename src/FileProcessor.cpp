#include "FileProcessor.hpp"
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <filesystem>

using std::make_shared;
using std::shared_ptr;
using std::string;
using std::vector;
namespace fs = std::filesystem;

FileProcessor::FileProcessor(shared_ptr<IEncryptor> enc, shared_ptr<ILogger> log)
	: encryptor(enc), logger(log) {}

vector<unsigned char> FileProcessor::readFile(const string &filepath)
{
	std::ifstream file(filepath, std::ios::binary);
	if (!file)
		throw std::runtime_error("Can't open file: " + filepath);

	return vector<unsigned char>(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

void FileProcessor::writeFile(const string &filepath, const vector<unsigned char> &data)
{
	std::ofstream file(filepath, std::ios::binary);
	if (!file)
		throw std::runtime_error("Cannot write to file: " + filepath);

	file.write(reinterpret_cast<const char *>(data.data()), data.size());
}

bool FileProcessor::encryptFile(const string &filepath, const string &key)
{
	try
	{
		if (filepath.size() > 3 && filepath.substr(filepath.size() - 3) == ".ft")
		{
			logger->info("Skipping (already encrypted): " + filepath);
			return true;
		}

		auto fileData = readFile(filepath);

		auto encrypted = encryptor->encrypt(fileData, key);

		writeFile(filepath, encrypted);

		string newPath = filepath + ".ft";
		fs::rename(filepath, newPath);

		logger->info("Encrypted: " + filepath + " -> " + newPath);
		return true;
	}
	catch (const std::exception &e)
	{
		logger->error("Error encrypting " + filepath + ": " + e.what());
		return false;
	}
}

bool FileProcessor::decryptFile(const string &filepath, const string &key)
{
	try
	{
		if (filepath.size() <= 3 || filepath.substr(filepath.size() - 3) != ".ft")
		{
			logger->info("Skipping (not encrypted): " + filepath);
			return true;
		}

		auto encryptedData = readFile(filepath);

		auto decrypted = encryptor->decrypt(encryptedData, key);

		string newPath = filepath.substr(0, filepath.size() - 3);
		writeFile(newPath, decrypted);

		fs::remove(filepath);

		logger->info("Decrypted: " + filepath + " -> " + newPath);
		return true;
	}
	catch (const std::exception &e)
	{
		logger->error("Error decrypting " + filepath + ": " + e.what());
		return false;
	}
}