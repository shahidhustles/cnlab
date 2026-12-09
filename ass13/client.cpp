#include <winsock2.h>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Packet {
    unsigned int seq;
    char data[1024];
};

bool transmit(SOCKET s, sockaddr_in addr,
              Packet &p, int size, int &seq) {

    p.seq = htonl(seq);

    for (int i = 0; i < 5; i++) {
        sendto(s, (char*)&p, 4 + size, 0,
               (sockaddr*)&addr, sizeof(addr));

        unsigned int ack;

        if (recvfrom(s, (char*)&ack, 4, 0,
                     NULL, NULL) == 4 &&
            ntohl(ack) == seq) {

            seq++;
            return true;
        }
    }

    return false;
}

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD timeout = 1000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    string name;
    cout << "Enter filename: ";
    cin >> name;

    ifstream file(name, ios::binary);

    if (!file || name.size() > 1024) {
        cout << "Invalid file";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    Packet p;
    int seq = 0;

    // Send filename
    name.copy(p.data, name.size());
    bool ok = transmit(s, addr, p, name.size(), seq);

    // Send file contents
    while (ok && file.read(p.data, 1024).gcount())
        ok = transmit(s, addr, p, file.gcount(), seq);

    // Indicate end of file
    if (ok && !file.bad())
        ok = transmit(s, addr, p, 0, seq);
    else
        ok = false;

    cout << (ok ? "File sent" : "Transfer failed");

    closesocket(s);
    WSACleanup();
}
