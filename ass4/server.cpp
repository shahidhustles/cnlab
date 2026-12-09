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
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5056);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&addr, sizeof(addr)) < 0)
    {
        closesocket(s);
        WSACleanup();
        return 1;
    }

    listen(s, 1);
    cout << "Waiting for client...\n";

    SOCKET c = accept(s, NULL, NULL);
    if (c == INVALID_SOCKET) { closesocket(s); WSACleanup(); return 1; }

    char buf[1024];
    string msg;
    int n;

    while ((n = recv(c, buf, sizeof(buf), 0)) > 0)
        msg += string(buf, n);

    int p = msg.find(' ');
    string gen = msg.substr(0, p);
    string frame = msg.substr(p+1);

    string rem = crc(frame, gen);

    cout << "Received frame: " << frame << endl;
    cout << "Remainder: " << rem << endl;

    string result = (rem == string(gen.size()-1, '0'))
                  ? "No Error\n" : "Error Detected\n";

    cout << result;
    send(c, result.c_str(), result.size(), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();
}
