#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

// Перевод римского числа в обычное
int romanToInt(const char* s) {
    int values[] = {1, 5, 10, 50, 100, 500, 1000};
    char symbols[] = "IVXLCDM";
    int result = 0;

    for (int i = 0; s[i]; i++) {
        int a = 0, b = 0;

        for (int j = 0; j < 7; j++) {
            if (s[i] == symbols[j]) a = values[j];
            if (s[i + 1] == symbols[j]) b = values[j];
        }

        if (a < b) result -= a;
        else result += a;
    }

    return result;
}

// Перевод обычного числа в римское
void intToRoman(int n, char result[]) {
    const char* symbols[] = {
        "M", "CM", "D", "CD", "C", "XC",
        "L", "XL", "X", "IX", "V", "IV", "I"
    };

    int values[] = {
        1000, 900, 500, 400, 100, 90,
        50, 40, 10, 9, 5, 4, 1
    };

    result[0] = '\0';

    for (int i = 0; i < 13; i++) {
        while (n >= values[i]) {
            strcat(result, symbols[i]);
            n -= values[i];
        }
    }
}

// Вычисление выражения в обратной польской записи
bool calculate(char line[], long long& answer) {
    long long stack[101];
    int top = 0;

    char* token = strtok(line, " \t\r\n");

    while (token != NULL) {
        if (strlen(token) == 1 &&
            (token[0] == '+' || token[0] == '-' ||
             token[0] == '*' || token[0] == '/')) {

            if (top < 2) return false;

            long long b = stack[--top];
            long long a = stack[--top];

            switch (token[0]) {
                case '+': stack[top++] = a + b; break;
                case '-': stack[top++] = a - b; break;
                case '*': stack[top++] = a * b; break;
                case '/':
                    if (b == 0) return false;
                    stack[top++] = a / b;
                    break;
            }
        }
        else {
            if (top >= 100) return false;
            stack[top++] = romanToInt(token);
        }

        token = strtok(NULL, " \t\r\n");
    }

    if (top != 1) return false;

    answer = stack[0];
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 3) return 1;

    FILE* input = fopen(argv[1], "r");
    FILE* output = fopen(argv[2], "w");

    if (input == NULL || output == NULL) {
        if (input != NULL) fclose(input);
        if (output != NULL) fclose(output);
        return 1;
    }

    char line[4096];

    while (fgets(line, sizeof(line), input)) {
        char original[4096];
        strcpy(original, line);

        original[strcspn(original, "\r\n")] = '\0';

        long long answer;
        bool valid = calculate(line, answer);

        fprintf(output, "%s = ", original);

        if (!valid || answer < 1 || answer > 3999) {
            fprintf(output, "ERR\n");
        }
        else {
            char roman[32];
            intToRoman((int)answer, roman);
            fprintf(output, "%s\n", roman);
        }
    }

    fclose(input);
    fclose(output);

    return 0;
}