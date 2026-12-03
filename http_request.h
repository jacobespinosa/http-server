// http_request.h
#pragma once

#include <sys/socket.h>
#include <iostream>
#include <vector>

class HttpRequestHandler {
public:
    HttpRequestHandler(int client_fd) 
        : client_fd(client_fd) {}

    bool recieveHttp();
private:
    int client_fd;
};