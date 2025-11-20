#include "Stockholm.hpp"
#include <memory>
#include <iostream>
#include "ConsoleLogger.hpp"
#include "AESEncryptor.hpp"
#include "SecureKeyGenerator.hpp"

int main(int argc, char *argv[])
{
	try
	{
		// Dependency Injection: Create all dependencies
		// This makes the code testable and follows Dependency Inversion Principle

		// Determine if silent mode is enabled (for logger)
		bool silent = false;
		for (int i = 1; i < argc; ++i)
		{
			std::string arg = argv[i];
			if (arg == "-s" || arg == "--silent")
			{
				silent = true;
				break;
			}
		}

		// Create concrete implementations
		auto logger = std::make_shared<ConsoleLogger>(silent);
		auto encryptor = std::make_shared<AESEncryptor>();
		auto scanner = std::make_shared<WannaCryScanner>();
		auto keyGenerator = std::make_shared<SecureKeyGenerator>();

		// Inject dependencies into the application
		Stockholm app(logger, encryptor, scanner, keyGenerator);

		// Run the application
		return app.run(argc, argv);
	}
	catch (const std::exception &e)
	{
		std::cerr << "Fatal error: " << e.what() << std::endl;
		return 1;
	}
	catch (...)
	{
		std::cerr << "Unknown fatal error occurred" << std::endl;
		return 1;
	}
}