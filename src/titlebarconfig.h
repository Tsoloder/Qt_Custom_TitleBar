#pragma once

#include <QObject>

class TitleBarConfig
{
public:
    static int baseHeight() { return m_baseHeight; }
    static void setBaseHeight(int height) { m_baseHeight = height; }

    static int minimumHeight() { return m_minHeight; }
    static int maximumHeight() { return m_maxHeight; }

private:
    TitleBarConfig() = delete;

    static int m_baseHeight;
    static const int m_minHeight;
    static const int m_maxHeight;
};

