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
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client..." << endl;
    SOCKET c = accept(s, NULL, NULL);

    // File receiving
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    ofstream file("received_" + filename, ios::binary);

    char buffer[4096];
    int n;

    while ((n = recv(c, buffer, 4096, 0)) > 0)
        file.write(buffer, n);

    file.close();

    if (n == 0 && file)
        cout << "File received successfully";
    else
        cout << "Transfer failed";

    closesocket(c);
    closesocket(s);
    WSACleanup();
}
