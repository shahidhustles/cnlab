
#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
using namespace std;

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
        cerr << "Cannot bind port. Close any other ARQ/GBN programs using it. Error: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char buf[32];

    if (choice == 1) {
        cout << "Enter number of sequence bits: ";
        cin >> m;
        if (m < 1 || m > 8) {
            closesocket(s);
            WSACleanup();
            return 0;
        }
        int mod = 1 << m;
        int window = mod - 1;
        cout << "Window size: " << window << endl;

        int n;
        cout << "Enter number of frames: ";
        cin >> n;

        DWORD timeout = 3000;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
                   (char*)&timeout, sizeof(timeout));

        int base = 0, next = 0;

        while (base < n) {

            while (next < n && next < base + window) {
                string msg = to_string(next % mod) + " " + to_string(mod);

                sendto(s, msg.c_str(), msg.size(), 0,
                       (sockaddr*)&peer, sizeof(peer));

                cout << "Sent frame " << next % mod << endl;
                next++;
            }

            int r = recvfrom(s, buf, 31, 0, NULL, NULL);

            if (r > 0) {
                buf[r] = '\0';
                int ack = stoi(buf);

                cout << "ACK " << ack << " received\n";

                int d = (ack - base % mod + mod) % mod;

                if (d < next - base)
                    base = base + d + 1;
            }
            else {
                cout << "Timeout! Going back to "
                     << base % mod << endl;

                next = base;
            }
        }
    }
    else {
        int expected = 0;
        bool lost = false;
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

            if (frame == 1 && !lost) {
                cout << "Frame 1 lost\n";
                lost = true;
                continue;
            }

            if (frame == expected) {
                cout << "Received frame " << frame << endl;
                expected = (expected + 1) % mod;
            }
            else {
                cout << "Discarded frame " << frame << endl;
            }

            string ack = to_string((expected - 1 + mod) % mod);

            sendto(s, ack.c_str(), ack.size(), 0,
                   (sockaddr*)&peer, sizeof(peer));
            cout << "ACK " << ack << " sent" << endl;
        }
    }

    closesocket(s);
    WSACleanup();
}

