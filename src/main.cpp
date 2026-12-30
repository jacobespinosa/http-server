#include "../include/server.h"

int main() {
    Server myServer(8080);

    myServer.start();
    myServer.stop();
}

/*
    Minimal HTTP/1.1 Request:
    printf "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n" | nc localhost 8080

    POST Request with a Body:
    printf "POST /api/data HTTP/1.1\r\nHost: localhost:8080\r\nContent-Type: application/json\r\nContent-Length: 17\r\n\r\n{\"hello\":\"world\"}" | nc localhost 8080

*/