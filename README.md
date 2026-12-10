# CN Lab Exam

C++ implementations of Computer Networks lab assignments — line coding, error detection
and correction, sliding-window flow control, and socket programming with the Winsock 2 API.

Each folder is one assignment and is self-contained. `client.cpp` / `server.cpp` pairs are
meant to be run side by side, usually in two terminals on the same machine.

## Assignments

| Folder | Topic | Files |
| --- | --- | --- |
| `ass1` | Digital-to-digital line encoding: Unipolar NRZ, Polar NRZ-L, Polar NRZ-I, Polar RZ, Bipolar AMI, Manchester, Differential Manchester, drawn as an ASCII waveform | `main.cpp` |
| `ass3` | Hamming code over TCP — client builds the codeword, server computes the syndrome and corrects a single flipped bit | `client.cpp`, `server.cpp` |
| `ass4` | CRC error detection over TCP (bitwise division, divisor supplied at runtime) | `client.cpp`, `server.cpp` |
| `ass5` | Stop-and-Wait ARQ over UDP, with menu to run as sender or receiver | `arq.cpp` |
| `ass6` | Go-Back-N sliding window over UDP, configurable window size and sequence bits | `gbn.cpp` |
| `ass7` | Selective Repeat over UDP, per-frame timers and out-of-order buffering | `sr.cpp` |
| `ass10` | Menu-driven TCP server: "Hello" exchange or binary file transfer | `client.cpp`, `server.cpp`, `sample.txt` |
| `ass11` | TCP remote scientific calculator — client sends `op value`, server evaluates (`sin`, `cos`, `tan`, `sqrt`, `log`, arithmetic) | `client.cpp`, `server.cpp` |
| `ass12` | Audio and video transfer over TCP — binary mode carries any media file, filename negotiated before the payload, saved as `received_<name>` | `client.cpp`, `server.cpp` |
| `ass13` | UDP file transfer with a framed `Packet { seq, data[1024] }` struct and per-packet ACKs | `client.cpp`, `server.cpp` |
| `ass17` | Classic `.pcap` file parser — walks the global header and per-packet records and reports DNS / HTTP traffic (takes `capture.pcap` in the working directory) | `main.cpp`, `note.txt` |
| `ass18` | Multi-threaded TCP chat using `_beginthreadex` for a concurrent receive loop | `client.cpp`, `server.cpp` |
| `ass19` | Multi-threaded UDP chat between two peers using `recvfrom` in a worker thread | `chat.cpp` |

`ass2`, `ass9`, and the rest of the numbering are not present — the set follows the lab
sheet, not a contiguous sequence.

## Building

These programs use `<winsock2.h>`, so they build on Windows.

With MinGW / g++:

```bash
g++ ass3/server.cpp -o server.exe -lws2_32
g++ ass3/client.cpp -o client.exe -lws2_32
```

With MSVC:

```bat
cl ass3\server.cpp ws2_32.lib
cl ass3\client.cpp ws2_32.lib
```

Then run `server.exe` in one terminal and `client.exe` in another. Default ports are
`8080` for TCP programs, `9000` / `9001` for the UDP ARQ programs.

`ass17` needs a capture file. The steps to produce one with Wireshark are in
`ass17/note.txt`; save it as classic pcap (`capture.pcap`) next to the binary.

## Notes

- The line-coding output in `ass1` is plain ASCII, so it prints correctly in any terminal.
- Assignments 5, 6 and 7 are sender/receiver in a single file — pick a role from the menu and
  run the same binary twice.
- Nothing here depends on a build system; every folder compiles standalone.
