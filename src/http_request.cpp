#include "http_request.h"
#include "utils/stringUtils.h"

bool HttpRequestHandler::recieveHttp() {
    const int BUFFER_SIZE = 4096; // 4 KB
    const int MAX_HEADER_SIZE = 16384; // 16 KB
    std::string request = "";
    std::vector<char> buffer(BUFFER_SIZE);

    // while not found end of header
    while (request.find("\r\n\r\n") == std::string::npos) {
        ssize_t bytes_read = recv(client_fd, buffer.data(), BUFFER_SIZE, 0);

        if (bytes_read == -1) {
            std::perror("recv() failed");
            return false;
        }

        if (bytes_read == 0) {
            std::cout << "Client disconnected\n";
            return false;
        }

        request.append(buffer.data(), bytes_read);

        // Determine the header size
        size_t header_end = request.find("\r\n\r\n");

        size_t header_size = (header_end == std::string::npos)
            ? request.size()
            : header_end + 4;

        if (header_size > MAX_HEADER_SIZE) {
            return false;
        }
    }

    raw_request = request;

    if (!parseHttp()) {
        return false;
    }

    std::cout << "First Line: " << requestData.method << " " << requestData.target << " " << requestData.version << std::endl;

    for (const auto& [key, value] : requestData.headers) {
        std::cout << key << ": " << value << std::endl;
    }


    return true;
}

bool HttpRequestHandler::parseHttp() {
    std::istringstream stream(raw_request);
    std::string firstLine;
    std::string headerLine;

    // Parse first line
    if (!std::getline(stream, firstLine, '\n')) {
        return false;
    }

    if (!firstLine.empty() && firstLine.back() == '\r') {
        firstLine.pop_back();
    }

    std::istringstream iss(firstLine);

    if (!(iss >> requestData.method >> requestData.target >> requestData.version)) {
        return false;
    }

    // Parse headers
    while (std::getline(stream, headerLine, '\n')) {
        if (!headerLine.empty() && headerLine.back() == '\r') {
            headerLine.pop_back();
            
            // End of header
            if (headerLine.empty()) {
                break;
            }
        }

        size_t colonIdx = headerLine.find(':');

        if (colonIdx == std::string::npos) {
            return false;
        }

        std::string header = headerLine.substr(0, colonIdx);
        std::string value  = stringUtils::trim(headerLine.substr(colonIdx + 1));

        if (header.empty()) {
            return false;
        }

        header = stringUtils::tolower(header);

        requestData.headers[header] = value;
    }

    return true;
}