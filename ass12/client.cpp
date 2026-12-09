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

    // File sending
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Connection failed";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char buffer[4096];

    while (file.read(buffer, 4096) || file.gcount()) {
        int total = 0;
        int size = file.gcount();

        while (total < size) {
            int n = send(s, buffer + total, size - total, 0);

            if (n <= 0) {
                cout << "Transfer failed";
                closesocket(s);
                WSACleanup();
                return 1;
            }

            total += n;
        }
    }

    cout << "File sent successfully";

    file.close();
    closesocket(s);
    WSACleanup();
}
