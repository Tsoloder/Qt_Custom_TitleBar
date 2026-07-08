#include "FramelessDialog.h"
#include "TitleBar.h"
#include "WindowsWindowEffects.h"

#include <QEvent>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QStyle>
#include <QVBoxLayout>

#ifdef Q_OS_WIN
#  include <windows.h>
#  include <windowsx.h>
#endif

FramelessDialog::FramelessDialog(QWidget *parent)
    : QDialog(parent),
      m_shell(nullptr),
      m_shadowEffect(nullptr),
      m_titleBar(nullptr),
      m_contentWidget(nullptr),
      m_contentLayout(nullptr),
      m_resizeBorderWidth(7),
      m_darkTheme(true)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setMinimumSize(360, 220);

    setupFrame();
    refreshStyleSheet();
    updateMaximizedAppearance();
    WindowsWindowEffects::applyForWidget(this, m_darkTheme);
}

void FramelessDialog::setTitleText(const QString &text)
{
    m_titleBar->setWindowTitleText(text);
}

QVBoxLayout *FramelessDialog::contentLayout() const
{
    return m_contentLayout;
}

QWidget *FramelessDialog::contentWidget() const
{
    return m_contentWidget;
}

TitleBar *FramelessDialog::titleBar() const
{
    return m_titleBar;
}

void FramelessDialog::setContentMargins(int left, int top, int right, int bottom)
{
    if (m_contentLayout) {
        m_contentLayout->setContentsMargins(left, top, right, bottom);
    }
}

void FramelessDialog::setResizeBorderWidth(int width)
{
    m_resizeBorderWidth = qMax(0, width);
}

int FramelessDialog::resizeBorderWidth() const
{
    return m_resizeBorderWidth;
}

void FramelessDialog::setCustomStyleSheet(const QString &styleSheet)
{
    m_customStyleSheet = styleSheet;
    refreshStyleSheet();
}

QString FramelessDialog::customStyleSheet() const
{
    return m_customStyleSheet;
}

void FramelessDialog::setDarkTheme(bool enabled)
{
    if (m_darkTheme == enabled) {
        return;
    }

    m_darkTheme = enabled;
    refreshStyleSheet();
    WindowsWindowEffects::applyForWidget(this, m_darkTheme);
}

bool FramelessDialog::isDarkTheme() const
{
    return m_darkTheme;
}

void FramelessDialog::changeEvent(QEvent *event)
{
    QDialog::changeEvent(event);
    if (event->type() == QEvent::WindowStateChange) {
        updateMaximizedAppearance();
    }
}

void FramelessDialog::toggleMaximizeRestore()
{
    if (isMaximized()) {
        restoreFromMaximized();
        return;
    }

    m_normalGeometry = geometry();
    showMaximized();
}

void FramelessDialog::restoreFromMaximized()
{
    showNormal();
    if (m_normalGeometry.isValid()) {
        setGeometry(m_normalGeometry);
    }
    updateMaximizedAppearance();
}

void FramelessDialog::startSystemMove(const QPoint &globalPos, double xRatio)
{
#ifdef Q_OS_WIN
    if (isMaximized()) {
        showNormal();

        const QSize restoredSize = m_normalGeometry.isValid() ? m_normalGeometry.size() : size();
        const int restoredX = globalPos.x() - static_cast<int>(restoredSize.width() * xRatio);
        const int restoredY = globalPos.y() - 24;
        setGeometry(QRect(QPoint(restoredX, restoredY), restoredSize));
        updateMaximizedAppearance();
    }

    ReleaseCapture();
    SendMessage(reinterpret_cast<HWND>(winId()), WM_NCLBUTTONDOWN, HTCAPTION, 0);
#else
    Q_UNUSED(globalPos)
    Q_UNUSED(xRatio)
#endif
}

void FramelessDialog::updateMaximizedAppearance()
{
    const bool maximized = isMaximized();

    if (layout()) {
        const int margin = maximized ? 0 : 14;
        layout()->setContentsMargins(margin, margin, margin, margin);
    }

    // Stable mode: do not toggle WA_TranslucentBackground or graphics effects
    // during maximize transitions. Runtime changes here can crash Qt.

    if (m_shell) {
        m_shell->setProperty("maximized", maximized);
        m_shell->style()->unpolish(m_shell);
        m_shell->style()->polish(m_shell);
        m_shell->update();
    }

    if (m_titleBar) {
        m_titleBar->setProperty("maximized", maximized);
        m_titleBar->style()->unpolish(m_titleBar);
        m_titleBar->style()->polish(m_titleBar);
        m_titleBar->update();
    }

    if (m_contentWidget) {
        m_contentWidget->setProperty("maximized", maximized);
        m_contentWidget->style()->unpolish(m_contentWidget);
        m_contentWidget->style()->polish(m_contentWidget);
        m_contentWidget->update();
    }

    updateGeometry();
    update();
    repaint();
}

