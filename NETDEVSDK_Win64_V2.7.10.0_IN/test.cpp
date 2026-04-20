#include <iostream>
#include <cstring>
#include <Windows.h>
#include <time.h>
#include "NetDEVSDK.h"

// 🎥 Playback function
void playBack(LPVOID lpUserID, INT32 dwChannelID, NETDEV_FINDDATA_S stVodFile)
{
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = DefWindowProcA;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "MyVideoWindow";

    // Register only once
    if (!GetClassInfoA(wc.hInstance, "MyVideoWindow", &wc))
    {
        RegisterClassA(&wc);
    }

    HWND hWnd = CreateWindowA(
        "MyVideoWindow",
        "Playback Window",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        200, 200, 800, 600,
        NULL, NULL, wc.hInstance, NULL
    );

    if (!hWnd)
    {
        std::cout << "❌ Window creation failed\n";
        return;
    }

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    NETDEV_PLAYBACKCOND_S stPlayBackInfo = {0};

    stPlayBackInfo.dwChannelID = dwChannelID;
    stPlayBackInfo.tBeginTime = stVodFile.tBeginTime;
    stPlayBackInfo.tEndTime = stVodFile.tEndTime;
    stPlayBackInfo.hPlayWnd = hWnd;
    stPlayBackInfo.dwLinkMode = 1;

    LPVOID lpPlayHandle = NETDEV_PlayBackByTime(lpUserID, &stPlayBackInfo);

    if (lpPlayHandle == NULL)
    {
        std::cout << "❌ Playback failed: " << NETDEV_GetLastError() << std::endl;
        return;
    }

    std::cout << "▶ Playing recording..." << std::endl;

    MSG msg;
    DWORD start = GetTickCount();

    while (GetTickCount() - start < 20000) // 20 sec
    {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        Sleep(10);
    }

    NETDEV_StopPlayBack(lpPlayHandle);
    DestroyWindow(hWnd);
}

// 🚀 MAIN
int main()
{
    std::cout << "=== Program Started ===" << std::endl;

    NETDEV_Init();

    // 🔐 Login
    NETDEV_DEVICE_LOGIN_INFO_S stDevLoginInfo = {0};

    strcpy(stDevLoginInfo.szIPAddr, "192.168.1.3");
    strcpy(stDevLoginInfo.szUserName, "admin");
    strcpy(stDevLoginInfo.szPassword, "Cctv@9090");

    stDevLoginInfo.dwPort = 80;
    stDevLoginInfo.dwLoginProto = NETDEV_LOGIN_PROTO_PRIVATE;

    NETDEV_SELOG_INFO_S stSELogInfo = {0};

    LPVOID lUserID = NETDEV_Login_V30(&stDevLoginInfo, &stSELogInfo);

    if (lUserID == NULL)
    {
        std::cout << "❌ Login failed: " << NETDEV_GetLastError() << std::endl;
        system("pause");
        return -1;
    }

    std::cout << "✅ Login SUCCESS" << std::endl;

    // 📂 Search recordings
    NETDEV_FILECOND_S stFileCond = {0};
    stFileCond.dwChannelID = 0; // try 0 or 1

    time_t now = time(NULL);

    // local time
    struct tm localTime;
    localtime_s(&localTime, &now);

    // set today 3 PM
    localTime.tm_hour = 15;
    localTime.tm_min = 0;
    localTime.tm_sec = 0;

    time_t localStart = mktime(&localTime);

    // 🔥 correct timezone offset (Windows)
    int offset = -(int)_timezone;

    // convert to UTC (SDK expects UTC)
    time_t startTime = localStart - offset;
    time_t endTime = now - offset;

    // handle before 3 PM
    if (now < localStart)
    {
        std::cout << "⚠️ Before 3 PM, using yesterday 3 PM" << std::endl;
        startTime -= 24 * 3600;
    }

    stFileCond.tBeginTime = startTime;
    stFileCond.tEndTime = endTime;

    // debug
    std::cout << "StartTime (local): " << ctime(&localStart);
    std::cout << "EndTime (local): " << ctime(&now);

    std::cout << "🔍 Searching recordings..." << std::endl;

    LPVOID dwFileHandle = NETDEV_FindFile(lUserID, &stFileCond);

    if (dwFileHandle == NULL)
    {
        std::cout << "❌ FindFile failed: " << NETDEV_GetLastError() << std::endl;
    }
    else
    {
        NETDEV_FINDDATA_S stVodFile = {0};

        while (NETDEV_FindNextFile(dwFileHandle, &stVodFile))
        {
            std::cout << "📁 Found: "
                      << stVodFile.tBeginTime
                      << " - " << stVodFile.tEndTime << std::endl;

            playBack(lUserID, stFileCond.dwChannelID, stVodFile);

            break; // remove to play all recordings
        }

        NETDEV_FindClose(dwFileHandle);
    }

    NETDEV_Logout(lUserID);
    NETDEV_Cleanup();

    std::cout << "=== Finished ===" << std::endl;
    system("pause");

    return 0;
}