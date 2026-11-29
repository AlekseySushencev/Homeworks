#include <iostream>
#include <cmath>
using namespace std;

int main() {
    long long R;
    cin >> R;

    long long r2 = R * R;
    unsigned long long count = 0;

    for (long long x = 0; x <= R; x++) {
        long long y = sqrtl(r2 - x * x);

        while ((y + 1) * (y + 1) <= r2 - x * x)
            y++;

        while (y * y > r2 - x * x)
            y--;

        if (x == 0)
            count += 2 * y + 1;
        else
            count += 2 * (2 * y + 1);
    }

    cout << count << endl;

    return 0;
}