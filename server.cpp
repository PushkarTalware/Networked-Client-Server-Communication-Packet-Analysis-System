// Lightweight POSIX TCP Telemetry Server (C++17)
// Demonstrates socket options (SO_REUSEADDR, SO_KEEPALIVE), framed messaging, and ACK replies.

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    int port = (argc > 1) ? std::stoi(argv[1]) : 9090;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "[!] Failed to create socket\n";
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(server_fd, SOL_SOCKET, SO_KEEPALIVE, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "[!] Bind failed on port " << port << "\n";
        close(server_fd);
        return 1;
    }

    listen(server_fd, 5);
    std::cout << "[*] TCP Server listening on 0.0.0.0:" << port << " (Ctrl+C to stop)\n";

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_fd < 0) continue;

        char ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip_str, INET_ADDRSTRLEN);
        std::cout << "[+] Connection accepted from " << ip_str << ":" << ntohs(client_addr.sin_port) << "\n";

        char buffer[1024];
        while (true) {
            std::memset(buffer, 0, sizeof(buffer));
            ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0) break;

            std::string msg(buffer, bytes);
            std::cout << "    [RX] " << msg;
            std::string ack = "ACK:" + msg;
            send(client_fd, ack.c_str(), ack.size(), 0);
        }

        std::cout << "[-] Client disconnected: " << ip_str << "\n";
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
