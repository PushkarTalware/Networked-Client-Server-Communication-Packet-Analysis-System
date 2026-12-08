# Packet Analysis & Connectivity Troubleshooting Notes

## Issue Diagnosed
During initial testing, idle client connections silently dropped after network interface resets, causing `recv()` to hang indefinitely without raising an error.

## Wireshark Findings
- Filtered capture with `tcp.port == 9090 && (tcp.analysis.retransmission || tcp.flags.reset == 1)`.
- Observed repeated **TCP Retransmissions** followed by a **TCP RST** from the server after a half-open socket state.

## Fix Applied
1. Enabled `SO_KEEPALIVE` on the server socket (`src/server.cpp`) to detect dead peers.
2. Configured a 3-second `SO_RCVTIMEO` receive timeout on the client (`src/client.cpp`) so dropped frames are logged immediately instead of hanging.
