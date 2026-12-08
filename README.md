# Networked Client-Server Communication & Packet Analysis System

A lightweight **C++17 POSIX TCP/IP** client-server system that exchanges framed telemetry (simulating a serial-to-Ethernet bridge), measures round-trip time (RTT), and documents **Wireshark** packet inspection filters used to diagnose retransmissions and half-open socket drops.

## Build & Run (Linux / macOS / GitHub Codespaces)
```bash
make

# Terminal 1: Start TCP server on port 9090
./bin/server 9090

# Terminal 2: Run client (sends 5 framed messages & prints RTT)
./bin/client 127.0.0.1 9090 5
```

## Capture Traffic with Wireshark / tcpdump
```bash
sudo tcpdump -i lo port 9090 -w capture.pcap
```
Open `capture.pcap` in Wireshark and apply the filters in `wireshark/display_filters.md`.
