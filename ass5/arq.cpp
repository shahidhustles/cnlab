#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    int choice;
    cout << "1. Sender\n2. Receiver\n";
    cin >> choice;

    sockaddr_in self{}, peer{};

    self.sin_family = AF_INET;
    self.sin_port = htons(choice == 1 ? 9000 : 9001);
    self.sin_addr.s_addr = INADDR_ANY;

    peer.sin_family = AF_INET;
    peer.sin_port = htons(choice == 1 ? 9001 : 9000);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(s, (sockaddr*)&self, sizeof(self));

    if (choice == 1) {
        int n;
        cout << "Enter number of frames: ";
        cin >> n;

        DWORD timeout = 3000;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
                   (char*)&timeout, sizeof(timeout));

        char seq = '0', ack;

        for (int i = 0; i < n; ) {
            sendto(s, &seq, 1, 0,
                   (sockaddr*)&peer, sizeof(peer));

            cout << "Sent frame " << seq << endl;

            int r = recvfrom(s, &ack, 1, 0, NULL, NULL);

            if (r > 0 && ack == seq) {
                cout << "ACK " << ack << " received\n";
                seq = (seq == '0') ? '1' : '0';
                i++;
            }
            else {
                cout << "Timeout! Resending frame\n";
            }
        }
    }
    else {
        char seq, expected = '0';
        bool lost = true;

        while (true) {
            if (recvfrom(s, &seq, 1, 0, NULL, NULL) <= 0)
                continue;

            if (seq == expected) {
                cout << "Received frame " << seq << endl;
                expected = (expected == '0') ? '1' : '0';
            }
            else {
                cout << "Duplicate frame " << seq << endl;
            }

            if (lost) {
                cout << "Simulating ACK loss\n";
                lost = false;
                continue;
            }

            sendto(s, &seq, 1, 0,
                   (sockaddr*)&peer, sizeof(peer));

            cout << "ACK " << seq << " sent\n";
        }
    }

    closesocket(s);
    WSACleanup();
}
