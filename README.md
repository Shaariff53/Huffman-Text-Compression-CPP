# Huffman SMS Compressor

Lossless text compression with Huffman coding, written from scratch in C++17. It has a command-line tool, a small HTTP API and a browser interface.

Built as a Data Structures project to apply trees, priority queues and prefix codes to a practical problem: fitting more text into a short message.

## Features

- Huffman tree built with a min-heap, producing optimal prefix codes for the input
- Compress and decompress from a menu-driven CLI
- HTTP API and web page for trying it interactively
- Size statistics comparing 8-bit text with the encoded bit count
- No third-party dependencies. The HTTP server and JSON parser are small headers written for this project
- Runs on Linux and Windows

## How it works

```mermaid
flowchart LR
    A[Text] --> B[Count byte frequencies]
    B --> C[Min-heap of leaf nodes]
    C --> D[Merge two smallest until one tree remains]
    D --> E[Left = 0, right = 1]
    E --> F[Encoded bits]
    F --> G[Walk tree to decode]
```

Frequent characters get short codes and rare characters get long ones. No code is a prefix of another, so the bit stream decodes without separators. Building the tree takes O(n + k log k) for n input bytes and k distinct bytes.

## Build

Requires a C++17 compiler and CMake 3.10+.

```bash
git clone https://github.com/Shaariff53/Huffman-Text-Compression-CPP.git
cd Huffman-Text-Compression-CPP
cmake -S . -B build
cmake --build build
```

## Usage

### Web interface and API

Run the server from the repository root so it can find `web/Index.html`, then open <http://localhost:8080>.

```bash
./build/bin/server
```

| Method | Endpoint | Body | Returns |
|---|---|---|---|
| GET | `/api/health` | none | `status`, `message` |
| POST | `/api/compress` | `{"text": "..."}` | `encoded`, `originalSize` (bytes), `compressedSize` (bits), `compressionRatio`, `spaceSaved` |
| POST | `/api/decompress` | `{"encoded": "0101...", "originalText": "..."}` | `decoded` |

```bash
curl -X POST http://localhost:8080/api/compress \
  -H "Content-Type: application/json" \
  -d '{"text": "hello world hello"}'
```

### Command line

The CLI reads `original_text.txt` from the current directory and writes `encoded.txt` and `decoded.txt`.

```bash
echo "Meet me at the station at 9" > original_text.txt
./build/bin/huffman
```

Choose `1` to compress, `2` to decompress and `3` to exit.

## Tests

```bash
ctest --test-dir build --output-on-failure   # algorithm and JSON tests
python3 tests/test_client.py                 # API checks, with the server running
```

## Project structure

```text
├── include/            # Headers, including the minimal HTTP and JSON helpers
├── src/
│   ├── HUFFMAN_TREE.cpp      # Frequency table, tree, encode and decode
│   ├── SMS_COMPRESSOR.cpp    # CLI workflow
│   ├── FileHandling.cpp      # File I/O and statistics
│   ├── DRIVER_FUNCTION.cpp   # CLI entry point
│   └── server.cpp            # HTTP API
├── tests/              # C++ unit tests and API check
└── web/Index.html      # Browser interface
```

## Limitations

- Encoded output is written as readable `0` and `1` characters. The statistics count bits, so `encoded.txt` itself is larger than the input until the bits are packed.
- The tree is not stored with the output. The CLI must decompress in the same session, and the API needs the original text to rebuild the tree.
- The reported savings do not include the cost of sending the code table.
- The HTTP server is for local demonstration. It listens on `127.0.0.1` only.

## Possible next steps

- Pack the bit stream into bytes
- Store a canonical code table with the output so it can be decoded independently

## Authors

Laiba Tahir and Shaariff Mujtaba Bhatti.

## License

[MIT](LICENSE)
