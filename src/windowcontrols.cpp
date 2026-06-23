#include "windowcontrols.h"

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
            icon-size: 10px;
        }
        QPushButton:hover#minimizeButton,
        QPushButton:hover#maximizeButton {
            background: rgba(0, 0, 0, 0.1);
        }
        QPushButton:hover#closeButton {
            background: #E81123;
        }
        QPushButton:pressed {
            background: rgba(0, 0, 0, 0.2);
        }
        QPushButton:pressed#closeButton {
            background: #F1707A;
        }
    )";

    setStyleSheet(styleSheet);

    QIcon minIcon = QIcon::fromTheme("window-minimize", QIcon(":/icons/minimize.png"));
    QIcon maxIcon = QIcon::fromTheme("window-maximize", QIcon(":/icons/maximize.png"));
    QIcon closeIcon = QIcon::fromTheme("window-close", QIcon(":/icons/close.png"));

    m_minBtn->setIcon(minIcon);
    m_maxBtn->setIcon(maxIcon);
    m_closeBtn->setIcon(closeIcon);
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
    QIcon icon = isMaximized
        ? QIcon::fromTheme("window-restore", QIcon(":/icons/restore.png"))
        : QIcon::fromTheme("window-maximize", QIcon(":/icons/maximize.png"));
    m_maxBtn->setIcon(icon);
}

void WindowControls::setButtonSize(int size)
{
    QString styleSheet = QString(R"(
        QPushButton {
            width: %1px;
            height: %2px;
            border: none;
            background: transparent;
            icon-size: 10px;
        }
        QPushButton:hover#minimizeButton,
        QPushButton:hover#maximizeButton {
            background: rgba(0, 0, 0, 0.1);
        }
        QPushButton:hover#closeButton {
            background: #E81123;
        }
        QPushButton:pressed {
            background: rgba(0, 0, 0, 0.2);
        }
        QPushButton:pressed#closeButton {
            background: #F1707A;
        }
    )").arg(size).arg(size);

    setStyleSheet(styleSheet);
}