#ifndef FRAMELESSWINDOWCOMMON_H
#define FRAMELESSWINDOWCOMMON_H

#include <QtGlobal>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
using NativeEventResult = qintptr;
#else
using NativeEventResult = long;
#endif

#endif // FRAMELESSWINDOWCOMMON_H
