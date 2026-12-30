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

    if (!parseRequestLine(stream)) {
        return false;
    }

    if (!parseHeaders(stream)) {
        return false;
    }

    return isValidRequest();
}

bool HttpRequestHandler::parseRequestLine(std::istringstream& stream) {
    std::string line;

    if (!std::getline(stream, line, '\n')) {
        return false;
    }

    if (line.empty() || line.back() != '\r') {
        return false;
    }

    line.pop_back();

    std::istringstream iss(line);

    if (!(iss >> requestData.method >> requestData.target >> requestData.version)) {
        return false;
    }

    std::string extra;

    if (iss >> extra) {
        return false;
    }

    return true;
}

bool HttpRequestHandler::parseHeaders(std::istringstream& stream) {
    const std::string whitespace = " \t\n\r\f\v";
    std::string headerLine;

    while (std::getline(stream, headerLine, '\n')) {
        if (headerLine.empty() || headerLine.back() != '\r') {
            return false;
        }

        headerLine.pop_back();

        if (headerLine.empty()) {
            return true;
        }

        size_t colonIdx = headerLine.find(':');

        if (colonIdx == std::string::npos) {
            return false;
        }

        std::string header = headerLine.substr(0, colonIdx);
        std::string value  = stringUtils::trim(headerLine.substr(colonIdx + 1));

        // empty header or whitespace in header
        if (header.empty() || header.find_first_of(whitespace) != std::string::npos) {
            return false;
        }

        header = stringUtils::tolower(header);

        // reject duplicate host and content-length headers
        if ((header == "host" || header == "content-length") &&
            requestData.headers.contains(header)) {
            return false;
        }

        requestData.headers[header] = value;
    }

    return false;
}

bool HttpRequestHandler::isValidRequest() const {
    const auto& headers = requestData.headers;

    if (requestData.method.empty() || requestData.method != "GET") {
        return false;
    }
    else if (requestData.target.empty() || !requestData.target.starts_with('/')) {
        return false;
    }
    else if (requestData.version != "HTTP/1.1") {
        return false;
    }
    else if (!headers.contains("host") || headers.at("host").empty()) {
        return false;
    }
    else if (headers.contains("transfer-encoding")) {
        return false;
    }
    else if (headers.contains("content-length") && headers.at("content-length") != "0") {
        return false;
    }

    return true;
}