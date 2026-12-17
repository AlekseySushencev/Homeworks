#include <iostream>
#include <fstream>
#include <cstdint>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        return 1;
    }

    ifstream image(argv[1], ios::binary);

    if (!image) {
        return 1;
    }

    uint16_t width, height;

    image.read(reinterpret_cast<char*>(&width), 2);
    image.read(reinterpret_cast<char*>(&height), 2);

    if (!image || width == 0 || height == 0) {
        return 1;
    }

    uint64_t** prefix = new uint64_t*[height + 1];

    for (int i = 0; i <= height; i++) {
        prefix[i] = new uint64_t[width + 1]();
    }

    for (int y = 1; y <= height; y++) {
        for (int x = 1; x <= width; x++) {
            uint8_t pixel;

            image.read(reinterpret_cast<char*>(&pixel), 1);

            if (!image) {
                for (int i = 0; i <= height; i++) {
                    delete[] prefix[i];
                }
                delete[] prefix;
                return 1;
            }

            prefix[y][x] = pixel
                         + prefix[y - 1][x]
                         + prefix[y][x - 1]
                         - prefix[y - 1][x - 1];
        }
    }

    image.close();

    ifstream boxes(argv[2]);

    if (!boxes) {
        for (int i = 0; i <= height; i++) {
            delete[] prefix[i];
        }
        delete[] prefix;
        return 1;
    }

    int n;
    boxes >> n;

    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;

        boxes >> x1 >> y1 >> x2 >> y2;

        if (x1 < 1 || y1 < 1 ||
            x2 > width || y2 > height ||
            x1 > x2 || y1 > y2) {

            cout << "wrong box" << endl;
        }
        else {
            uint64_t sum =
                prefix[y2][x2]
                - prefix[y1 - 1][x2]
                - prefix[y2][x1 - 1]
                + prefix[y1 - 1][x1 - 1];

            cout << sum << endl;
        }
    }

    for (int i = 0; i <= height; i++) {
        delete[] prefix[i];
    }

    delete[] prefix;

    boxes.close();

    return 0;
}