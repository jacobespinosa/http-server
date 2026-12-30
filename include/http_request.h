// http_request.h
#pragma once

#include <sys/socket.h>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <poll.h>
#include <cerrno>
#include <unordered_map>
#include <sstream>
#include <algorithm>

struct HttpRequest {
    std::string method;
    std::string target;
    std::string version;
    std::unordered_map<std::string, std::string> headers;
    std::string body;
};

class HttpRequestHandler {
public:
    HttpRequestHandler(int client_fd) 
        : client_fd(client_fd) {}

    bool recieveHttp();
    bool parseHttp();
private:
    int client_fd;
    std::string raw_request;
    HttpRequest requestData;

    bool parseRequestLine(std::istringstream& stream);
    bool parseHeaders(std::istringstream& stream);
    bool isValidRequest() const;
};