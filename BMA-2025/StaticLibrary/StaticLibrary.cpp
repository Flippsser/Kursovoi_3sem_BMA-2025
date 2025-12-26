#include <iostream>
#include <time.h>
#include <cstring>

extern "C" {
    unsigned int __stdcall stringlen(char* buffer, char* str)
    {
        if (str == nullptr)
            return 0;
        unsigned int len = 0;
        for (int i = 0; i < 256; i++)
            if (str[i] == '\0')
            {
                len = i; break;
            }
        return len;
    }

    int __stdcall outrad(char* ptr)
    {
        if (ptr == nullptr)
        {
            std::cout << std::endl;
        }
        else 
        {
            for (int i = 0; ptr[i] != '\0'; i++)
                std::cout << ptr[i];
        }
        return 0;
    }

    char* __stdcall stringcpy(char* buffer, char* str)
    {
        int i = 0;
        for (int j = 0; str[j] != '\0'; j++)
        {
            if (i == 255)
                break;
            buffer[i++] = str[j];
        }
        buffer[i] = '\0';
        return buffer;
    }

    void _pause()
    {
        system("pause");
    }

    int __stdcall outlich(unsigned int value)
    {
        std::cout << value;
        return 0;
    }
}