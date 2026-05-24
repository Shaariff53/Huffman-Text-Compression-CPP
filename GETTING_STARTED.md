# Getting Started

Welcome to **Huffman SMS Compressor**! This guide will help you get up and running quickly.

## 🚀 Quick Start (5 Minutes)

### 1. **Download/Clone the Project**
```bash
git clone https://github.com/yourusername/huffman-sms-compressor.git
cd huffman-sms-compressor
```

### 2. **Build the Project**

**Option A: Using CMake (Recommended)**
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

**Option B: Quick Manual Build (Windows)**
```bash
cd src
g++ -std=c++17 -fdiagnostics-color=always -g server.cpp HUFFMAN_TREE.cpp FileHandling.cpp -o ../bin/server.exe -lws2_32
```

### 3. **Run the Application**

**CLI Mode:**
```bash
./bin/huffman
```

**Web Server Mode:**
```bash
./bin/server
# Open http://localhost:8080 in your browser
```

## 📚 Full Documentation

- **[README.md](README.md)** - Complete project overview
- **[docs/BUILD.md](docs/BUILD.md)** - Detailed build instructions
- **[docs/API.md](docs/API.md)** - REST API reference
- **[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)** - System architecture
- **[docs/ALGORITHM.md](docs/ALGORITHM.md)** - Algorithm explanation
- **[CONTRIBUTING.md](CONTRIBUTING.md)** - How to contribute

## 🎯 Key Features

✅ Huffman text compression algorithm
✅ CLI and REST API interfaces
✅ Web-based UI
✅ Real-time compression statistics
✅ Cross-platform (Windows, Linux, macOS)

## 📝 Project Structure

```
.
├── src/                 # Source files (.cpp)
├── include/             # Header files (.h)
├── web/                 # HTML/CSS/JS interface
├── docs/                # Documentation
├── bin/                 # Compiled binaries
├── tests/               # Test files
├── README.md           # Main documentation
├── CMakeLists.txt      # Build configuration
└── LICENSE             # MIT License
```

## ❓ Common Questions

**Q: What do I need to compile this?**
A: A C++17 compiler (GCC, Clang, or MSVC) and optionally CMake.

**Q: How do I run the web interface?**
A: Build the project, then run `./bin/server` and open http://localhost:8080

**Q: Can I use this for large files?**
A: Current version loads files into memory. Good up to a few GB depending on RAM.

**Q: Is there a license for this?**
A: Yes, MIT License - see [LICENSE](LICENSE) file.

## 🤝 Contributing

Found a bug or have a feature request?
1. Check [existing issues](https://github.com/yourusername/huffman-sms-compressor/issues)
2. Read [CONTRIBUTING.md](CONTRIBUTING.md)
3. Open a new issue or pull request

## 📞 Support

- **Issues**: [GitHub Issues](https://github.com/yourusername/huffman-sms-compressor/issues)
- **Discussions**: [GitHub Discussions](https://github.com/yourusername/huffman-sms-compressor/discussions)
- **Docs**: See [docs/](docs/) folder

## ⚡ Performance Tips

- Use Release build for better performance: `cmake --build . --config Release`
- For large files, consider breaking them into chunks
- Compression ratio typically 40-60% for text

## 📋 Checklist for First-Time Users

- [ ] Clone/download the repository
- [ ] Read [README.md](README.md)
- [ ] Build using CMake or manual compilation
- [ ] Run CLI app (`./bin/huffman`)
- [ ] Run web server (`./bin/server`)
- [ ] Check [docs/API.md](docs/API.md) for API examples
- [ ] Explore [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for technical details

## 🎓 Learning Resources

- **Huffman Algorithm**: [docs/ALGORITHM.md](docs/ALGORITHM.md)
- **System Design**: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)
- **API Usage**: [docs/API.md](docs/API.md)
- **Build Process**: [docs/BUILD.md](docs/BUILD.md)

## 🚀 Next Steps

1. **Use the CLI**: Test compression with sample texts
2. **Try the Web UI**: Interactive interface at http://localhost:8080
3. **Explore APIs**: Test REST endpoints with cURL or Python
4. **Read Code**: Understand implementation in [src/](src/)
5. **Contribute**: Check [CONTRIBUTING.md](CONTRIBUTING.md)

---

**Happy compressing!** 🎉

For detailed information, see the [README.md](README.md) and [documentation](docs/).
