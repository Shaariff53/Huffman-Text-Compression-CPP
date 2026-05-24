# Build Instructions

Complete guide for building Huffman SMS Compressor on various platforms.

## Prerequisites

### Windows
- **Compiler**: MSVC 2019+ or MinGW/GCC 7.0+
- **Build Tool**: CMake 3.10+ (optional, for automated builds)
- **C++ Standard**: C++17 or later
- **Port 8080**: Must be available for web server

### Linux
- **Compiler**: GCC 7.0+ or Clang 5.0+
- **Build Tool**: CMake 3.10+ (recommended)
- **C++ Standard**: C++17 or later
- **Dependencies**: libpthread (usually included)

### macOS
- **Compiler**: Clang 5.0+ (included with Xcode)
- **Build Tool**: CMake 3.10+ (install via Homebrew)
- **C++ Standard**: C++17 or later
- **Xcode**: Command Line Tools required

## Quick Start

### Windows (MinGW/GCC)

```bash
# Navigate to project directory
cd huffman-sms-compressor

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build . --config Release

# Run
..\bin\server.exe
```

### Linux/macOS

```bash
# Navigate to project directory
cd huffman-sms-compressor

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build . --config Release

# Run
../bin/server
```

## Method 1: CMake (Recommended)

CMake handles cross-platform compilation automatically.

### Setup

```bash
# Create build directory
mkdir build
cd build

# Configure project
cmake ..

# Optional: Configure with specific generator
cmake -G "Visual Studio 16 2019" ..  # Windows MSVC
cmake -G "Unix Makefiles" ..          # Linux/macOS
```

### Build

```bash
# Build in debug mode
cmake --build . --config Debug

# Build in release mode (optimized)
cmake --build . --config Release

# Build with verbose output
cmake --build . --verbose

# Build specific target
cmake --build . --target server
```

### Clean Build

```bash
# Clean and rebuild
rm -rf build    # On Windows: rmdir /s build
mkdir build
cd build
cmake ..
cmake --build .
```

## Method 2: Manual Compilation

### Windows (MinGW)

**CLI Application:**
```bash
cd src
g++ -std=c++17 -fdiagnostics-color=always -g DRIVER_FUNCTION.cpp HUFFMAN_TREE.cpp FileHandling.cpp -o ../bin/huffman.exe
```

**Server Application:**
```bash
cd src
g++ -std=c++17 -fdiagnostics-color=always -g server.cpp HUFFMAN_TREE.cpp FileHandling.cpp -o ../bin/server.exe -lws2_32
```

### Windows (MSVC)

```bash
cd src
cl /EHsc /W4 /O2 DRIVER_FUNCTION.cpp HUFFMAN_TREE.cpp FileHandling.cpp /Fe../bin/huffman.exe
cl /EHsc /W4 /O2 server.cpp HUFFMAN_TREE.cpp FileHandling.cpp /Fe../bin/server.exe ws2_32.lib
```

### Linux/macOS

**CLI Application:**
```bash
cd src
g++ -std=c++17 -Wall -Wextra -O2 DRIVER_FUNCTION.cpp HUFFMAN_TREE.cpp FileHandling.cpp -o ../bin/huffman -lpthread
```

**Server Application:**
```bash
cd src
g++ -std=c++17 -Wall -Wextra -O2 server.cpp HUFFMAN_TREE.cpp FileHandling.cpp -o ../bin/server -lpthread
```

## Build Flags Explanation

| Flag | Meaning | Purpose |
|------|---------|---------|
| `-std=c++17` | C++ 17 standard | Use modern C++ features |
| `-g` | Debug symbols | Enable debugging |
| `-O2` | Optimization level | Performance optimization |
| `-W4` or `-Wall` | Warning level | Show all warnings |
| `-fdiagnostics-color=always` | Colored output | Better readability |
| `-lws2_32` | Link library | Windows socket library |
| `-lpthread` | Link library | POSIX threads |
| `/EHsc` | MSVC exceptions | Exception handling |
| `/O2` | MSVC optimization | Performance tuning |

## Compiler Optimization Levels

