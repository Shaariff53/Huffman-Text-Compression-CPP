# Contributing to Huffman SMS Compressor

First off, thank you for considering contributing to **Huffman SMS Compressor**! It's people like you that make this project such a great tool.

## Code of Conduct

This project and everyone participating in it is governed by our [Code of Conduct](CODE_OF_CONDUCT.md). By participating, you are expected to uphold this code.

## How Can I Contribute?

### Reporting Bugs

Before creating bug reports, please check [the issue list](https://github.com/yourusername/huffman-sms-compressor/issues) as you might find out that you don't need to create one. When you are creating a bug report, please include as many details as possible:

- **Use a clear, descriptive title**
- **Describe the exact steps which reproduce the problem**
- **Provide specific examples to demonstrate the steps**
- **Describe the behavior you observed after following the steps**
- **Explain which behavior you expected to see instead and why**
- **Include screenshots and animated GIFs if possible**
- **Include your environment details** (OS, compiler version, C++ standard)

### Suggesting Enhancements

Enhancement suggestions are tracked as [GitHub issues](https://github.com/yourusername/huffman-sms-compressor/issues). When creating an enhancement suggestion, please include:

- **Use a clear, descriptive title**
- **Provide a step-by-step description of the suggested enhancement**
- **Provide specific examples to demonstrate the steps**
- **Describe the current behavior and expected behavior**
- **Explain why this enhancement would be useful**

### Pull Requests

- Fill in [the required template](PULL_REQUEST_TEMPLATE.md)
- Follow the [C++ Style Guide](#c-style-guide)
- Include appropriate test cases
- Update documentation as needed
- End all files with a newline

## Development Setup

1. **Fork and clone the repository**
```bash
git clone https://github.com/YOUR-USERNAME/huffman-sms-compressor.git
cd huffman-sms-compressor
```

2. **Create a feature branch**
```bash
git checkout -b feature/your-feature-name
```

3. **Set up development environment**
```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

4. **Make your changes and test**
```bash
# Compile your changes
cmake --build .

# Run tests
./bin/huffman
# or for server
./bin/server
```

5. **Commit your changes**
```bash
git add .
git commit -m "Add brief description of changes"
```

6. **Push to your fork**
```bash
git push origin feature/your-feature-name
```

7. **Open a Pull Request** on GitHub

## C++ Style Guide

### Naming Conventions

- **Classes**: `PascalCase` (e.g., `HuffmanTree`, `FileHandler`)
- **Functions/Methods**: `snake_case` (e.g., `compress_text()`, `build_tree()`)
- **Variables**: `snake_case` (e.g., `original_text`, `frequency_table`)
- **Constants**: `UPPER_CASE` (e.g., `MAX_FREQUENCY`, `BUFFER_SIZE`)
- **Private members**: Prefix with underscore (e.g., `_root`, `_frequency_table`)

### Code Style

```cpp
// Use 4 spaces for indentation
class HuffmanTree {
private:
    HuffmanNode* _root;
    
public:
    // Use braces on same line
    void build_tree(const string& text) {
        // Implementation
    }
    
    // Use spaces around operators
    if (frequency > 0) {
        count++;
    }
    
    // Comments for complex logic
    for (int i = 0; i < size; i++) {
        // Process each node
    }
};
```

### Documentation

- Add comments for non-obvious code
- Use meaningful variable names
- Document public interfaces with brief descriptions
- Include example usage in complex functions

```cpp
/**
 * Encodes the given text using Huffman coding
 * @param text The text to encode
 * @return Binary encoded string
 */
string encode_text(const string& text);
```

## Commit Messages

Follow these guidelines for commit messages:

- Use the present tense ("Add feature" not "Added feature")
- Use the imperative mood ("Move cursor to..." not "Moves cursor to...")
- Limit the first line to 72 characters or less
- Reference issues and pull requests liberally after the first line

Examples:
```
Add Huffman tree visualization feature

Add encoding time analysis

Fix memory leak in tree deletion
Fixes #123

Update documentation for API endpoints
```

## Testing

- Write tests for new features
- Ensure all tests pass before submitting a pull request
- Test on multiple platforms if possible
- Include both positive and negative test cases

```bash
# Run existing tests
python tests/test_client.py

# Add your own tests in tests/ directory
```

## Documentation

- Update `README.md` for user-facing changes
- Update documentation in `docs/` directory for technical changes
- Update API documentation if endpoints change
- Include code examples for new features

## Project Structure

```
├── src/           # Implementation files
├── include/       # Header files
├── web/           # Web interface files
├── docs/          # Documentation
├── tests/         # Test files
├── bin/           # Compiled binaries
└── CMakeLists.txt # Build configuration
```

## Additional Notes

### Issue and Pull Request Labels

- `bug` - Something isn't working
- `enhancement` - New feature or request
- `documentation` - Improvements or additions to documentation
- `good first issue` - Good for newcomers
- `help wanted` - Extra attention is needed
- `question` - Further information is requested
- `wontfix` - This will not be worked on

## Getting Help

- Check existing [Issues](https://github.com/yourusername/huffman-sms-compressor/issues)
- Read the [Documentation](docs/)
- Ask in GitHub Discussions
- Join our [Community Chat](COMMUNITY.md) (if available)

## Recognition

Contributors will be recognized in:
- [README.md](README.md)
- [CONTRIBUTORS.md](CONTRIBUTORS.md)
- GitHub's contributor page

---

**Thank you for contributing! Happy coding! 🚀**
