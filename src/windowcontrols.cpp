#include "windowcontrols.h"
#include <QDebug>

WindowControls::WindowControls(QWidget *parent)
    : QWidget(parent)
{
    createButtons();
    setupButtonStyles();
    connectSignals();
}

void WindowControls::createButtons()
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);

    m_minBtn = new QPushButton(this);
    m_maxBtn = new QPushButton(this);
    m_closeBtn = new QPushButton(this);

    m_minBtn->setObjectName("minimizeButton");
    m_maxBtn->setObjectName("maximizeButton");
    m_closeBtn->setObjectName("closeButton");

    m_layout->addWidget(m_minBtn);
    m_layout->addWidget(m_maxBtn);
    m_layout->addWidget(m_closeBtn);
}

void WindowControls::setupButtonStyles()
{
    QString styleSheet = R"(
        QPushButton {
            width: 46px;
            height: 32px;
            border: none;
            background: transparent;
            color: white;
            font-family: "Segoe UI", sans-serif;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton:hover#minimizeButton,
        QPushButton:hover#maximizeButton {
            background: rgba(255, 255, 255, 0.1);
        }
        QPushButton:hover#closeButton {
            background: #E81123;
        }
        QPushButton:pressed {
            background: rgba(255, 255, 255, 0.2);
        }
        QPushButton:pressed#closeButton {
            background: #F1707A;
        }
    )";

    setStyleSheet(styleSheet);

    m_minBtn->setText("—");
    m_maxBtn->setText("□");
    m_closeBtn->setText("×");
}

void WindowControls::connectSignals()
{
    connect(m_minBtn, &QPushButton::clicked, this, [this]() {
        QWidget *parentWindow = window();
        if (parentWindow) {
            parentWindow->showMinimized();
        }
    });

    connect(m_maxBtn, &QPushButton::clicked, this, [this]() {
        QWidget *parentWindow = window();
        if (parentWindow) {
            if (parentWindow->isMaximized()) {
                parentWindow->showNormal();
            } else {
                parentWindow->showMaximized();
            }
        }
    });

    connect(m_closeBtn, &QPushButton::clicked, this, [this]() {
        QWidget *parentWindow = window();
        if (parentWindow) {
            parentWindow->close();
        }
    });
}

void WindowControls::updateMaximizeButton(bool isMaximized)
{
    m_maxBtn->setText(isMaximized ? "❐" : "□");
}

void WindowControls::setButtonSize(int size)
{
    QString styleSheet = QString(R"(
        QPushButton {
            width: %1px;
            height: %2px;
            border: none;
            background: transparent;
            color: white;
            font-family: "Segoe UI", sans-serif;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton:hover#minimizeButton,
        QPushButton:hover#maximizeButton {
            background: rgba(255, 255, 255, 0.1);
        }
        QPushButton:hover#closeButton {
            background: #E81123;
        }
        QPushButton:pressed {
            background: rgba(255, 255, 255, 0.2);
        }
        QPushButton:pressed#closeButton {
            background: #F1707A;
        }
    )").arg(size).arg(size);

    setStyleSheet(styleSheet);
}