void FramelessDialog::recreateShadowEffect()
{
    // Stable mode: QGraphicsDropShadowEffect is intentionally disabled for
    // translucent frameless windows. On some Qt/driver combinations it can
    // leave artifacts or crash during maximize transitions.
}

void FramelessDialog::removeShadowEffect()
{
    // Stable mode: no runtime graphics-effect deletion.
}

void FramelessDialog::setupFrame()
{
    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(14, 14, 14, 14);
    rootLayout->setSpacing(0);

    m_shell = new QFrame(this);
    m_shell->setObjectName(QStringLiteral("DialogShell"));

    // Stable mode: external Qt shadow disabled.

    QVBoxLayout *shellLayout = new QVBoxLayout(m_shell);
    shellLayout->setContentsMargins(0, 0, 0, 0);
    shellLayout->setSpacing(0);

    m_titleBar = new TitleBar(m_shell);
    shellLayout->addWidget(m_titleBar);

    m_contentWidget = new QWidget(m_shell);
    m_contentWidget->setObjectName(QStringLiteral("FramelessDialogContent"));

    m_contentLayout = new QVBoxLayout(m_contentWidget);
    m_contentLayout->setContentsMargins(18, 16, 18, 18);
    m_contentLayout->setSpacing(12);

    shellLayout->addWidget(m_contentWidget, 1);
    rootLayout->addWidget(m_shell);

    connect(m_titleBar, &TitleBar::collapseLeftRequested, this, &FramelessDialog::collapseLeftRequested);
    connect(m_titleBar, &TitleBar::collapseRightRequested, this, &FramelessDialog::collapseRightRequested);
    connect(m_titleBar, &TitleBar::systemMoveRequested, this, &FramelessDialog::startSystemMove);
    connect(m_titleBar, &TitleBar::minimizeRequested, this, &FramelessDialog::showMinimized);
    connect(m_titleBar, &TitleBar::maximizeRestoreRequested, this, &FramelessDialog::toggleMaximizeRestore);
    connect(m_titleBar, &TitleBar::closeRequested, this, &FramelessDialog::reject);

    installEventFilter(m_titleBar);
}

