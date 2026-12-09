#include <winsock2.h>
#include <iostream>
#include <fstream>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Connection failed";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int ch, n;
    char buffer[1024];

    cout << "1. Hello\n2. File Transfer\n";
    cin >> ch;

    if (ch == 1) {
        send(s, "Hello from Client", 17, 0);
        shutdown(s, SD_SEND);

        while ((n = recv(s, buffer, 1024, 0)) > 0)
            cout.write(buffer, n);
    }
    else if (ch == 2) {
        ifstream file("sample.txt", ios::binary);

        if (file) {
            while (file.read(buffer, 1024) || file.gcount()) {
                int total = 0;
                int size = file.gcount();

                while (total < size) {
                    n = send(s, buffer + total, size - total, 0);
                    if (n <= 0) {
                        closesocket(s);
                        WSACleanup();
                        return 1;
                    }
                    total += n;
                }
            }
        }
        else
            cout << "File not found";
    }

    closesocket(s);
    WSACleanup();
}
