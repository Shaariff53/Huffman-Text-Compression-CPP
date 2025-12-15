@echo off
REM Test script for Huffman compression web server

echo Testing Huffman Compression Web Server...
echo.

REM Test 1: Health Check
echo Testing health check endpoint...
curl -X GET http://localhost:8080/api/health
echo.
echo.

REM Test 2: Compression Test
echo Testing compression endpoint...
curl -X POST http://localhost:8080/api/compress ^
  -H "Content-Type: application/json" ^
  -d "{\"text\":\"hello world hello\"}"
echo.
echo.

REM Test 3: Decompression Test (you would use actual encoded text)
echo Testing decompression endpoint...
curl -X POST http://localhost:8080/api/decompress ^
  -H "Content-Type: application/json" ^
  -d "{\"encoded\":\"101010\",\"originalText\":\"hello\"}"
echo.
echo.

echo Tests completed!
