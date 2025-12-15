import socket
import json

def send_request(method, path, body=None):
    """Send HTTP request to the server"""
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.connect(('localhost', 8080))
    
    # Build HTTP request
    request_line = f"{method} {path} HTTP/1.1\r\n"
    headers = "Host: localhost:8080\r\nContent-Type: application/json\r\n"
    
    if body:
        body_str = json.dumps(body)
        headers += f"Content-Length: {len(body_str)}\r\n"
        request = request_line + headers + "Connection: close\r\n\r\n" + body_str
    else:
        request = request_line + headers + "Connection: close\r\n\r\n"
    
    sock.sendall(request.encode())
    
    # Receive response
    response = b""
    while True:
        chunk = sock.recv(4096)
        if not chunk:
            break
        response += chunk
    
    sock.close()
    
    # Parse response
    response_str = response.decode('utf-8', errors='ignore')
    # Extract body (after headers)
    body_start = response_str.find('\r\n\r\n')
    if body_start != -1:
        return response_str[body_start + 4:]
    return response_str

# Test health check
print("=== Health Check ===")
response = send_request('GET', '/api/health')
print(response)

# Test compression
print("\n=== Compression Test ===")
response = send_request('POST', '/api/compress', {'text': 'hello world hello'})
print(response)

# Test decompression
print("\n=== Decompression Test ===")
response = send_request('POST', '/api/decompress', {'encoded': '101010', 'originalText': 'hello world'})
print(response)
