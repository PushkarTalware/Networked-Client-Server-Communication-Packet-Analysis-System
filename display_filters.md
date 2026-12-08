# Wireshark Display Filters for Troubleshooting

| Purpose | Display Filter |
| :--- | :--- |
| Isolate lab TCP traffic | `tcp.port == 9090` |
| Spot packet loss / retransmissions | `tcp.port == 9090 && tcp.analysis.retransmission` |
| Spot abrupt connection resets (RST) | `tcp.port == 9090 && tcp.flags.reset == 1` |
| Spot handshake failures (SYN without SYN-ACK) | `tcp.flags.syn == 1 && tcp.flags.ack == 0` |
| Spot receiver buffer saturation | `tcp.analysis.zero_window` |
