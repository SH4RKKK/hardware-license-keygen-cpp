#pragma warning(disable:4996) // disable microsoft rubbish (::fopen may be unsafe etc.)
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <array>
#include <memory>
#include <stdexcept>
#include <fstream>
#include <cstdio>
#include <Windows.h>

std::string exec(const char* cmd) {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(cmd, "r"), _pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }

    result.erase(result.begin(), result.begin() + 39);
    result.erase(result.end() - 6, result.end());
    result.erase(std::remove(result.begin(), result.end(), '\n'), result.cend());
    return result;
}

std::vector<char> LicenseKeyGen(std::vector<char> processed_UUID)
{
    char KeyResult[16] = { 0 }; // 16-byte target signature here

    std::vector<char> LicensenKey;
    int j = 0;
    char ch = 0;
    srand(time(NULL));
    if (sizeof(KeyResult) == processed_UUID.size())
    {
        for (int i = 0; i < sizeof(KeyResult); i++)
        {
            while (true)
            {
                ch = processed_UUID[i] + j;
                if(ch == KeyResult[i])
                {
                    break;
                }
                else
                {
                    j++;
                }
            }

            LicensenKey.push_back(j);

            if (i % 3 == 0)
            {
                LicensenKey.push_back((uint8_t)rand());
            }

            j = 0;
        }
    }
    else
    {
        LicensenKey.clear();
        return LicensenKey;
    }

    return LicensenKey;
}

bool KeyValidation(std::vector<char>LicensenKey, std::vector<char>processed_UUID)
{
    char KeyResult[16] = { 0 }; // 16-byte target signature here
    char ch = 0;
    int j = 0;

    for (int i = 0; i < sizeof(KeyResult); i++)
    {
        if (i + j == (4 * j + 1))
        {
            j++;
            ch = processed_UUID[i] + LicensenKey[i + j];
            if (ch != KeyResult[i])
            {
                LicensenKey.clear();
                processed_UUID.clear();
                std::cout << "Validation failed" << std::endl;
                return false;
            }
        }
        else
        {
            ch = processed_UUID[i] + LicensenKey[i + j];
            if (ch != KeyResult[i])
            {
                LicensenKey.clear();
                processed_UUID.clear();
                std::cout << "Validation failed" << std::endl;
                return false;
            }
        }
    }

    LicensenKey.clear();
    processed_UUID.clear();
    std::cout << "License valid" << std::endl;
    return true;
}

int main()
{
    std::string uuidtest = exec("wmic csproduct get uuid");
    std::cout << uuidtest << std::endl;
    //std::cout << exec("wmic csproduct get uuid") << std::endl;

    std::cin >> uuidtest; //To put in other UUIDs to generate license for
    std::vector<char> UUID(uuidtest.begin(), uuidtest.end());
    uuidtest.clear();

    for (int i = 0; i < UUID.size(); i++)
    {
        std::cout << UUID[i] << std::endl;
    }

    int i = 0;
    int ch = NULL;
    std::string s;
    std::vector<char> UUID_char;

    while (i < UUID.size())
    {
        if (i == 8 || i == 13 || i == 18 || i == 23)
        {
            i++;
        }
        else
        {
            s.push_back(UUID[i]);
            s.push_back(UUID[i + 1]);
            std::istringstream sstream(s);
            sstream >> std::hex >> ch;
            UUID_char.push_back(ch);
            s.clear();
            sstream.clear();
            i += 2;
        }
    }
    UUID.clear();

    for (int i = 0; i < UUID_char.size(); i++)
    {
        std::cout << UUID_char[i] << std::endl;
    }

    std::vector<char>Key = LicenseKeyGen(UUID_char);
    std::vector<char>License;

    for (int i = 0; i < UUID_char.size(); i++)
    {
        License.push_back(UUID_char[i]);
        std::cout << License[i];
    }

    KeyValidation(Key, License);

    std::fstream filew("key.kanye", std::ios::out);
    for (int j = 0; j < Key.size(); j++)
    {
        filew << Key[j];
    }
    filew.close();

    return 0;
}
