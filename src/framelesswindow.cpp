#include "framelesswindow.h"
#include "titlebarconfig.h"
#include <QMouseEvent>
#include <QWindow>
#include <QScreen>
#include <QApplication>

FramelessWindow::FramelessWindow(QWidget *parent)
    : QMainWindow(parent), m_isDragging(false), m_resizeBorderWidth(8)
{
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint | Qt::WindowSystemMenuHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);

    initTitleBar();
}

void FramelessWindow::initTitleBar()
{
    m_titleBar = new CustomTitleBar(this);
    setMenuWidget(m_titleBar);

    connect(m_titleBar, &CustomTitleBar::doubleClicked, this, &FramelessWindow::onTitleBarDoubleClicked);

    QWindow *window = windowHandle();
    if (window) {
        connect(window, &QWindow::screenChanged, this, &FramelessWindow::onScreenChanged);
        onScreenChanged(window->screen());
    }
}

CustomTitleBar *FramelessWindow::titleBar() const
{
    return m_titleBar;
}

void FramelessWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPoint pos = event->pos();

        Qt::Edges edges = getResizingEdges(pos);
        if (edges != Qt::Edges()) {
            QWindow *window = windowHandle();
            if (window) {
                window->startSystemResize(edges);
                event->accept();
                return;
            }
        }

        if (!m_titleBar->geometry().contains(pos)) {
            QMainWindow::mousePressEvent(event);
            return;
        }

        m_isDragging = true;
        m_dragStartPos = event->globalPos();

        QWindow *window = windowHandle();
        if (window) {
            window->startSystemMove();
        }
        m_isDragging = false;
    } else {
        QMainWindow::mousePressEvent(event);
    }
}

void FramelessWindow::mouseMoveEvent(QMouseEvent *event)
{
    QMainWindow::mouseMoveEvent(event);
}

void FramelessWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isDragging = false;
    }
    QMainWindow::mouseReleaseEvent(event);
}

void FramelessWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
}

void FramelessWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::WindowStateChange) {
        m_titleBar->updateMaximizeButton(isMaximized());
    }
    QMainWindow::changeEvent(event);
}

void FramelessWindow::onTitleBarDoubleClicked()
{
    if (isMaximized()) {
        showNormal();
    } else {
        showMaximized();
    }
}

void FramelessWindow::onScreenChanged(QScreen *screen)
{
    if (!screen) {
        screen = QGuiApplication::primaryScreen();
    }

    qreal dpr = screen->devicePixelRatio();
    int baseHeight = TitleBarConfig::baseHeight();
    int scaledHeight = static_cast<int>(baseHeight * dpr);

    m_titleBar->setHeight(scaledHeight);
    m_resizeBorderWidth = static_cast<int>(8 * dpr);

    QRect screenRect = screen->availableGeometry();
    setMinimumSize(200 * dpr, 150 * dpr);
}

Qt::Edges FramelessWindow::getResizingEdges(const QPoint &pos)
{
    Qt::Edges edges;
    int w = width();
    int h = height();

    if (pos.x() <= m_resizeBorderWidth)
        edges |= Qt::LeftEdge;
    if (pos.x() >= w - m_resizeBorderWidth)
        edges |= Qt::RightEdge;
    if (pos.y() <= m_resizeBorderWidth)
        edges |= Qt::TopEdge;
    if (pos.y() >= h - m_resizeBorderWidth)
        edges |= Qt::BottomEdge;

    return edges;
}