QString FramelessDialog::baseStyleSheet() const
{
    if (m_darkTheme) {
        return QStringLiteral(R"(
            #DialogShell {
                background: #16171c;
                border: 1px solid rgba(255, 255, 255, 24);
                border-radius: 18px;
            }
            #DialogShell[maximized="true"] {
                border-radius: 0px;
                border: none;
            }
            #TitleBar {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                            stop:0 #202127, stop:0.55 #1b1c22, stop:1 #17181e);
                border-top-left-radius: 18px;
                border-top-right-radius: 18px;
                border-bottom: 1px solid rgba(255, 255, 255, 20);
            }
            #TitleBar[maximized="true"] {
                border-top-left-radius: 0px;
                border-top-right-radius: 0px;
            }
            #TitleSideBox { background: transparent; }
            #TitleText {
                color: #ede7df;
                font-size: 14px;
                font-weight: 600;
                letter-spacing: 0.4px;
                padding-left: 22px;
                padding-right: 22px;
            }
            #CollapseLeftButton, #CollapseRightButton {
                background: rgba(227, 196, 164, 24);
                border: 1px solid rgba(227, 196, 164, 42);
                border-radius: 11px;
            }
            #CollapseLeftButton:hover, #CollapseRightButton:hover {
                background: rgba(227, 196, 164, 42);
                border-color: rgba(227, 196, 164, 70);
            }
            #CollapseLeftButton:pressed, #CollapseRightButton:pressed {
                background: rgba(227, 196, 164, 62);
            }
            #MinButton, #MaxButton, #CloseButton {
                background: rgba(128, 132, 142, 34);
                border: 1px solid rgba(178, 183, 195, 38);
                border-radius: 11px;
            }
            #MinButton:hover, #MaxButton:hover, #CloseButton:hover {
                background: rgba(148, 153, 164, 55);
                border-color: rgba(190, 195, 207, 62);
            }
            #MinButton:pressed, #MaxButton:pressed, #CloseButton:pressed {
                background: rgba(108, 112, 122, 72);
            }
            #FramelessDialogContent {
                background: #16171c;
                border-bottom-left-radius: 18px;
                border-bottom-right-radius: 18px;
            }
            #FramelessDialogContent[maximized="true"] {
                border-bottom-left-radius: 0px;
                border-bottom-right-radius: 0px;
            }
        )");
    }

    return QStringLiteral(R"(
        #DialogShell {
            background: #f7f3eb;
            border: 1px solid rgba(121, 96, 76, 46);
            border-radius: 18px;
        }
        #DialogShell[maximized="true"] {
            border-radius: 0px;
            border: none;
        }
        #TitleBar {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #fff8ef, stop:0.52 #f8efe2, stop:1 #f1e7d8);
            border-top-left-radius: 18px;
            border-top-right-radius: 18px;
            border-bottom: 1px solid rgba(121, 96, 76, 30);
        }
        #TitleBar[maximized="true"] {
            border-top-left-radius: 0px;
            border-top-right-radius: 0px;
        }
        #TitleSideBox { background: transparent; }
        #TitleText {
            color: #4c3b31;
            font-size: 14px;
            font-weight: 600;
            letter-spacing: 0.4px;
            padding-left: 22px;
            padding-right: 22px;
        }
        #CollapseLeftButton, #CollapseRightButton {
            background: rgba(255, 255, 255, 82);
            border: 1px solid rgba(125, 100, 82, 24);
            border-radius: 11px;
        }
        #CollapseLeftButton:hover, #CollapseRightButton:hover {
            background: rgba(255, 255, 255, 145);
            border-color: rgba(125, 100, 82, 42);
        }
        #CollapseLeftButton:pressed, #CollapseRightButton:pressed {
            background: rgba(232, 211, 191, 130);
        }
        #MinButton, #MaxButton, #CloseButton {
            background: rgba(238, 239, 242, 115);
            border: 1px solid rgba(132, 136, 145, 38);
            border-radius: 11px;
        }
        #MinButton:hover, #MaxButton:hover, #CloseButton:hover {
            background: rgba(226, 228, 233, 165);
            border-color: rgba(132, 136, 145, 58);
        }
        #MinButton:pressed, #MaxButton:pressed, #CloseButton:pressed {
            background: rgba(207, 210, 217, 185);
        }
        #FramelessDialogContent {
            background: #f7f3eb;
            border-bottom-left-radius: 18px;
            border-bottom-right-radius: 18px;
        }
        #FramelessDialogContent[maximized="true"] {
            border-bottom-left-radius: 0px;
            border-bottom-right-radius: 0px;
        }
    )");
}

QString FramelessDialog::extraStyleSheet() const
{
    return QString();
}

void FramelessDialog::refreshStyleSheet()
{
    setStyleSheet(baseStyleSheet() + extraStyleSheet() + m_customStyleSheet);
}

bool FramelessDialog::nativeEvent(const QByteArray &eventType, void *message, NativeEventResult *result)
{
    Q_UNUSED(eventType)
#ifdef Q_OS_WIN
    MSG *msg = static_cast<MSG *>(message);
    if (!msg) {
        return QDialog::nativeEvent(eventType, message, result);
    }

    if (msg->message != WM_NCHITTEST) {
        return QDialog::nativeEvent(eventType, message, result);
    }

    const LONG border = static_cast<LONG>(m_resizeBorderWidth * devicePixelRatioF());
    RECT winrect;
    GetWindowRect(reinterpret_cast<HWND>(winId()), &winrect);

    const LONG x = GET_X_LPARAM(msg->lParam);
    const LONG y = GET_Y_LPARAM(msg->lParam);

    const bool resizeWidth = minimumWidth() != maximumWidth();
    const bool resizeHeight = minimumHeight() != maximumHeight();

    if (!isMaximized()) {
        if (resizeWidth) {
            if (x >= winrect.left && x < winrect.left + border) {
                if (resizeHeight && y < winrect.top + border) {
                    *result = HTTOPLEFT;
                } else if (resizeHeight && y >= winrect.bottom - border) {
                    *result = HTBOTTOMLEFT;
                } else {
                    *result = HTLEFT;
                }
                return true;
            }
            if (x < winrect.right && x >= winrect.right - border) {
                if (resizeHeight && y < winrect.top + border) {
                    *result = HTTOPRIGHT;
                } else if (resizeHeight && y >= winrect.bottom - border) {
                    *result = HTBOTTOMRIGHT;
                } else {
                    *result = HTRIGHT;
                }
                return true;
            }
        }

        if (resizeHeight) {
            if (y >= winrect.top && y < winrect.top + border) {
                *result = HTTOP;
                return true;
            }
            if (y < winrect.bottom && y >= winrect.bottom - border) {
                *result = HTBOTTOM;
                return true;
            }
        }
    }

    Q_UNUSED(x)
    Q_UNUSED(y)
#endif
    return QDialog::nativeEvent(eventType, message, result);
}
