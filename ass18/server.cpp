#include <winsock2.h>
#include <iostream>
#include <string>
#include <windows.h>
#include <process.h>
using namespace std;

unsigned __stdcall receiveMsg(void* arg) {
    SOCKET s = *static_cast<SOCKET*>(arg);
    char ch;
    string msg;

    while(recv(s, &ch, 1, 0) > 0) {
        if(ch == '\n') {
            cout << "Received: " << msg << endl;
            msg = "";
        }
        else
            msg += ch;
    }
    return 0;
}

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cerr << "Port 8080 is busy. Close the other server first." << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }
    listen(s, 1);

    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);
    if (c == INVALID_SOCKET) {
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Chat starts
    cout << "Chat started\n";
    HANDLE t = reinterpret_cast<HANDLE>(
        _beginthreadex(NULL, 0, receiveMsg, &c, 0, NULL));
    if (!t) {
        cerr << "Cannot start receive thread" << endl;
        closesocket(c);
        WSACleanup();
        return 1;
    }

    string msg;

    while(getline(cin, msg) && msg != "/quit") {
        msg += '\n';
        if(send(c, msg.c_str(), msg.size(), 0) != msg.size())
            break;
    }

    shutdown(c, SD_BOTH);
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);

    closesocket(c);
    closesocket(s);
    WSACleanup();
}
