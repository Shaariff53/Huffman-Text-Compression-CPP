#include "httplib.h"
#include "json.hpp"
#include "HUFFMAN_TREE.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace httplib;
using json = nlohmann::json;
using namespace std;

void enableCORS(Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type");
}

int main() {
    Server svr;

    cout << "============================================" << endl;
    cout << "    C++ HUFFMAN WEB SERVER STARTED" << endl;
    cout << "============================================" << endl;
    cout << "Server running at: http://localhost:8080" << endl;
    cout << "Waiting for frontend requests..." << endl;
    cout << "Press Ctrl+C to stop the server" << endl;
    cout << "============================================\n" << endl;

    
    svr.Get("/", [](const Request&, Response& res) {
        
        ifstream file("web/Index.html");
        if (!file.is_open()) file.open("Index.html");
        if (file.is_open()) {
            stringstream buffer;
            buffer << file.rdbuf();
            res.set_content(buffer.str(), "text/html");
            file.close();
        } else {
            res.set_content("<h1>Index.html not found</h1>", "text/html");
        }
    });

    
    svr.Get("/api/health", [](const Request&, Response& res) {
        enableCORS(res);
        json response;
        response["status"] = "online";
        response["message"] = "C++ Backend is running!";
        res.set_content(response.dump(), "application/json");
        cout << "[✓] Health check request received" << endl;
    });

    
    svr.Post("/api/compress", [](const Request& req, Response& res) {
        enableCORS(res);
        
        try {
            cout << "\n[→] Compress request received from frontend" << endl;
            
            
            json input = json::parse(req.body);
            string text = input["text"];
            
            cout << "[*] Input text length: " << text.length() << " characters" << endl;
            
            
            ofstream originalFile("original_text.txt");
            originalFile << text;
            originalFile.close();
            cout << "[✓] Original text saved to original_text.txt" << endl;
            
            cout << "[*] Running C++ Huffman compression..." << endl;

            
            HuffmanTree tree;
            tree.build_tree(text);
            string encoded = tree.encode_text(text);

            
            ofstream encodedFile("encoded.txt");
            encodedFile << encoded;
            encodedFile.close();
            cout << "[✓] Encoded text saved to encoded.txt" << endl;

            cout << "[✓] Compression complete!" << endl;

            
            int originalSize = text.length();
            int originalBits = originalSize * 8;
            int compressedSize = encoded.length();
            double ratio = ((double)compressedSize / originalBits) * 100;
            double saved = 100 - ratio;

            cout << "[*] Original: " << originalSize << " bytes (" << originalBits << " bits)" << endl;
            cout << "[*] Compressed: " << compressedSize << " bits" << endl;
            cout << "[*] Space saved: " << saved << "%" << endl;

            
            json response;
            response["success"] = true;
            response["encoded"] = encoded;
            response["originalSize"] = originalSize;
            response["compressedSize"] = compressedSize;
            response["compressionRatio"] = ratio;
            response["spaceSaved"] = saved;

            res.set_content(response.dump(), "application/json");
            cout << "[←] Response sent to frontend\n" << endl;

        } catch (const exception& e) {
            cout << "[✗] Error: " << e.what() << endl;
            json error;
            error["success"] = false;
            error["error"] = e.what();
            res.set_content(error.dump(), "application/json");
        }
    });

    
    svr.Post("/api/decompress", [](const Request& req, Response& res) {
        enableCORS(res);
        
        try {
            cout << "\n[→] Decompress request received from frontend" << endl;
            
            json input = json::parse(req.body);
            string encoded = input["encoded"];
            string originalText = input["originalText"];

            cout << "[*] Running C++ Huffman decompression..." << endl;

            
            HuffmanTree tree;
            tree.build_tree(originalText);  
            string decoded = tree.decode_text(encoded);

            
            ofstream decodedFile("decoded.txt");
            decodedFile << decoded;
            decodedFile.close();
            cout << "[✓] Decoded text saved to decoded.txt" << endl;

            cout << "[✓] Decompression complete!" << endl;
            cout << "[*] Decoded text length: " << decoded.length() << " characters" << endl;

            json response;
            response["success"] = true;
            response["decoded"] = decoded;

            res.set_content(response.dump(), "application/json");
            cout << "[←] Response sent to frontend\n" << endl;

        } catch (const exception& e) {
            cout << "[✗] Error: " << e.what() << endl;
            json error;
            error["success"] = false;
            error["error"] = e.what();
            res.set_content(error.dump(), "application/json");
        }
    });

    
    svr.Options("/api/compress", [](const Request&, Response& res) {
        enableCORS(res);
        res.set_content("", "text/plain");
    });
    
    svr.Options("/api/decompress", [](const Request&, Response& res) {
        enableCORS(res);
        res.set_content("", "text/plain");
    });

    
    cout << "Starting server..." << endl;
    if (!svr.listen("127.0.0.1", 8080)) {
        cerr << "Error: Could not start server on port 8080!" << endl;
        cerr << "Make sure port 8080 is not already in use." << endl;
        return 1;
    }

    return 0;
}





