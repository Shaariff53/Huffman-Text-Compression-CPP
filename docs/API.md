# REST API Reference

## Base URL

```
http://localhost:8080
```

## Endpoints

### 1. Health Check

Check if the server is running and responsive.

**Request:**
```
GET /api/health
```

**Response (200 OK):**
```json
{
    "status": "online",
    "message": "C++ Backend is running!"
}
```

**Example:**
```bash
curl http://localhost:8080/api/health
```

---

### 2. Compress Text

Compresses the provided text using Huffman encoding.

**Request:**
```
POST /api/compress
Content-Type: application/json

{
    "text": "Your text to compress here"
}
```

**Response (200 OK):**
```json
{
    "success": true,
    "encoded": "binary_encoded_data",
    "original_size": 25,
    "compressed_size": 15,
    "compression_ratio": "60%",
    "time_ms": 5,
    "frequency_table": {
        "Y": 1,
        "o": 2,
        "u": 1,
        "r": 3
        ...
    }
}
```

**Error Response (400 Bad Request):**
```json
{
    "success": false,
    "error": "Empty text provided"
}
```

**Example:**
```bash
curl -X POST http://localhost:8080/api/compress \
  -H "Content-Type: application/json" \
  -d '{"text": "Hello World"}'
```

---

### 3. Decompress Text

Decompresses previously encoded text.

**Request:**
```
POST /api/decompress
Content-Type: application/json

{
    "encoded": "binary_encoded_data",
    "frequency_table": { ... }
}
```

**Response (200 OK):**
```json
{
    "success": true,
    "decoded": "Your text to compress here",
    "time_ms": 3
}
```

**Error Response (400 Bad Request):**
```json
{
    "success": false,
    "error": "Invalid encoded data"
}
```

**Example:**
```bash
curl -X POST http://localhost:8080/api/decompress \
  -H "Content-Type: application/json" \
  -d '{"encoded": "...", "frequency_table": {...}}'
```

---

### 4. Get HTML Interface

Serves the web interface for interactive compression.

**Request:**
```
GET /
```

**Response (200 OK):**
```html
<!DOCTYPE html>
<!-- Web interface HTML -->
```

---

## CORS Headers

All API responses include CORS headers for cross-origin requests:

```
Access-Control-Allow-Origin: *
Access-Control-Allow-Methods: POST, GET, OPTIONS
Access-Control-Allow-Headers: Content-Type
```

---

## Error Codes

| Code | Description |
|------|-------------|
| 200 | Request successful |
| 400 | Bad request (invalid JSON, empty text) |
| 404 | Endpoint not found |
| 500 | Server error |

---

## Request/Response Examples

### Complete Compression Workflow

**Step 1: Compress**
```bash
curl -X POST http://localhost:8080/api/compress \
  -H "Content-Type: application/json" \
  -d '{
    "text": "The quick brown fox jumps over the lazy dog"
  }'
```

**Response:**
```json
{
    "success": true,
    "encoded": "0010110111001011...",
    "original_size": 44,
    "compressed_size": 28,
    "compression_ratio": "63.6%",
    "time_ms": 2,
    "frequency_table": {
        "T": 1, "h": 2, "e": 3, "q": 1, ...
    }
}
```

**Step 2: Decompress**
```bash
curl -X POST http://localhost:8080/api/decompress \
  -H "Content-Type: application/json" \
  -d '{
    "encoded": "0010110111001011...",
    "frequency_table": {
        "T": 1, "h": 2, "e": 3, "q": 1, ...
    }
}'
```

**Response:**
```json
{
    "success": true,
    "decoded": "The quick brown fox jumps over the lazy dog",
    "time_ms": 1
}
```

---

## Rate Limiting

Currently, no rate limiting is implemented. For production use, consider adding:
- Request throttling (max requests per minute)
- File size limits
- Timeout management

---

## Authentication

Currently, no authentication is required. For production, consider adding:
- API key authentication
- JWT token validation
- OAuth2 integration

---

## Best Practices

1. **Handle Errors Gracefully**
   - Check `success` field in response
   - Display error messages to users
   - Implement retry logic for network issues

2. **Optimize Payload**
   - Compress large texts in chunks if needed
   - Use gzip compression for HTTP requests
   - Minimize frequency table transmission

3. **Performance**
   - Cache compression results for identical texts
   - Use async requests in web interface
   - Implement request debouncing

4. **Security**
   - Validate all user inputs
   - Use HTTPS in production
   - Implement rate limiting

---

## Client Examples

### JavaScript (Fetch API)

```javascript
// Compress
async function compress(text) {
    const response = await fetch('/api/compress', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ text })
    });
    return await response.json();
}

// Decompress
async function decompress(encoded, frequencyTable) {
    const response = await fetch('/api/decompress', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ encoded, frequency_table: frequencyTable })
    });
    return await response.json();
}
```

### Python (Requests)

```python
import requests
import json

def compress(text):
    response = requests.post(
        'http://localhost:8080/api/compress',
        json={'text': text}
    )
    return response.json()

def decompress(encoded, freq_table):
    response = requests.post(
        'http://localhost:8080/api/decompress',
        json={'encoded': encoded, 'frequency_table': freq_table}
    )
    return response.json()
```

### cURL Examples

```bash
# Health check
curl http://localhost:8080/api/health

# Compress
curl -X POST http://localhost:8080/api/compress \
  -H "Content-Type: application/json" \
  -d '{"text": "Hello World"}'

# Decompress
curl -X POST http://localhost:8080/api/decompress \
  -H "Content-Type: application/json" \
  -d '{"encoded": "...", "frequency_table": {...}}'
```

---

For implementation details, see [Architecture Documentation](ARCHITECTURE.md).
