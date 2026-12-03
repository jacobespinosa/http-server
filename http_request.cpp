#include "http_request.h"

bool HttpRequestHandler::recieveHttp() {
    const int BUFFER_SIZE = 4096; // 4 KB
    ssize_t bytes_read;

    std::vector<char> buffer(BUFFER_SIZE);

    bytes_read = recv(client_fd, buffer.data(), BUFFER_SIZE, 0);

    if (bytes_read == -1) {
        std::perror("recv() failed");
        return false;
    }

    if (bytes_read == 0) {
        std::cout << "Client disconnected\n";
        return false;
    }

    for (ssize_t i = 0; i < bytes_read; i++) {
        std::cout << buffer[i];
    }

    return true;
}