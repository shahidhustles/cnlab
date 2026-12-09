
#include <iostream>
#include <string>
#include <winsock2.h>
#include <chrono>
#include <sstream>
using namespace std;

unsigned long long nowMs() {
    return chrono::duration_cast<chrono::milliseconds>(
        chrono::steady_clock::now().time_since_epoch()).count() + 1;
}

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    int choice, m;

    cout << "1. Sender\n2. Receiver\n";
    cin >> choice;

    sockaddr_in self{}, peer{};

    self.sin_family = AF_INET;
    self.sin_port = htons(choice == 1 ? 9000 : 9001);
    self.sin_addr.s_addr = INADDR_ANY;

    peer.sin_family = AF_INET;
    peer.sin_port = htons(choice == 1 ? 9001 : 9000);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(s, (sockaddr*)&self, sizeof(self)) == SOCKET_ERROR) {
        cerr << "Cannot bind port. Close other ARQ/GBN/SR programs. Error: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char buf[32];

    if (choice == 1) {
    cout << "Enter number of sequence bits: ";
    cin >> m;

    if (m < 1 || m > 8)
        return 0;

    int mod = 1 << m;
    int window = mod / 2;

    cout << "Window size: " << window << endl;

        int n;
        cout << "Enter number of frames: ";
        cin >> n;

        if (n < 1 || n > 1000)
            return 0;

        bool acked[1000] = {};
        unsigned long long sent[1000] = {};

        DWORD timeout = 100;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
                   (char*)&timeout, sizeof(timeout));

        int base = 0;

        while (base < n) {

            for (int i = base; i < n && i < base + window; i++) {

                if (acked[i])
                    continue;

                if (sent[i] == 0 ||
                    nowMs() - sent[i] >= 3000) {

                    string msg = to_string(i % mod) + " " + to_string(mod);

                    sendto(s, msg.c_str(), msg.size(), 0,
                           (sockaddr*)&peer, sizeof(peer));

                    if (sent[i] == 0)
                        cout << "Sent frame " << i % mod << endl;
                    else
                        cout << "Resent frame " << i % mod << endl;

                    sent[i] = nowMs();
                }
            }

            int r = recvfrom(s, buf, 31, 0, NULL, NULL);

            if (r > 0) {
                buf[r] = '\0';
                int ack = stoi(buf);

                int d = (ack - base % mod + mod) % mod;
                int i = base + d;

                if (d < window && i < n) {
                    acked[i] = true;
                    cout << "ACK " << ack << " received\n";
                }
            }

            while (base < n && acked[base])
                base++;
        }
    }
    else {
        bool received[256] = {};
        bool lost = false;
        int expected = 0;
        cout << "Waiting for sender..." << endl;

        while (true) {
            int r = recvfrom(s, buf, 31, 0, NULL, NULL);

            if (r <= 0)
                continue;

            buf[r] = '\0';
            int frame, mod;
            istringstream packet(buf);
            if (!(packet >> frame >> mod) || mod < 2 || mod > 256 ||
                (mod & (mod - 1)) != 0 || frame < 0 || frame >= mod)
                continue;
            int window = mod / 2;

            if (frame == 1 && !lost) {
                cout << "Frame 1 lost\n";
                lost = true;
                continue;
            }

            int d = (frame - expected + mod) % mod;

            if (d < window) {

                received[frame] = true;

                cout << "Received frame " << frame << endl;

                if (frame != expected)
                    cout << "Buffered frame " << frame << endl;

                while (received[expected]) {
                    cout << "Delivered frame " << expected << endl;

                    received[expected] = false;
                    expected = (expected + 1) % mod;
                }
            }

            string ack = to_string(frame);

            sendto(s, ack.c_str(), ack.size(), 0,
                   (sockaddr*)&peer, sizeof(peer));
            cout << "ACK " << ack << " sent" << endl;
        }
    }

    closesocket(s);
    WSACleanup();
}

