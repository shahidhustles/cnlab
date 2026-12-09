#include <iostream>
#include <string>
using namespace std;

// Common drawing function
void draw(int a[], int n) {
    for (int r = 1; r >= -1; r--) {
        cout << (r >= 0 ? " " : "") << r << " : ";

        for (int i = 0; i < n; i++) {
            int next = (i < n-1) ? a[i+1] : a[i];

            cout << (a[i] == r ? "--" : "  ");

            if (a[i] == next)
                cout << (a[i] == r ? "-" : " ");
            else if ((a[i]-r)*(next-r) <= 0)
                cout << "|";
            else
                cout << " ";
        }
        cout << endl;
    }
}

// 1. Unipolar NRZ
void unipolarNRZ(string s, int a[], int &n) {
    for (char c : s) {
        int b = c - '0';
        a[n++] = b;
        a[n++] = b;
    }
}

// 2. Polar NRZ-L
void polarNRZL(string s, int a[], int &n) {
    for (char c : s) {
        int level = (c == '1') ? 1 : -1;
        a[n++] = level;
        a[n++] = level;
    }
}

// 3. Polar NRZ-I
void polarNRZI(string s, int a[], int &n) {
    int level = -1;

    for (char c : s) {
        if (c == '1')
            level = -level;

        a[n++] = level;
        a[n++] = level;
    }
}

// 4. Polar RZ
void polarRZ(string s, int a[], int &n) {
    for (char c : s) {
        int level = (c == '1') ? 1 : -1;
        a[n++] = level;
        a[n++] = 0;
    }
}

// 5. Bipolar AMI
void bipolarAMI(string s, int a[], int &n) {
    int level = 1;

    for (char c : s) {
        if (c == '1') {
            a[n++] = level;
            a[n++] = level;
            level = -level;
        }
        else {
            a[n++] = 0;
            a[n++] = 0;
        }
    }
}

// 6. Manchester (IEEE)
void manchester(string s, int a[], int &n) {
    for (char c : s) {
        int level = (c == '1') ? -1 : 1;
        a[n++] = level;
        a[n++] = -level;
    }
}

// 7. Differential Manchester
void diffManchester(string s, int a[], int &n) {
    int level = -1;

    for (char c : s) {
        if (c == '0')
            level = -level;

        a[n++] = level;

        level = -level;

        a[n++] = level;
    }
}

// Menu-driven main function
int main() {
    string s;
    int a[200], n = 0, ch;

    cout << "Enter bits: ";
    cin >> s;

    if (s.length() > 100 ||
        s.find_first_not_of("01") != string::npos) {
        cout << "Invalid binary input";
        return 0;
    }

    cout << "\n1. Unipolar NRZ\n";
    cout << "2. Polar NRZ-L\n";
    cout << "3. Polar NRZ-I\n";
    cout << "4. Polar RZ\n";
    cout << "5. Bipolar AMI\n";
    cout << "6. Manchester\n";
    cout << "7. Differential Manchester\n";

    cout << "\nEnter choice: ";
    cin >> ch;

    switch (ch) {
        case 1: unipolarNRZ(s, a, n); break;
        case 2: polarNRZL(s, a, n); break;
        case 3: polarNRZI(s, a, n); break;
        case 4: polarRZ(s, a, n); break;
        case 5: bipolarAMI(s, a, n); break;
        case 6: manchester(s, a, n); break;
        case 7: diffManchester(s, a, n); break;

        default:
            cout << "Invalid choice";
            return 0;
    }

    draw(a, n);

    return 0;
}
