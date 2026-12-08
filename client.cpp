// POSIX TCP Client with RTT Measurement & Simulated Serial-to-TCP Frame Bridge (C++17)

#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <chrono>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>

int main(int argc, char* argv[]) {
    std::string host = (argc > 1) ? argv[1] : "127.0.0.1";
    int port = (argc > 2) ? std::stoi(argv[2]) : 9090;
    int count = (argc > 3) ? std::stoi(argv[3]) : 5;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "[!] Socket creation failed\n";
        return 1;
    }

    // 3-second receive timeout to catch stalled connections / packet loss
    timeval tv{3, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, host.c_str(), &serv_addr.sin_addr);

    if (connect(sock, reinterpret_cast<sockaddr*>(&serv_addr), sizeof(serv_addr)) < 0) {
        std::cerr << "[!] Connection failed to " << host << ":" << port << "\n";
        close(sock);
        return 1;
    }

    std::cout << "[*] Connected to " << host << ":" << port << " — sending " << count << " telemetry frames\n";
    char buffer[1024];

    for (int seq = 1; seq <= count; ++seq) {
        std::string frame = "FRAME|SEQ=" + std::to_string(seq) + "|SRC=UART0_SIM|STATUS=OK\n";
        auto t0 = std::chrono::steady_clock::now();

        send(sock, frame.c_str(), frame.size(), 0);
        std::memset(buffer, 0, sizeof(buffer));
        ssize_t n = recv(sock, buffer, sizeof(buffer) - 1, 0);

        auto t1 = std::chrono::steady_clock::now();
        auto rtt_us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        if (n > 0) {
            std::cout << "[SEQ " << seq << "] RTT=" << rtt_us << "us | Reply: " << std::string(buffer, n);
        } else {
            std::cerr << "[SEQ " << seq << "] TIMEOUT / No ACK received\n";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    close(sock);
    return 0;
}
