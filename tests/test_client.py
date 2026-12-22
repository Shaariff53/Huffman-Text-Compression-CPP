"""End-to-end check of the HTTP API. Start the server first, then run this script."""

import json
import urllib.request

BASE_URL = "http://localhost:8080"


def call(path, body=None):
    data = json.dumps(body).encode() if body is not None else None
    request = urllib.request.Request(
        BASE_URL + path, data=data, headers={"Content-Type": "application/json"}
    )
    with urllib.request.urlopen(request, timeout=10) as response:
        return json.load(response)


def main():
    assert call("/api/health")["status"] == "online"

    for text in ("hello world hello", 'Commas, "quotes"\nand newlines', "long text, " * 2000):
        compressed = call("/api/compress", {"text": text})
        assert compressed["success"], compressed
        restored = call(
            "/api/decompress", {"encoded": compressed["encoded"], "originalText": text}
        )
        assert restored["decoded"] == text
        print(f"[PASS] {len(text)} chars, {compressed['spaceSaved']:.1f}% saved")

    print("All API checks passed")


if __name__ == "__main__":
    main()
