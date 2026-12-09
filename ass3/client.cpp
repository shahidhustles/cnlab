#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    string data, frame;
    cout << "Enter data: ";
    cin >> data;

    int m = data.size(), r = 0;

    while ((1 << r) < m+r+1)
        r++;

    int n = m+r;
    int h[20] = {0};

    // Place data bits
    for (int i=1, j=0; i<=n; i++)
        if (i & (i-1))
            h[i] = data[j++] - '0';

    // Calculate parity bits
    for (int p=1; p<=n; p*=2)
        for (int i=1; i<=n; i++)
            if (i != p && (i & p))
                h[p] ^= h[i];

    cout << "Sender bits: ";
    for (int i=1; i<=n; i++)
        cout << h[i];

    cout << "\nEnter modified bits: ";
    cin >> frame;

    // Socket programming
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&a, sizeof(a)) != 0)
        return 1;

    send(s, frame.c_str(), frame.size(), 0);
    shutdown(s, SD_SEND);

    char b[1024];
    int k;
    while ((k = recv(s, b, sizeof(b), 0)) > 0)
        cout << string(b, k);

    closesocket(s);
    WSACleanup();
}
