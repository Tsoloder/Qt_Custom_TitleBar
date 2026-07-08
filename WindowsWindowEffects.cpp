#include "WindowsWindowEffects.h"

#include <QWidget>

#ifdef Q_OS_WIN
#  include <dwmapi.h>
#  include <QLibrary>

#  ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#    define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#  endif

#  ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#    define DWMWA_WINDOW_CORNER_PREFERENCE 33
#  endif

#  ifndef DWMWCP_DEFAULT
#    define DWMWCP_DEFAULT 0
#  endif

#  ifndef DWMWCP_DONOTROUND
#    define DWMWCP_DONOTROUND 1
#  endif

#  ifndef DWMWCP_ROUND
#    define DWMWCP_ROUND 2
#  endif

#  ifndef DWMWCP_ROUNDSMALL
#    define DWMWCP_ROUNDSMALL 3
#  endif

namespace
{
using RtlGetVersionPtr = LONG (WINAPI *)(PRTL_OSVERSIONINFOW);

bool queryWindowsVersion(DWORD &major, DWORD &minor, DWORD &build)
{
    major = 0;
    minor = 0;
    build = 0;

    QLibrary ntdll(QStringLiteral("ntdll.dll"));
    if (!ntdll.load()) {
        return false;
    }

    RtlGetVersionPtr rtlGetVersion = reinterpret_cast<RtlGetVersionPtr>(ntdll.resolve("RtlGetVersion"));
    if (!rtlGetVersion) {
        return false;
    }

    RTL_OSVERSIONINFOW versionInfo;
    ZeroMemory(&versionInfo, sizeof(versionInfo));
    versionInfo.dwOSVersionInfoSize = sizeof(versionInfo);

    if (rtlGetVersion(&versionInfo) != 0) {
        return false;
    }

    major = versionInfo.dwMajorVersion;
    minor = versionInfo.dwMinorVersion;
    build = versionInfo.dwBuildNumber;
    return true;
}

bool isWindowsVersionAtLeast(DWORD targetMajor, DWORD targetMinor, DWORD targetBuild)
{
    DWORD major = 0;
    DWORD minor = 0;
    DWORD build = 0;
    if (!queryWindowsVersion(major, minor, build)) {
        return false;
    }

    if (major != targetMajor) {
        return major > targetMajor;
    }
    if (minor != targetMinor) {
        return minor > targetMinor;
    }
    return build >= targetBuild;
}
}
#endif

bool WindowsWindowEffects::isWindows10OrGreater()
{
#ifdef Q_OS_WIN
    return isWindowsVersionAtLeast(10, 0, 10240);
#else
    return false;
#endif
}

bool WindowsWindowEffects::isWindows11OrGreater()
{
#ifdef Q_OS_WIN
    return isWindowsVersionAtLeast(10, 0, 22000);
#else
    return false;
#endif
}

void WindowsWindowEffects::applyForWidget(QWidget *widget, bool darkTheme)
{
#ifdef Q_OS_WIN
    if (!widget) {
        return;
    }

    HWND hwnd = reinterpret_cast<HWND>(widget->winId());
    applyForHwnd(hwnd, darkTheme);
#else
    Q_UNUSED(widget)
    Q_UNUSED(darkTheme)
#endif
}

#ifdef Q_OS_WIN
void WindowsWindowEffects::applyForHwnd(HWND hwnd, bool darkTheme)
{
    if (!hwnd) {
        return;
    }

    applyDarkMode(hwnd, darkTheme);
    // Qt already draws the rounded translucent shell. Applying Win11 DWM
    // rounded corners on top of WA_TranslucentBackground may cause visual
    // artifacts or duplicated frame shadows on some Qt/driver combinations.
    // Keep this disabled by default; enable it only if you remove Qt-side
    // translucent rounded painting.
    // applyRoundedCorners(hwnd);
}

bool WindowsWindowEffects::applyDarkMode(HWND hwnd, bool enabled)
{
    if (!hwnd || !isWindows10OrGreater()) {
        return false;
    }

    const BOOL useDarkMode = enabled ? TRUE : FALSE;

    HRESULT hr = DwmSetWindowAttribute(
        hwnd,
        DWMWA_USE_IMMERSIVE_DARK_MODE,
        &useDarkMode,
        sizeof(useDarkMode));

    if (SUCCEEDED(hr)) {
        return true;
    }

    // Windows 10 early builds used attribute id 19 for immersive dark mode.
    const DWORD legacyDarkModeAttribute = 19;
    hr = DwmSetWindowAttribute(
        hwnd,
        legacyDarkModeAttribute,
        &useDarkMode,
        sizeof(useDarkMode));

    return SUCCEEDED(hr);
}

bool WindowsWindowEffects::applyRoundedCorners(HWND hwnd)
{
    if (!hwnd || !isWindows11OrGreater()) {
        return false;
    }

    const DWORD preference = DWMWCP_ROUND;
    const HRESULT hr = DwmSetWindowAttribute(
        hwnd,
        DWMWA_WINDOW_CORNER_PREFERENCE,
        &preference,
        sizeof(preference));

    return SUCCEEDED(hr);
}
#endif
