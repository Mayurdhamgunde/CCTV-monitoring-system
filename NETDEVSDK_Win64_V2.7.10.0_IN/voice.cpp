#include <iostream>
#include <Windows.h>

// Disable STDCALL mangling for 64-bit MinGW GCC compiler compatibility
#define STDCALL
#include "NetDEVSDK.h"
int main()
{
    NETDEV_Init();

    NETDEV_DEVICE_LOGIN_INFO_S login = {0};
    strcpy(login.szIPAddr, "192.168.1.3");
    strcpy(login.szUserName, "admin");
    strcpy(login.szPassword, "Cctv@9090");
    login.dwPort = 80;
    login.dwLoginProto = NETDEV_LOGIN_PROTO_PRIVATE;

    NETDEV_SELOG_INFO_S log = {0};

    LPVOID userID = NETDEV_Login_V30(&login, &log);

    if (!userID)
    {
        std::cout << "Login failed\n";
        return -1;
    }

    std::cout << "Login success\n";

    // 🎤 Start voice (SDK handles mic automatically)
    LPVOID voice = NETDEV_StartVoiceCom(userID, 0, NULL, NULL);

    if (!voice)
    {
        std::cout << "Voice start failed: " << NETDEV_GetLastError() << "\n";
        return -1;
    }

    std::cout << "🎤 Speak now (SDK handles mic)... (Press ENTER to stop transmitting)\n";

    std::cin.get();

    NETDEV_StopVoiceCom(voice);

    NETDEV_Logout(userID);
    NETDEV_Cleanup();

    return 0;
}