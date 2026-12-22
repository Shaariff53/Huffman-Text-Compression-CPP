#ifndef HTTPLIB_H
#define HTTPLIB_H

// Minimal HTTP server written for this project. Its interface mirrors a small part of
// cpp-httplib, but it is not that library.

#include <string>
#include <cctype>
#include <cstdlib>
#include <functional>
#include <map>
#include <iostream>
#include <sstream>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>
#include <cerrno>
#include <csignal>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
using SOCKET = int;
constexpr SOCKET INVALID_SOCKET = -1;
constexpr int SOCKET_ERROR = -1;
inline int closesocket(SOCKET s) { return ::close(s); }
inline int WSAGetLastError() { return errno; }
#endif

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
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed" << std::endl;
            return false;
        }
#else
        // A client closing early must not terminate the server.
        std::signal(SIGPIPE, SIG_IGN);
#endif

        SOCKET ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (ListenSocket == INVALID_SOCKET) {
            std::cerr << "socket failed: " << WSAGetLastError() << std::endl;
            return false;
        }

#ifndef _WIN32
        int reuse = 1;
        setsockopt(ListenSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
#endif

        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_port = htons(static_cast<unsigned short>(port));
        if (inet_pton(AF_INET, host.c_str(), &address.sin_addr) != 1) {
            std::cerr << "invalid host: " << host << std::endl;
            closesocket(ListenSocket);
            return false;
        }

        if (bind(ListenSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR ||
            ::listen(ListenSocket, SOMAXCONN) == SOCKET_ERROR) {
            std::cerr << "bind/listen failed: " << WSAGetLastError() << std::endl;
            closesocket(ListenSocket);
            return false;
        }

        std::cout << "Server listening on " << host << ":" << port << std::endl;
        
        // Accept client connections in a loop
        while (true) {
            SOCKET ClientSocket = accept(ListenSocket, NULL, NULL);
            if (ClientSocket == INVALID_SOCKET) {
                std::cerr << "accept failed: " << WSAGetLastError() << std::endl;
                closesocket(ListenSocket);
                return false;
            }
            
            std::thread(&Server::handle_client, this, ClientSocket).detach();
        }
        
    }
    
private:
    std::map<std::string, Handler> get_handlers;
    std::map<std::string, Handler> post_handlers;
    std::map<std::string, Handler> options_handlers;
    
    static constexpr size_t MAX_REQUEST_BYTES = 1024 * 1024;

    static Handler find_handler(const std::map<std::string, Handler>& handlers, const std::string& path) {
        auto it = handlers.find(path.substr(0, path.find('?')));
        return it == handlers.end() ? nullptr : it->second;
    }

    static size_t content_length(const std::string& headers) {
        std::istringstream lines(headers);
        std::string line;
        while (std::getline(lines, line)) {
            size_t colon = line.find(':');
            if (colon == std::string::npos) continue;
            std::string name = line.substr(0, colon);
            for (char& c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (name == "content-length") return std::strtoul(line.c_str() + colon + 1, nullptr, 10);
        }
        return 0;
    }

    // Reads the headers and then the full body announced by Content-Length.
    static bool read_request(SOCKET client, std::string& request) {
        char buffer[8192];
        size_t expected = std::string::npos;
        while (request.size() < expected) {
            auto n = recv(client, buffer, sizeof(buffer), 0);
            if (n <= 0) return false;
            request.append(buffer, static_cast<size_t>(n));
            size_t header_end = request.find("\r\n\r\n");
            if (expected == std::string::npos && header_end != std::string::npos) {
                size_t length = content_length(request.substr(0, header_end));
                if (length > MAX_REQUEST_BYTES) return false;
                expected = header_end + 4 + length;
            }
            if (request.size() > MAX_REQUEST_BYTES + sizeof(buffer)) return false;
        }
        return true;
    }

    void handle_client(SOCKET ClientSocket) {
        std::string request;
        if (read_request(ClientSocket, request)) {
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
                handler = find_handler(get_handlers, path);
            } else if (method == "POST") {
                handler = find_handler(post_handlers, path);
            } else if (method == "OPTIONS") {
                handler = find_handler(options_handlers, path);
            }
            
            if (handler) {
                handler(req, res);
            } else {
                res.status = 404;
                res.set_content("Not Found", "text/plain");
            }
            
            
            std::string response_str = res.build_response_string();
            size_t sent = 0;
            while (sent < response_str.size()) {
                auto n = send(ClientSocket, response_str.data() + sent, static_cast<int>(response_str.size() - sent), 0);
                if (n <= 0) break;
                sent += static_cast<size_t>(n);
            }
        }

        closesocket(ClientSocket);
    }
};

} 

#endif 
