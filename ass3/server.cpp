#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 1);

    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    char b[1024];
    string frame;
    int k;

    while ((k = recv(c, b, sizeof(b), 0)) > 0)
        frame += string(b, k);

    // Hamming error detection
    int n = frame.size(), h[20], error = 0;

    for (int i=1; i<=n; i++)
        h[i] = frame[i-1] - '0';

    for (int p=1; p<=n; p*=2) {
        int parity = 0;

        for (int i=1; i<=n; i++)
            if (i & p)
                parity ^= h[i];

        if (parity)
            error += p;
    }

    // Error correction
    string result;

    if (error > n)
        result = "Invalid syndrome";
    else {
        if (error) {
            result = "Error at position: " + to_string(error);
            h[error] ^= 1;
        }
        else
            result = "No Error";

        result += "\nCorrected bits: ";
        for (int i=1; i<=n; i++)
            result += char(h[i]+'0');

        result += "\nOriginal data: ";
        for (int i=1; i<=n; i++)
            if (i & (i-1))
                result += char(h[i]+'0');
    }

    cout << result;
    send(c, result.c_str(), result.size(), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();
}
