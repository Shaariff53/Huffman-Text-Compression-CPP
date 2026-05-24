# System Architecture

## Overview

Huffman SMS Compressor is built with a modular architecture consisting of four main components:

```
┌─────────────────────────────────────────────────┐
│            Web Interface (HTML/JS)              │
└────────────────────┬────────────────────────────┘
                     │ HTTP
┌────────────────────▼────────────────────────────┐
│       REST API Server (C++ httplib)             │
└────────────────────┬────────────────────────────┘
                     │
┌────────────────────▼────────────────────────────┐
│    Compression Engine (Huffman Algorithm)      │
└────────────────────┬────────────────────────────┘
                     │
┌────────────────────▼────────────────────────────┐
│      File & Data Management Layer               │
└─────────────────────────────────────────────────┘
```

## Component Details

### 1. **Compression Engine** (`HUFFMAN_TREE`)

The core algorithm implementation responsible for all compression/decompression operations.

**Key Classes:**
- `HuffmanTree` - Main compression engine
- `HuffmanNode` - Tree node structure
- `Compare_the_Nodes` - Custom comparator for priority queue

**Responsibilities:**
- Frequency analysis of input text
- Huffman tree construction using min-heap (priority queue)
- Huffman code generation for each character
- Text encoding and decoding
- Tree management and cleanup

**Time Complexity:**
- Tree Building: O(n log n) where n = alphabet size
- Encoding: O(m) where m = text length
- Decoding: O(m) where m = encoded text length

**Space Complexity:**
- O(n) for frequency table and codes array
- O(n) for priority queue (max n/2 nodes)
- O(h) for recursion stack where h = tree height

### 2. **File Handler** (`FileHandling`)

Manages all file I/O operations and compression statistics.

**Key Classes:**
- `FileHandler` - Encapsulates file operations

**Responsibilities:**
- Reading input text files
- Writing encoded binary data
- Writing decoded text files
- Calculating and displaying compression statistics
- Error handling for file operations

**Features:**
- File size calculation
- Compression ratio computation
- Processing time measurement
- Robust error messages

### 3. **Compressor Coordinator** (`SMS_COMPRESSOR`)

High-level orchestrator that coordinates between the compression engine and file handler.

**Key Classes:**
- `SMS_Compressor` - Main coordinator class

**Responsibilities:**
- Orchestrating compress operations
- Orchestrating decompress operations
- User interaction (CLI menu)
- Integration of engine and file handler
- Input validation

**Interface:**
```
compress()     → Read file → Build tree → Encode → Write & stats
decompress()   → Read encoded file → Build tree → Decode → Write
show_menu()    → Interactive CLI for user
```

### 4. **REST API Server** (`server.cpp`)

Web server providing HTTP endpoints for compression operations.

**Technology Stack:**
- **Framework**: cpp-httplib (single-header HTTP library)
- **Serialization**: nlohmann/json (JSON library)
- **Port**: 8080

**Key Features:**
- CORS support for cross-origin requests
- JSON request/response handling
- Health check endpoint
- Static file serving (HTML/CSS/JS)
- RESTful API design

**Endpoints:**
```
GET  /              - Serves Index.html
GET  /api/health    - Health check
POST /api/compress  - Compress text
POST /api/decompress- Decompress text
```

## Data Flow

### Compression Flow

```
User Input (File/API)
        ↓
    Read Data
        ↓
    Frequency Analysis
        ↓
    Build Huffman Tree
        ↓
    Generate Codes
        ↓
    Encode Text
        ↓
    Write Output
        ↓
    Display Statistics
```

### Decompression Flow

```
Encoded Data
        ↓
    Read Encoded File
        ↓
    Reconstruct Tree (from original frequencies)
        ↓
    Decode Text
        ↓
    Write Output
```

## Class Hierarchy

```
HuffmanNode
    └── Represents individual tree node

HuffmanTree
    ├── Contains: HuffmanNode* root
    ├── Contains: frequency_table[256]
    ├── Contains: huffman_codes[256]
    └── Contains: min_heap (priority queue)

FileHandler
    ├── input_file (string)
    ├── encoded_file (string)
    ├── decoded_file (string)
    └── Methods: read, write, stats

SMS_Compressor
    ├── Contains: HuffmanTree tree
    ├── Contains: FileHandler file_handler
    ├── original_text (string)
    └── encoded_text (string)
```

## Memory Management

### Dynamic Allocation
- Huffman tree nodes allocated on heap
- Proper cleanup in destructors
- No memory leaks (uses RAII pattern)

### Optimization Techniques
- Frequency table uses fixed array (256 elements for ASCII)
- Min-heap for efficient tree building
- String operations optimized with references
- Direct file I/O without intermediate buffers for large files

## Algorithm Details

### Huffman Coding Steps

1. **Frequency Counting**
   ```
   For each character in text:
       frequency[char]++
   ```

2. **Min-Heap Construction**
   ```
   For each character with frequency > 0:
       Create node with (character, frequency)
       Insert into min-heap
   ```

3. **Tree Building**
   ```
   While heap size > 1:
       Extract two nodes with minimum frequency
       Create parent node with combined frequency
       Insert parent back into heap
   ```

4. **Code Generation** (DFS Traversal)
   ```
   generateCodes(node, prefix):
       If leaf node:
           huffman_codes[node.char] = prefix
       Else:
           generateCodes(node.left, prefix + "0")
           generateCodes(node.right, prefix + "1")
   ```

5. **Encoding**
   ```
   encoded = ""
   For each character in text:
       encoded += huffman_codes[character]
   ```

6. **Decoding**
   ```
   result = ""
   current_node = root
   For each bit in encoded:
       If bit == "0":
           current_node = current_node.left
       Else:
           current_node = current_node.right
       
       If current_node is leaf:
           result += current_node.char
           current_node = root
   ```

## Scalability Considerations

### Current Limitations
- Single-threaded processing
- Loads entire file into memory
- Limited to 256 ASCII characters
- No streaming support

### Future Improvements
- Multi-threading for large files
- Streaming compression/decompression
- Extended character set (UTF-8)
- Incremental encoding/decoding
- WebAssembly for browser execution

## Security Considerations

1. **Input Validation**
   - File existence checks
   - Empty file handling
   - Buffer overflow prevention

2. **Error Handling**
   - Try-catch blocks for exceptions
   - Graceful degradation
   - User-friendly error messages

3. **Resource Management**
   - Fixed array sizes prevent overflow
   - Memory properly deallocated
   - No dangling pointers

## Performance Metrics

| Operation | Time | Space |
|-----------|------|-------|
| Tree Building | O(n log n) | O(n) |
| Encoding | O(m) | O(m) |
| Decoding | O(m) | O(m) |
| Total (avg text) | ~100ms | O(n+m) |

## Testing Strategy

1. **Unit Tests**
   - Test frequency counting
   - Test tree building
   - Test encoding/decoding pairs

2. **Integration Tests**
   - Test file I/O
   - Test compression roundtrip
   - Test statistics calculation

3. **System Tests**
   - Test CLI interface
   - Test REST API endpoints
   - Test error scenarios

## Deployment Architecture

```
┌─────────────────────────────────────────┐
│        Client (Browser)                 │
│        http://localhost:8080            │
└────────────┬────────────────────────────┘
             │
┌────────────▼────────────────────────────┐
│        C++ Server (Port 8080)           │
│        - HTTP Server                    │
│        - Compression Engine             │
│        - File Operations                │
└─────────────────────────────────────────┘
```

---

For more information, see [API Reference](API.md) and [Algorithm Details](ALGORITHM.md).