```bash
# Development build (fast compilation, large binary)
g++ -std=c++17 -g ...

# Optimized build (slower compilation, smaller/faster binary)
g++ -std=c++17 -O2 ...

# Maximum optimization (experimental)
g++ -std=c++17 -O3 ...

# Size optimization (embedded systems)
g++ -std=c++17 -Os ...
```

## Troubleshooting

### Issue: "g++ command not found"

**Solution**: Install GCC
```bash
# Windows (MinGW)
Download from: https://www.mingw-w64.org/

# Linux (Ubuntu/Debian)
sudo apt-get install build-essential

# macOS
xcode-select --install
```

### Issue: "httplib.h not found"

**Solution**: Header file should be in `include/`
```bash
# Verify file exists
ls -la include/httplib.h

# If missing, download from:
# https://github.com/yhirose/cpp-httplib
```

### Issue: "json.hpp not found"

**Solution**: JSON library should be in `include/`
```bash
# Verify file exists
ls -la include/json.hpp

# If missing, download from:
# https://github.com/nlohmann/json
```

### Issue: Windows socket errors (MSVC)

**Solution**: Link against ws2_32.lib
```bash
cl server.cpp ... /link ws2_32.lib
# or
g++ server.cpp ... -lws2_32
```

### Issue: "undefined reference to 'pthread_create'"

**Solution**: Link against pthread library
```bash
g++ server.cpp ... -lpthread
```

### Issue: Port 8080 already in use

**Solution**: Kill process or change port
```bash
# Windows
netstat -ano | findstr :8080
taskkill /PID <PID> /F

# Linux/macOS
lsof -i :8080
kill -9 <PID>

# Or change port in server.cpp and rebuild
```

## Testing the Build

### Run CLI Application

```bash
# Test compression
./bin/huffman
# Select option 1: Compress
# Enter text file name

# Test decompression
./bin/huffman
# Select option 2: Decompress
```

### Run Web Server

```bash
# Start server
./bin/server

# Server output should show:
# ============================================
#     C++ HUFFMAN WEB SERVER STARTED
# ============================================
# Server running at: http://localhost:8080

# Open browser to: http://localhost:8080
```

### Test API Endpoints

```bash
# Health check
curl http://localhost:8080/api/health

# Compress
curl -X POST http://localhost:8080/api/compress \
  -H "Content-Type: application/json" \
  -d '{"text": "Hello World"}'

# Access web interface
curl http://localhost:8080
```

## CI/CD Integration

### GitHub Actions Example

Create `.github/workflows/build.yml`:

```yaml
name: Build

on: [push, pull_request]

jobs:
  build:
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-latest, windows-latest, macos-latest]
    
    steps:
    - uses: actions/checkout@v2
    
    - name: Install CMake
      uses: lukka/get-cmake@latest
    
    - name: Build
      run: |
        mkdir build
        cd build
        cmake ..
        cmake --build . --config Release
```

## Advanced Options

### Static Linking

```bash
# Compile as static executable
g++ -std=c++17 -static-libgcc -static-libstdc++ ...
```

### Strip Symbols

```bash
# Reduce binary size
strip ./bin/server
```

### Generate Debugging Info

```bash
# Full debugging symbols
g++ -std=c++17 -g3 -O0 ...
```

## Performance Profiling

### Linux/macOS with gprof

```bash
# Compile with profiling enabled
g++ -std=c++17 -pg ...

# Run program
./bin/server

# Generate report
gprof ./bin/server gmon.out
```

### Windows with Visual Studio Profiler

```bash
# Compile with debug info
cl /Zi /O2 ...

# Profile using Visual Studio's built-in profiler
```

## Build Documentation

### Generate Documentation (if Doxygen installed)

```bash
# Install Doxygen
sudo apt-get install doxygen  # Linux
brew install doxygen          # macOS
# Download from doxygen.nl    # Windows

# Generate
doxygen Doxyfile
```

---

## Next Steps

After successful build:

1. **Run Tests**: Execute `./bin/huffman` or `./bin/server`
2. **Check Documentation**: Read [API.md](API.md) and [ARCHITECTURE.md](ARCHITECTURE.md)
3. **Deploy**: Copy binary to target system
4. **Report Issues**: Open GitHub issue if problems occur

---

For issues or questions, see [CONTRIBUTING.md](../CONTRIBUTING.md)
