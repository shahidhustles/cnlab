#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

string crc(string d, string g) {
    int n = d.size(), m = g.size();

    for (int i = 0; i <= n-m; i++)
        if (d[i] == '1')
            for (int j = 0; j < m; j++)
                d[i+j] = (d[i+j] == g[j]) ? '0' : '1';

    return d.substr(n-m+1);
}

int main() {
    WSADATA w;
    if (WSAStartup(MAKEWORD(2, 2), &w) != 0) return 1;
    string data, gen;
    cout << "Enter data: ";
    cin >> data;
    cout << "Enter generator: ";
    cin >> gen;

    string rem = crc(data + string(gen.size()-1, '0'), gen);
    string frame = data + rem;

    cout << "CRC: " << rem << endl;
    cout << "Frame: " << frame << endl;

    int pos;
    cout << "Error position (0 for none): ";
    cin >> pos;

    if (pos > 0 && pos <= frame.size())
        frame[pos-1] = (frame[pos-1]=='0') ? '1' : '0';

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5056);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0)
    {
        closesocket(s);
        WSACleanup();
        return 1;
    }

    string msg = gen + " " + frame;
    send(s, msg.c_str(), msg.size(), 0);
    shutdown(s, SD_SEND);

    char buf[1024];
    int n;
    while ((n = recv(s, buf, sizeof(buf), 0)) > 0)
        cout << string(buf, n);

    closesocket(s);
    WSACleanup();
}
