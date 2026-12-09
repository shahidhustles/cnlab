#include <winsock2.h>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Packet {
    unsigned int seq;
    char data[1024];
};

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{}, client{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));

    cout << "Waiting for file...\n";

    Packet p;
    int len = sizeof(client);
    int expected = 0;
    ofstream file;
    bool done = false;

    while (true) {
        int n = recvfrom(s, (char*)&p, sizeof(p), 0,
                         (sockaddr*)&client, &len);

        if (n < 0) break;
        if (n < 4) continue;

        int seq = ntohl(p.seq);

        if (seq == expected && !done) {
            if (seq == 0) {
                string name(p.data, n - 4);
                file.open("received_" + name, ios::binary);
            }
            else if (n == 4) {
                file.close();
                done = true;

                DWORD timeout = 6000;
                setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
                           (char*)&timeout, sizeof(timeout));

                cout << "File received\n";
            }
            else {
                file.write(p.data, n - 4);
            }

            if (!file) break;

            expected++;
        }

        // Send acknowledgement
        if (seq == expected - 1)
            sendto(s, (char*)&p.seq, 4, 0,
                   (sockaddr*)&client, len);
    }

    closesocket(s);
    WSACleanup();
}
