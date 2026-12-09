#include <winsock2.h>
#include <iostream>
#include <string>
#include <sstream>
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

    int choice;
    string op;
    double a, b;
    ostringstream message;
    cout << "1. Arithmetic\n2. Trigonometric\nEnter choice: ";
    if (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cout << "Invalid choice\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    if (choice == 1) {
        cout << "Enter operator (+, -, *, /): ";
        cin >> op;
        if (op != "+" && op != "-" && op != "*" && op != "/") {
            cout << "Invalid operator\n";
            closesocket(s);
            WSACleanup();
            return 1;
        }
        cout << "Enter first operand: ";
        cin >> a;
        cout << "Enter second operand: ";
        cin >> b;
        if (cin) message << op << " " << a << " " << b;
    }
    else {
        cout << "Enter function (sin, cos, tan): ";
        cin >> op;
        if (op != "sin" && op != "cos" && op != "tan") {
            cout << "Invalid function\n";
            closesocket(s);
            WSACleanup();
            return 1;
        }
        cout << "Enter angle in degrees: ";
        cin >> a;
        if (cin) message << op << " " << a;
    }
    if (!cin) {
        cout << "Invalid number\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }
    string request = message.str();

    request += '\n';
    send(s, request.c_str(), request.size(), 0);

    char buffer[1024];
    int n;

    cout << "Result: ";

    while ((n = recv(s, buffer, 1024, 0)) > 0)
        cout.write(buffer, n);

    cout << endl;
    closesocket(s);
    WSACleanup();
}
