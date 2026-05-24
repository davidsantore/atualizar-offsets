#include <iostream>
#include <thread>
#include <fstream>
#include <Windows.h>

#include <Gui/Overlay/Overlay.hpp>
#include <Includes/Includes.hpp>
#include <Core/SDK/Memory.hpp>
#include <Includes/Utils.hpp>
#include <Core/SDK/SDK.hpp>
#include <Core/Core.hpp>
#include <Gui/gui.hpp>

#include <Security/AntiCrack.hpp>
#include <Includes/CustomWidgets/Custom.hpp>

#include "Auth/auth.hpp"
#include "Auth/json.hpp"
#include "Auth/utils.hpp"
#include "Auth/skStr.h"

using namespace Core;
using namespace KeyAuth;

std::string name = "teste";
std::string ownerid = "dQCO2xq55a";
std::string version = "1.0";
std::string url = "https://keyauth.win/api/1.3/";
std::string path = "";

api KeyAuthApp(name, ownerid, version, url, path);

void SetColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void Banner()
{
    system("cls");

    SetColor(11);

    std::cout << R"(

██    ██ ██ ███████ ██  ██████  ███    ██  █████  ██████  ██  ██████
██    ██ ██ ██      ██ ██    ██ ████   ██ ██   ██ ██   ██ ██ ██    ██
██    ██ ██ ███████ ██ ██    ██ ██ ██  ██ ███████ ██████  ██ ██    ██
 ██  ██  ██      ██ ██ ██    ██ ██  ██ ██ ██   ██ ██   ██ ██ ██    ██
  ████   ██ ███████ ██  ██████  ██   ████ ██   ██ ██   ██ ██  ██████

)";

    SetColor(7);

    std::cout << R"(

========================================================
                 Visionario Private Loader
========================================================

    [1] Login
    [2] Register
    [3] Exit

========================================================

Select Option: )";
}

void SaveLogin(std::string user, std::string pass)
{
    std::ofstream file("login.txt");

    file << user << std::endl;
    file << pass << std::endl;

    file.close();
}

bool AutoLogin()
{
    std::ifstream file("login.txt");

    if (!file.good())
        return false;

    std::string username;
    std::string password;

    std::getline(file, username);
    std::getline(file, password);

    file.close();

    KeyAuthApp.login(username, password);

    if (KeyAuthApp.response.success)
    {
        return true;
    }

    return false;
}

void UserPanel()
{
    system("cls");

    SetColor(10);

    std::cout << R"(

========================================================
                    USER INFORMATION
========================================================

)";

    SetColor(7);

    std::cout << "User     : " << KeyAuthApp.user_data.username << std::endl;
    std::cout << "HWID     : " << KeyAuthApp.user_data.hwid << std::endl;

    if (!KeyAuthApp.user_data.subscriptions.empty())
    {
        auto sub = KeyAuthApp.user_data.subscriptions[0];

        std::cout << "Plan     : "
            << KeyAuthApp.user_data.subscriptions[0].name
            << std::endl;

        std::cout << "Expires  : "
            << KeyAuthApp.user_data.subscriptions[0].expiry
            << std::endl;
    }

    std::cout << R"(

========================================================

Loading cheat...
)";

    Sleep(3500);
}

bool Login()
{
    KeyAuthApp.init();

    if (!KeyAuthApp.response.success)
    {
        MessageBoxA(
            NULL,
            KeyAuthApp.response.message.c_str(),
            "Visionario",
            MB_ICONERROR
        );

        return false;
    }

    if (AutoLogin())
    {
        UserPanel();
        return true;
    }

    int option;

    Banner();

    std::cin >> option;
    std::cin.ignore();

    if (option == 3)
        return false;

    std::string username;
    std::string password;
    std::string license;

    system("cls");

    if (option == 1)
    {
        SetColor(11);

        std::cout << R"(

==================== LOGIN ====================

)";

        SetColor(7);

        std::cout << "Username : ";
        std::getline(std::cin, username);

        std::cout << "Password : ";
        std::getline(std::cin, password);

        KeyAuthApp.login(username, password);

        if (!KeyAuthApp.response.success)
        {
            MessageBoxA(
                NULL,
                KeyAuthApp.response.message.c_str(),
                "Login Failed",
                MB_ICONERROR
            );

            Sleep(2500);
            return false;
        }

        SaveLogin(username, password);
    }
    else if (option == 2)
    {
        SetColor(10);

        std::cout << R"(

=================== REGISTER ===================

)";

        SetColor(7);

        std::cout << "Username    : ";
        std::getline(std::cin, username);

        std::cout << "Password    : ";
        std::getline(std::cin, password);

        std::cout << "License Key : ";
        std::getline(std::cin, license);

        KeyAuthApp.regstr(username, password, license);

        if (!KeyAuthApp.response.success)
        {
            MessageBoxA(
                NULL,
                KeyAuthApp.response.message.c_str(),
                "Register Failed",
                MB_ICONERROR
            );

            Sleep(2500);
            return false;
        }

        SaveLogin(username, password);
    }
    else
    {
        return false;
    }

    UserPanel();

    return true;
}

int main()
{
    SetConsoleTitleA("Visionario Loader");

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    if (!Login())
        return 0;

    // Protection
    std::thread(&AntiCrack::DoProtect).detach();

    // Privileges
    if (!Mem.GetMaxPrivileges(GetCurrentProcess()))
    {
        MessageBoxA(
            NULL,
            "Failed to get privileges.",
            "Visionario",
            MB_ICONERROR
        );

        return 0;
    }

    system("cls");

    SetColor(14);

    std::cout << R"(

========================================================
                Waiting FiveM Process...
========================================================

)";

    while (!g_Variables.g_hGameWindow)
    {
        g_Variables.g_hGameWindow =
            FindWindowA(xorstr("grcWindow"), nullptr);

        if (g_Variables.g_hGameWindow)
        {
            auto WindowInfo =
                Utils::GetWindowPosAndSize(
                    g_Variables.g_hGameWindow
                );

            g_Variables.g_vGameWindowSize =
                WindowInfo.second;

            g_Variables.g_vGameWindowPos =
                WindowInfo.first;

            g_Variables.g_vGameWindowCenter =
            {
                g_Variables.g_vGameWindowSize.x / 2,
                g_Variables.g_vGameWindowSize.y / 2
            };

            break;
        }

        Sleep(1000);
    }

    system("cls");

    SetColor(10);

    std::cout << R"(

========================================================
                    FiveM Detected
========================================================

Injecting...
)";

    Sleep(2000);

    GetWindowThreadProcessId(
        g_Variables.g_hGameWindow,
        &g_Variables.ProcIdFiveM
    );

    Core::SetupOffsets();

    Gui::cOverlay.Render();

    return 0;
}