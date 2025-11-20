# Compiler and flags
CXX			= g++
CXXFLAGS	= -Wall -Wextra -Werror -Wno-stringop-overread -std=c++17 -O2
INCLUDES	= -Iinclude
LDFLAGS		= -lssl -lcrypto

# Colors for output
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
RED			= \033[0;31m
BLUE		= \033[0;34m
RESET		= \033[0m

# Directories
SRC_DIR		= src
INC_DIR		= include
OBJ_DIR		= obj

# Target executable
NAME		= stockholm

# Source files
SRCS		= $(SRC_DIR)/main.cpp \
			  $(SRC_DIR)/Stockholm.cpp \
			  $(SRC_DIR)/AESEncryptor.cpp \
			  $(SRC_DIR)/AppConfig.cpp \
			  $(SRC_DIR)/ConsoleLogger.cpp \
			  $(SRC_DIR)/FileProcessor.cpp \
			  $(SRC_DIR)/SecureKeyGenerator.cpp \
			  $(SRC_DIR)/WannaCryScanner.cpp


# Object files
OBJS		= $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Header files
HEADERS		= $(INC_DIR)/Stockholm.hpp

# Default target
all: $(NAME)

# Create object directory
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
	@echo "$(BLUE)Creating object directory...$(RESET)"

# Compile object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS) | $(OBJ_DIR)
	@echo "$(YELLOW)Compiling $<...$(RESET)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Link executable
$(NAME): $(OBJS)
	@echo "$(GREEN)Linking $(NAME)...$(RESET)"
	@$(CXX) $(OBJS) -o $(NAME) $(LDFLAGS)
	@echo "$(GREEN)✓ $(NAME) successfully created!$(RESET)"

# Clean object files
clean:
	@echo "$(RED)Removing object files...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@echo "$(RED)✓ Clean complete!$(RESET)"

# Clean everything
fclean: clean
	@echo "$(RED)Removing $(NAME)...$(RESET)"
	@rm -f $(NAME)
	@echo "$(RED)✓ Full clean complete!$(RESET)"

# Rebuild everything
re: fclean all

# Run the program with help
run: $(NAME)
	@echo "$(BLUE)Running $(NAME)...$(RESET)"
	@./$(NAME) --help

# Create infection directory for testing
setup:
	@echo "$(BLUE)Setting up test environment...$(RESET)"
	@mkdir -p ~/infection
	@echo "Test document" > ~/infection/test.txt
	@echo "Sample PDF content" > ~/infection/document.pdf
	@echo "Important data" > ~/infection/data.doc
	@echo "Spreadsheet data" > ~/infection/spreadsheet.xls
	@echo "Presentation content" > ~/infection/presentation.ppt
	@echo "$(GREEN)✓ Test environment created in ~/infection$(RESET)"

# Run tests
test: $(NAME) setup
	@echo "$(BLUE)Running encryption test...$(RESET)"
	@./$(NAME)
	@echo ""
	@echo "$(YELLOW)Check ~/infection for encrypted files$(RESET)"

# Clean up test files
clean-test:
	@echo "$(RED)Cleaning test files...$(RESET)"
	@rm -rf ~/infection
	@echo "$(RED)✓ Test files removed!$(RESET)"

# Install dependencies (Ubuntu/Debian)
deps:
	@echo "$(BLUE)Installing dependencies...$(RESET)"
	@sudo apt-get update
	@sudo apt-get install -y libssl-dev build-essential
	@echo "$(GREEN)✓ Dependencies installed!$(RESET)"

# Check for required dependencies
check-deps:
	@echo "$(BLUE)Checking dependencies...$(RESET)"
	@which g++ > /dev/null || (echo "$(RED)✗ g++ not found$(RESET)" && exit 1)
	@pkg-config --exists libssl || (echo "$(RED)✗ OpenSSL not found$(RESET)" && exit 1)
	@echo "$(GREEN)✓ All dependencies present!$(RESET)"

# Debug build with debug symbols
debug: CXXFLAGS += -g -DDEBUG
debug: fclean $(NAME)
	@echo "$(GREEN)✓ Debug build complete!$(RESET)"

# Show project structure
tree:
	@echo "$(BLUE)Project Structure:$(RESET)"
	@echo "."
	@echo "├── Makefile"
	@echo "├── $(INC_DIR)/"
	@echo "│   ├── AESEncryptor.hpp"
	@echo "│   ├── AppConfig.hpp"
	@echo "│   ├── ConsoleLogger.hpp"
	@echo "│   ├── FileProcessor.hpp"
	@echo "│   ├── IEncryptor.hpp"
	@echo "│   ├── IFileScanner.hpp"
	@echo "│   ├── IKeyGenerator.hpp"
	@echo "│   ├── ILogger.hpp"
	@echo "│   ├── SecureKeyGenerator.hpp"
	@echo "│   ├── Stockholm.hpp"
	@echo "│   └── WannaCryScanner.hpp"
	@echo "├── $(SRC_DIR)/"
	@echo "│   ├── main.cpp"
	@echo "│   ├── Stockholm.cpp"
	@echo "│   ├── AESEncryptor.cpp"
	@echo "│   ├── AppConfig.cpp"
	@echo "│   ├── ConsoleLogger.cpp"
	@echo "│   ├── FileProcessor.cpp"
	@echo "│   ├── SecureKeyGenerator.cpp"
	@echo "│   └── WannaCryScanner.cpp"
	@echo "└── $(OBJ_DIR)/ (generated)"
	@echo ""

# Show help
help:
	@echo "$(BLUE)Stockholm Makefile - Available targets:$(RESET)"
	@echo ""
	@echo "  $(GREEN)make$(RESET) or $(GREEN)make all$(RESET)     - Build the project"
	@echo "  $(GREEN)make clean$(RESET)            - Remove object files"
	@echo "  $(GREEN)make fclean$(RESET)           - Remove object files and executable"
	@echo "  $(GREEN)make re$(RESET)               - Rebuild everything"
	@echo "  $(GREEN)make run$(RESET)              - Build and show help"
	@echo "  $(GREEN)make setup$(RESET)            - Create test environment"
	@echo "  $(GREEN)make test$(RESET)             - Run encryption test"
	@echo "  $(GREEN)make clean-test$(RESET)       - Remove test files"
	@echo "  $(GREEN)make deps$(RESET)             - Install dependencies (sudo required)"
	@echo "  $(GREEN)make check-deps$(RESET)       - Check if dependencies are installed"
	@echo "  $(GREEN)make debug$(RESET)            - Build with debug symbols"
	@echo "  $(GREEN)make tree$(RESET)             - Show project structure"
	@echo "  $(GREEN)make help$(RESET)             - Show this help message"
	@echo ""
	@echo "$(YELLOW)Usage example:$(RESET)"
	@echo "  make && make setup && ./stockholm"
	@echo ""

# Prevent make from treating these as file names
.PHONY: all clean fclean re run setup test clean-test deps check-deps debug tree help

# Display message on default target
.DEFAULT_GOAL := all