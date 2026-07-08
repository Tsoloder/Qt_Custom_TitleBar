#ifndef WINDOWSWINDOWEFFECTS_H
#define WINDOWSWINDOWEFFECTS_H

#include <QtGlobal>

#ifdef Q_OS_WIN
#  include <windows.h>
#endif

class QWidget;

class WindowsWindowEffects
{
public:
    static bool isWindows10OrGreater();
    static bool isWindows11OrGreater();

    static void applyForWidget(QWidget *widget, bool darkTheme);

#ifdef Q_OS_WIN
    static void applyForHwnd(HWND hwnd, bool darkTheme);
    static bool applyDarkMode(HWND hwnd, bool enabled);
    static bool applyRoundedCorners(HWND hwnd);
#endif

private:
    WindowsWindowEffects() = delete;
};

#endif // WINDOWSWINDOWEFFECTS_H
