#include "http_response.h"

bool HttpResponseHandler::sendHttp() {
    const std::string body = "Connection Made!";

    const std::string response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "Connection: close\r\n"
        "\r\n" +
        body;

    // TODO: handle partial sends and SIGPIPE
    ssize_t bytes_sent = send(client_fd, response.data(), response.size(), 0);
    if (bytes_sent == -1) {
        std::perror("send() failed");
        return false;
    }
    return true;
}