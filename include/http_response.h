// http_response.h
#pragma once
#include <string>
#include <sys/socket.h>

class HttpResponseHandler {
public:
    HttpResponseHandler(int client_fd)
        : client_fd(client_fd) {}

    bool sendHttp();
private:
    int client_fd;
};