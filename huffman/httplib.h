#ifndef HTTPLIB_H
#define HTTPLIB_H

#include <string>
#include <functional>
#include <map>
#include <iostream>
#include <sstream>
#include <thread>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <vector>

#pragma comment(lib, "ws2_32.lib")

namespace httplib {

class Request {
public:
    std::string body;
    std::map<std::string, std::string> params;
    std::string method;
    std::string path;
};

class Response {
public:
    std::map<std::string, std::string> headers;
    std::string body;
    int status = 200;
    
    void set_header(const std::string& key, const std::string& value) {
        headers[key] = value;
    }
    
    void set_content(const std::string& content, const std::string& content_type) {
        body = content;
        set_header("Content-Type", content_type);
    }
    
    std::string build_response_string() const {
        std::ostringstream oss;
        oss << "HTTP/1.1 " << status << " OK\r\n";
        for (const auto& [key, value] : headers) {
            oss << key << ": " << value << "\r\n";
        }
        oss << "Content-Length: " << body.length() << "\r\n";
        oss << "\r\n" << body;
        return oss.str();
    }
};

class Server {
public:
    using Handler = std::function<void(const Request&, Response&)>;
    
    void Get(const std::string& path, Handler handler) {
        get_handlers[path] = handler;
    }
    
    void Post(const std::string& path, Handler handler) {
        post_handlers[path] = handler;
    }
    
    void Options(const std::string& path, Handler handler) {
        options_handlers[path] = handler;
    }
    
    bool listen(const std::string& host, int port) {
        WSADATA wsaData;
        SOCKET ListenSocket = INVALID_SOCKET;
        SOCKET ClientSocket = INVALID_SOCKET;
        
        // Initialize Winsock
        int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (iResult != 0) {
            std::cerr << "WSAStartup failed: " << iResult << std::endl;
            return false;
        }
        
        struct addrinfo *result = NULL, *ptr = NULL, hints;
        
        ZeroMemory(&hints, sizeof(hints));
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_protocol = IPPROTO_TCP;
        hints.ai_flags = AI_PASSIVE;
        
        // Resolve the server address and port
        iResult = getaddrinfo(NULL, std::to_string(port).c_str(), &hints, &result);
        if (iResult != 0) {
            std::cerr << "getaddrinfo failed: " << iResult << std::endl;
            WSACleanup();
            return false;
        }
        
        // Create a SOCKET for connecting to server
        ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
        if (ListenSocket == INVALID_SOCKET) {
            std::cerr << "socket failed: " << WSAGetLastError() << std::endl;
            freeaddrinfo(result);
            WSACleanup();
            return false;
        }
        
        // Setup the TCP listening socket
        iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
        if (iResult == SOCKET_ERROR) {
            std::cerr << "bind failed: " << WSAGetLastError() << std::endl;
            freeaddrinfo(result);
            closesocket(ListenSocket);
            WSACleanup();
            return false;
        }
        
        freeaddrinfo(result);
        
        iResult = ::listen(ListenSocket, SOMAXCONN);
        if (iResult == SOCKET_ERROR) {
            std::cerr << "listen failed: " << WSAGetLastError() << std::endl;
            closesocket(ListenSocket);
            WSACleanup();
            return false;
        }
        
        std::cout << "Server listening on 0.0.0.0:" << port << std::endl;
        
        // Accept client connections in a loop
        while (true) {
            ClientSocket = accept(ListenSocket, NULL, NULL);
            if (ClientSocket == INVALID_SOCKET) {
                std::cerr << "accept failed: " << WSAGetLastError() << std::endl;
                closesocket(ListenSocket);
                WSACleanup();
                return false;
            }
            
            std::thread(&Server::handle_client, this, ClientSocket).detach();
        }
        
        closesocket(ListenSocket);
        WSACleanup();
        return true;
    }
    
private:
    std::map<std::string, Handler> get_handlers;
    std::map<std::string, Handler> post_handlers;
    std::map<std::string, Handler> options_handlers;
    
    void handle_client(SOCKET ClientSocket) {
        char recvbuf[8192] = {0};
        int iResult;
        
        
        iResult = recv(ClientSocket, recvbuf, sizeof(recvbuf) - 1, 0);
        if (iResult > 0) {
            std::string request(recvbuf, iResult);
            
            
            Request req;
            Response res;
            
            
            std::istringstream iss(request);
            std::string method, path, http_version;
            iss >> method >> path >> http_version;
            
            
            size_t body_start = request.find("\r\n\r\n");
            if (body_start != std::string::npos) {
                req.body = request.substr(body_start + 4);
            }
            
            req.method = method;
            req.path = path;
            
            std::cout << "[→] " << method << " " << path << std::endl;
            
            
            Handler handler = nullptr;
            
            if (method == "GET") {
                for (const auto& [pattern, h] : get_handlers) {
                    if (path == pattern || path.find(pattern) == 0) {
                        handler = h;
                        break;
                    }
                }
            } else if (method == "POST") {
                for (const auto& [pattern, h] : post_handlers) {
                    if (path == pattern || path.find(pattern) == 0) {
                        handler = h;
                        break;
                    }
                }
            } else if (method == "OPTIONS") {
                for (const auto& [pattern, h] : options_handlers) {
                    if (path == pattern || path.find(pattern) == 0) {
                        handler = h;
                        break;
                    }
                }
            }
            
            if (handler) {
                handler(req, res);
            } else {
                res.status = 404;
                res.set_content("Not Found", "text/plain");
            }
            
            
            std::string response_str = res.build_response_string();
            send(ClientSocket, response_str.c_str(), (int)response_str.length(), 0);
        } else if (iResult == 0) {
            std::cout << "Connection closing..." << std::endl;
        } else {
            std::cerr << "recv failed: " << WSAGetLastError() << std::endl;
        }
        
        closesocket(ClientSocket);
    }
};

} 

#endif 
