# Stockholm - Ransomware Simulator

⚠️ **FOR EDUCATIONAL PURPOSES ONLY** ⚠️

Stockholm is a **safe ransomware simulator** inspired by the behavior of WannaCry. It is designed for:

- Learning about how file-encrypting ransomware operates
- Practicing incident response and recovery procedures
- Demonstrating secure coding patterns (dependency injection, interfaces, separation of concerns)

The program encrypts files in a controlled directory (`~/infection/`) using **AES-256-CBC** (OpenSSL) and appends the `.ft` extension. It never touches files outside this training directory.

## How it works

At a high level, Stockholm does the following:

1. **Scans the `~/infection/` directory** for files matching a list of 175+ extensions used by WannaCry (via `WannaCryScanner`).
2. **Generates a random 32-byte key** using a cryptographically secure generator (`SecureKeyGenerator`).
3. **Encrypts each file with AES-256-CBC** via OpenSSL (`AESEncryptor`) and writes the encrypted content back to disk with a `.ft` suffix.
4. **Logs progress and errors** using a pluggable logger (`ConsoleLogger`), with an optional silent mode.
5. **Supports decryption** when you provide the original key with `-r/--reverse`.

The core orchestration is handled by the `Stockholm` class, which receives all dependencies through interfaces (`ILogger`, `IEncryptor`, `IFileScanner`, `IKeyGenerator`) to make the code testable and modular.

## Safety guarantees

- Only files under `~/infection/` are processed.
- No network activity, persistence, or self-propagation.
- Encryption key is **only printed to stdout**; it is not exfiltrated or stored remotely.
- Source code is fully available for inspection and auditing.

Use this tool only in test environments and with disposable data.

## Build & Run

Docker (recommended):
```bash
docker build -t stockholm .
docker run -v ~/infection:/root/infection stockholm ./stockholm
docker run -v ~/infection:/root/infection stockholm ./stockholm -r <KEY>
```

Local:
```bash
make deps  # Install dependencies (requires sudo)
make       # Compile
./stockholm              # Encrypt
./stockholm -r <key>     # Decrypt
./stockholm -h           # Help
```

## Options

- `-h, --help` - Show help and usage examples
- `-v, --version` - Show version
- `-r, --reverse <key>` - Decrypt with key (min 16 chars)
- `-s, --silent` - Silent mode (only fatal errors are printed)

## Features

- AES-256-CBC encryption (OpenSSL)
- 175+ WannaCry-like file extensions (via `WannaCryScanner`)
- Secure 32-byte key generation (`SecureKeyGenerator`)
- Clear logging with optional silent mode (`ConsoleLogger`)
- Modular architecture with interfaces for crypto, logging, scanning, and key generation
- Only affects `~/infection/` directory by design

## Project structure

- `src/`
  - `main.cpp` – program entrypoint, sets up dependencies and runs `Stockholm`
  - `Stockholm.cpp` – main application logic (encrypt/decrypt flows)
  - `AESEncryptor.cpp` – AES-256-CBC encryption/decryption using OpenSSL
  - `SecureKeyGenerator.cpp` – cryptographically secure key generation
  - `WannaCryScanner.cpp` – scans `~/infection/` and filters files by extension
  - `FileProcessor.cpp` – per-file encryption/decryption handling
  - `ConsoleLogger.cpp` – console-based logger implementation
- `include/` – headers and interfaces (`ILogger`, `IEncryptor`, `IFileScanner`, `IKeyGenerator`, etc.)
- `Makefile` – local build, test, and setup targets
- `Dockerfile` – containerized build/run environment

## Testing & demo setup

The project includes simple targets to create demo files and test encryption:

```bash
make setup  # Create test files under ~/infection
make test   # Run encryption test using the compiled binary
```

After running `make test` or `./stockholm`, inspect `~/infection` to see files with the `.ft` extension. Use the printed key with `./stockholm -r <key>` to restore them.
