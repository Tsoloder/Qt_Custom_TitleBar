QT += core gui widgets svg

CONFIG += c++17
TEMPLATE = app
TARGET = Qt_Custom_TitleBar

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    TitleBar.cpp \
    FramelessWidget.cpp \
    FramelessDialog.cpp \
    WindowsWindowEffects.cpp

HEADERS += \
    MainWindow.h \
    TitleBar.h \
    FramelessWindowCommon.h \
    FramelessWidget.h \
    FramelessDialog.h \
    WindowsWindowEffects.h

RESOURCES += \
    resources.qrc

win32:LIBS += -ldwmapi -luser32
