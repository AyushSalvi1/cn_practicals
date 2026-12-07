# Computer Networks Practicals

A complete collection of Computer Networks lab practicals featuring **C++ (Winsock2)** networking programs, **Cisco Packet Tracer** (`.pkt`) network topologies, and **PCAP** packet-capture analysis.

---

## Practicals Index

| # | Topic | Type / Protocol | Key Files | Port |
| :-: | :--- | :--- | :--- | :-: |
| `1/` | **Line Coding Schemes** (Unipolar NRZ, Polar NRZ, NRZ-I, Bipolar AMI, Manchester, Differential Manchester) | C++ (Standalone) | `1.cpp`, `1s.cpp` | — |
| `2/` | **Basic Network Topology** | Cisco Packet Tracer | `Practical_2_Blank_9.0.0.pkt` | — |
| `3/` | **Hamming Code & CRC** (Error Detection & Correction) | C++ (UDP / TCP / Standalone) | `3.cpp`, `3s.cpp`, `3tcp.cpp`, `hamming.cpp`, `crc.cpp`, `sender.cpp`, `receiver.cpp` | `5000` / `8080` |
| `4/` | **Cyclic Redundancy Check (CRC)** | C++ (UDP / TCP) | `4.cpp`, `4s.cpp`, `4tcp.cpp` | `5001` |
| `5/` | **Stop-and-Wait ARQ** (with optional ACK loss simulation) | C++ (UDP / TCP) | `5.cpp`, `5s.cpp`, `5tcp.cpp` | `5002` |
| `6/` | **Go-Back-N ARQ** (Window `4`, Mod `8`) | C++ (UDP / TCP) | `6.cpp`, `6s.cpp`, `6tcp.cpp` | `5003` |
| `7/` | **Selective Repeat ARQ** (Window `4`, Mod `8`) | C++ (UDP / TCP) | `7.cpp`, `7s.cpp`, `7tcp.cpp` | `5004` |
| `8/` | **OSPF Routing Topology** | Cisco Packet Tracer | `OSPF_Topology_9.0.0.pkt` | — |
| `9/` | **RIP Routing Topology** | Cisco Packet Tracer | `RIP_Topology_9.0.0.pkt` | — |
| `10/` | **TCP Hello & File Transfer** | C++ (TCP) | `10.cpp`, `10s.cpp`, `sample.txt`, `received_file.txt` | `5005` |
| `11/` | **TCP Arithmetic & Trigonometry Calculator** | C++ (TCP) | `11.cpp`, `11s.cpp` | `5006` |
| `12/` | **TCP Audio / Video File Transfer** | C++ (TCP) | `12.cpp`, `12s.cpp` | `5007` |
| `13/` | **UDP File Transfer (with ACKs & Retries)** | C++ (UDP) | `13.cpp`, `13s.cpp` | `5008` |
| `15/` | **IP Subnetting Topology** | Cisco Packet Tracer | `Subnetting_Topology_9.0.0.pkt` | — |
| `16/` | **DNS Lookup (Forward & Reverse)** | C++ (`getaddrinfo` / `getnameinfo`) | `16.cpp`, `16s.cpp` | — |
| `17/` | **PCAP Packet Analyzer** (Ethernet, IPv4, TCP, UDP headers) | C++ (File I/O) | `17.cpp`, `17s.cpp`, `capture.pcap`, `analysis.txt` | — |
| `18/` | **TCP Two-Way Chat** (Multithreaded) | C++ (TCP) | `18.cpp`, `18s.cpp` | `5009` |
| `19/` | **UDP Peer-to-Peer Chat** (Multithreaded) | C++ (UDP) | `19.cpp`, `19s.cpp` | CLI args (e.g. `5010` / `5011`) |

> **Note:** `*s.cpp` files are compact/simplified versions of the corresponding practicals, and `*tcp.cpp` files (`3`–`7`) provide TCP socket variants alongside the UDP implementations.

---

## Reference Documents

- `CN_List of experiments.docx` — Lab experiment list
- `cn practicals.pdf` — Practical manual / reference notes

---

## Prerequisites

- **C++ Programs:** Windows with MinGW `g++` (uses Winsock2: `<winsock2.h>`, `<ws2tcpip.h>`)
- **Packet Tracer Files (`.pkt`):** Cisco Packet Tracer (version 9.0.0+)
- **Traffic Inspection (Optional):** Wireshark (each socket program includes Wireshark filter notes such as `udp.port == 5003` or `tcp.port == 5005`)

---

## Building & Running

Pre-built `.exe` binaries are included in most folders. To compile from source with `g++`:

### Standalone programs (no Winsock required)
```powershell
g++ 1/1.cpp -o 1/1.exe
g++ 17/17.cpp -o 17/17.exe
```

### Winsock2 programs (link `-lws2_32`)
```powershell
g++ 10/10.cpp -o 10/10.exe -lws2_32
```
*(Add `-pthread` if your MinGW toolchain requires it for `18/` and `19/`.)*

### Quick CLI Usage Examples

- **Hamming Code (`3/3.cpp`):**
  ```powershell
  .\3\3.exe recv 5000
  .\3\3.exe send 127.0.0.1 5000 A 7 5
  ```
- **CRC (`4/4.cpp`):**
  ```powershell
  .\4\4.exe recv
  .\4\4.exe send 1011001 5
  ```
- **Stop-and-Wait / Go-Back-N / Selective Repeat (`5/`, `6/`, `7/`):**
  ```powershell
  .\5\5.exe recv          # or: .\5\5.exe recv loss
  .\5\5.exe send ABCD

  .\6\6.exe recv
  .\6\6.exe send ABCDEFGH 2

  .\7\7.exe recv
  .\7\7.exe send ABCDEFGH 2
  ```
- **TCP Hello & File Transfer (`10/`):**
  ```powershell
  .\10\10.exe server
  .\10\10.exe hello
  .\10\10.exe file 10\sample.txt
  ```
- **TCP Calculator (`11/`):**
  ```powershell
  .\11\11.exe server
  .\11\11.exe arith 10 + 20
  .\11\11.exe trig sin 30
  ```
- **TCP / UDP File Transfer (`12/`, `13/`):**
  ```powershell
  .\12\12.exe recv
  .\12\12.exe audio audio.mp3

  .\13\13.exe recv
  .\13\13.exe send text sample.txt
  ```
- **PCAP Analyzer (`17/`):**
  ```powershell
  .\17\17.exe 17\capture.pcap
  ```
- **TCP & UDP Chat (`18/`, `19/`):**
  ```powershell
  # TCP Chat
  .\18\18.exe server
  .\18\18.exe client

  # UDP Peer-to-Peer Chat
  .\19\19.exe 5010 5011
  .\19\19.exe 5011 5010
  ```
