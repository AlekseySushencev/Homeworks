#include <iostream>
#include <fstream>

using namespace std;

void encode(const char* inputName, const char* outputName)
{
    ifstream in(inputName, ios::binary);
    ofstream out(outputName, ios::binary);

    if (!in || !out)
    {
        cout << "Error opening file";
        return;
    }

    in.seekg(0, ios::end);
    int size = in.tellg();
    in.seekg(0, ios::beg);

    char* data = new char[size];
    in.read(data, size);

    int i = 0;

    while (i < size)
    {
        int count = 1;

        while (i + count < size && data[i] == data[i + count])
        {
            count++;
        }

        // Повторяющиеся символы
        if (count >= 2)
        {
            while (count >= 2)
            {
                int len = count;

                if (len > 129)
                    len = 129;

                signed char code = len - 2;

                out.put(code);
                out.put(data[i]);

                i += len;
                count -= len;
            }

            // Если остался один символ
            if (count == 1)
            {
                int start = i;
                int len = 1;

                while (start + len < size && len < 128)
                {
                    int next = 1;

                    while (start + len + next < size &&
                           data[start + len] == data[start + len + next])
                    {
                        next++;
                    }

                    if (next >= 2)
                        break;

                    len++;
                }

                signed char code = -len;

                out.put(code);

                for (int j = 0; j < len; j++)
                    out.put(data[start + j]);

                i += len;
            }
        }
        else
        {
            // Неповторяющиеся символы
            int len = 1;

            while (i + len < size && len < 128)
            {
                int next = 1;

                while (i + len + next < size &&
                       data[i + len] == data[i + len + next])
                {
                    next++;
                }

                if (next >= 2)
                    break;

                len++;
            }

            signed char code = -len;

            out.put(code);

            for (int j = 0; j < len; j++)
                out.put(data[i + j]);

            i += len;
        }
    }

    delete[] data;
}

void decode(const char* inputName, const char* outputName)
{
    ifstream in(inputName, ios::binary);
    ofstream out(outputName, ios::binary);

    if (!in || !out)
    {
        cout << "Error opening file";
        return;
    }

    while (true)
    {
        unsigned char byte;

        if (!in.read((char*)&byte, 1))
            break;

        signed char code = (signed char)byte;

        if (code < 0)
        {
            int count = -code;

            for (int i = 0; i < count; i++)
            {
                char c;
                if (!in.get(c))
                    break;

                out.put(c);
            }
        }
        else
        {
            int count = code + 2;

            char c;

            if (!in.get(c))
                break;

            for (int i = 0; i < count; i++)
                out.put(c);
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        cout << "Usage: rle -e input output\n";
        cout << "   or: rle -d input output\n";
        return 1;
    }

    if (argv[1][0] == '-' && argv[1][1] == 'e')
    {
        encode(argv[2], argv[3]);
    }
    else if (argv[1][0] == '-' && argv[1][1] == 'd')
    {
        decode(argv[2], argv[3]);
    }
    else
    {
        cout << "Unknown mode";
        return 1;
    }

    return 0;
}