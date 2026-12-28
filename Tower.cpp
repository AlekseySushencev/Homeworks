#include <iostream>

int main() {
    int num;
    std::cin >> num;
    int sum_r = 0;
    int sum_f = 0;
    int n = 0;

    for(int i = num; i > 0; i -= n * n) {
        sum_f += n;
        sum_r += n * n;
        n += 1;
        std::cout << sum_f << " " << sum_r << " " << n << '\n';
    }
    
    std::cout << sum_f << " " << sum_r << " " << n << " " << num << '\n';
    
    int a = 0;
    int floor = 1;
    int j = sum_r;

    while (j != num) {
        j += 1;
        a += 1;
        if (a > n) {
            a = 1;
            floor += 1;
        } 
    }

    std::cout << sum_f + floor << " " << a << '\n';
}