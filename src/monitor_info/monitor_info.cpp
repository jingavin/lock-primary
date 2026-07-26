#include "monitor_info.h"

#include <windows.h>
#include <iostream>
using namespace std;

BOOL CALLBACK monitorCallback(
    HMONITOR monitor,
    HDC,
    LPRECT,
    LPARAM
) {
    MONITORINFOEX info{};
    info.cbSize = sizeof(info);

    if (!GetMonitorInfo(monitor, &info)) {
        cerr << "Could not get monitor information.\n";
        return TRUE;
    }

    int width = info.rcMonitor.right - info.rcMonitor.left;
    int height = info.rcMonitor.bottom - info.rcMonitor.top;

    bool isPrimary =
        (info.dwFlags & MONITORINFOF_PRIMARY) != 0;

    wcout << L"Monitor: " << info.szDevice << L'\n';
    wcout << L"Resolution: " << width << L" x " << height << L'\n';

    wcout << L"Primary: " << (isPrimary ? L"Yes" : L"No") << L"\n\n";

    return TRUE;
}

void displayMonitorInfo() {
    BOOL success = EnumDisplayMonitors(
        nullptr,
        nullptr,
        monitorCallback,
        0
    );

    if (!success) {
        std::cerr << "Failed to enumerate monitors.\n";
    }
}

bool lockCursorToPrimaryMonitor()
{
    POINT point{0, 0};

    HMONITOR primaryMonitor = MonitorFromPoint(
        point,
        MONITOR_DEFAULTTOPRIMARY
    );

    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);

    if (!GetMonitorInfo(primaryMonitor, &monitorInfo))
    {
        return false;
    }

    return ClipCursor(&monitorInfo.rcMonitor);
}

void unlockCursor()
{
    ClipCursor(nullptr);
}