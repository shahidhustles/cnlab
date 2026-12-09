#include <winsock2.h>
#include <iostream>
#include <string>
#include <windows.h>
#include <process.h>
#include <atomic>
using namespace std;

atomic<bool> running(true);

unsigned __stdcall receiveMsg(void* arg) {
    SOCKET s = *static_cast<SOCKET*>(arg);
    char buffer[1024];
    int n;

    while(running) {
        n = recvfrom(s, buffer, 1023, 0, NULL, NULL);

        if(n == SOCKET_ERROR) {
            if (WSAGetLastError() == WSAETIMEDOUT) continue;
            break;
        }

        buffer[n] = '\0';
        cout << "Received: " << buffer << endl;
    }
    return 0;
}

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    int port, peerPort;

    cout << "Enter own port: ";
    cin >> port;

    cout << "Enter peer port: ";
    cin >> peerPort;

    cin.ignore();

    sockaddr_in local{}, peer{};

    local.sin_family = AF_INET;
    local.sin_port = htons(port);
    local.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cerr << "Cannot bind own port. Choose an unused port." << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }
    DWORD timeout = 200;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    peer.sin_family = AF_INET;
    peer.sin_port = htons(peerPort);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    HANDLE t = reinterpret_cast<HANDLE>(
        _beginthreadex(NULL, 0, receiveMsg, &s, 0, NULL));
    if (!t) {
        cerr << "Cannot start receive thread" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    string msg;
    cout << "Chat started\n";

    while(getline(cin, msg) && msg != "/quit") {
        sendto(s, msg.c_str(), msg.size(), 0,
               (sockaddr*)&peer, sizeof(peer));
    }
    running = false;
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    closesocket(s);
    WSACleanup();
}
