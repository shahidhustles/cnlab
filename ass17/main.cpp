#include <iostream>
#include <fstream>
using namespace std;

unsigned int read4(ifstream &f) {
    unsigned int n = 0, place = 1;

    for(int i = 0; i < 4; i++) {
        n += f.get() * place;
        place *= 256;
    }
    return n;
}

int main() {
    ifstream f("capture.pcap", ios::binary);

    if(!f) {
        cout << "File not found";
        return 0;
    }

    f.ignore(20);
    int link = read4(f);

    if(link != 0 && link != 1) {
        cout << "Unsupported format";
        return 0;
    }

    int start = (link == 1) ? 14 : 4;
    int p[65536];

    while(true) {
        f.ignore(8);
        unsigned int n = read4(f);
        f.ignore(4);

        if(!f || n > 65536)
            break;

        for(int i = 0; i < n; i++)
            p[i] = f.get();

        if(!f) break;

        if(n < start + 20)
            continue;

        if(p[start] / 16 != 4)
            continue;

        int protocol = p[start + 9];
        int h = (p[start] % 16) * 4;
        int t = start + h;

        if(h < 20 || t + 4 > n)
            continue;

        if(protocol != 6 && protocol != 17)
            continue;

        cout << "\nProtocol: ";
        cout << (protocol == 6 ? "TCP" : "UDP");

        cout << "\nSource IP: ";
        for(int i = 12; i < 16; i++)
            cout << p[start+i] << (i==15 ? "" : ".");

        cout << "\nDestination IP: ";
        for(int i = 16; i < 20; i++)
            cout << p[start+i] << (i==19 ? "" : ".");

        cout << "\nTTL: " << p[start+8];

        cout << "\nSource Port: "
             << p[t]*256 + p[t+1];

        cout << "\nDestination Port: "
             << p[t+2]*256 + p[t+3];

        cout << "\n-------------------\n";
    }
}
