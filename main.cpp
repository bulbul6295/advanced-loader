#include "Shared/main/Main.h"
#include <iostream>
#include <string>
#include <Windows.h>

static bool Login()
{
    const std::string VALID_USER = "admin";
    const std::string VALID_PASS = "1234";

    std::string user, pass;

    std::cout << "Username: ";
    std::cin >> user;

    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hStdin, &mode);
    SetConsoleMode(hStdin, mode & ~ENABLE_ECHO_INPUT);

    std::cout << "Password: ";
    std::cin >> pass;

    SetConsoleMode(hStdin, mode);
    std::cout << std::endl;

    return (user == VALID_USER && pass == VALID_PASS);
}

int main()
{
    if (!Login())
    {
        std::cout << "gecersiz" << std::endl;
        Sleep(1500);
        return 1;
    }

    std::cout << "gecerli" << std::endl;
    return 0;
}
