#include <iostream>
#include <cstdlib>
using namespace std;

const char* names[] = {
    "January", "February", "March", "April",
    "May", "June", "July", "August",
    "September", "October", "November", "December"
};

bool leap(int y) {
    return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
}

int days(int m, int y) {
    if (m == 2) return leap(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

int start(int m, int y) {
    long long n = y - 1;
    long long d = 365 * n + n / 4 - n / 100 + n / 400 + 1;

    for (int i = 1; i < m; i++)
        d += days(i, y);

    return d % 7;
}

void line(int m, int y, int row, int type, char b[20]) {
    for (int i = 0; i < 20; i++) b[i] = ' ';

    if (type == 0) {
        for (int i = 0; names[m - 1][i]; i++)
            b[i] = names[m - 1][i];
    }
    else if (type == 1) {
        const char* week = "Su Mo Tu We Th Fr Sa";
        for (int i = 0; i < 20; i++) b[i] = week[i];
    }
    else {
        for (int d = 1; d <= days(m, y); d++) {
            int p = start(m, y) + d - 1;

            if (p / 7 == row) {
                int k = (p % 7) * 3;
                if (d >= 10) b[k] = '0' + d / 10;
                b[k + 1] = '0' + d % 10;
            }
        }
    }
}

void output(int m, int y, int count) {
    int quarters = count == 1 ? 1 : 4;

    for (int q = 0; q < quarters; q++) {
        int first = count == 1 ? m : q * 3 + 1;
        int n = count == 1 ? 1 : 3;
        int weeks = 0;

        for (int i = 0; i < n; i++) {
            int w = (start(first + i, y) + days(first + i, y) + 6) / 7;
            if (w > weeks) weeks = w;
        }

        for (int t = 0; t < 2; t++) {
            for (int i = 0; i < n; i++) {
                char b[20];
                line(first + i, y, 0, t, b);

                for (int j = 0; j < 20; j++) cout << b[j];
                if (i < n - 1) cout << "  ";
            }
            cout << '\n';
        }

        for (int r = 0; r < weeks; r++) {
            for (int i = 0; i < n; i++) {
                char b[20];
                line(first + i, y, r, 2, b);

                for (int j = 0; j < 20; j++) cout << b[j];
                if (i < n - 1) cout << "  ";
            }
            cout << '\n';
        }

        if (q < quarters - 1) cout << '\n';
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2 && argc != 3) {
        cout << "Unknown\n";
        return 0;
    }

    char* end;
    long long a = strtoll(argv[1], &end, 10);

    if (*argv[1] == '\0' || *end != '\0') {
        cout << "Unknown\n";
        return 0;
    }

    long long y = a;
    int m = 1;
    int count = 3;

    if (argc == 3) {
        m = (int)a;
        y = strtoll(argv[2], &end, 10);

        if (*argv[2] == '\0' || *end != '\0' || m < 1 || m > 12) {
            cout << "Unknown\n";
            return 0;
        }

        count = 1;
    }

    if (y < 1) {
        cout << "Unknown\n";
        return 0;
    }

    cout << y << '\n';
    output(m, y, count);

    return 0;
}