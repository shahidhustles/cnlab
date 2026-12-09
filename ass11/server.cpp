#include <winsock2.h>
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
using namespace std;

string calculate(string request) {
    stringstream ss(request);
    string op;
    double a, b;

    if (!(ss >> op >> a))
        return "Invalid input";

    double rad = a * acos(-1) / 180;

    if (op == "sin") return to_string(sin(rad));
    if (op == "cos") return to_string(cos(rad));
    if (op == "tan") {
        if (abs(cos(rad)) < 1e-12)
            return "Undefined";
        return to_string(tan(rad));
    }

    if (!(ss >> b)) return "Enter two numbers";

    if (op == "+") return to_string(a + b);
    if (op == "-") return to_string(a - b);
    if (op == "*") return to_string(a * b);
    if (op == "/") {
        if (b == 0) return "Division by zero";
        return to_string(a / b);
    }

    return "Invalid operation";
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
        cerr << "Cannot bind port 8080. Close the other server first." << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }
    listen(s, 1);

    cout << "Server ready\n";

    while (true) {
        SOCKET c = accept(s, NULL, NULL);

        if (c == INVALID_SOCKET) break;

        string request;
        char ch;

        while (recv(c, &ch, 1, 0) == 1 && ch != '\n')
            request += ch;

        string result = calculate(request);

        cout << request << " = " << result << endl;

        send(c, result.c_str(), result.size(), 0);

        closesocket(c);
    }

    closesocket(s);
    WSACleanup();
}
