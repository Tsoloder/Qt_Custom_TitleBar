#include "TitleBar.h"

#include <QApplication>
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>
#include <QStyle>
#include <QTimer>

TitleBar::TitleBar(QWidget *parent)
    : QWidget(parent),
      m_titleLabel(new QLabel(this)),
      m_collapseLeftButton(nullptr),
      m_collapseRightButton(nullptr),
      m_minButton(nullptr),
      m_maxButton(nullptr),
      m_closeButton(nullptr),
      m_leftButtonPressed(false)
{
    setObjectName(QStringLiteral("TitleBar"));
    setFixedHeight(48);
    setMouseTracking(true);

    m_titleLabel->setObjectName(QStringLiteral("TitleText"));
    m_titleLabel->setText(QStringLiteral("Qt Custom TitleBar"));
    m_titleLabel->setAlignment(Qt::AlignCenter);

    m_collapseLeftButton = createWindowButton(QStringLiteral("CollapseLeftButton"), QStringLiteral(":/icons/title_collapse_left.svg"), QStringLiteral("向左折叠"));
    m_collapseRightButton = createWindowButton(QStringLiteral("CollapseRightButton"), QStringLiteral(":/icons/title_collapse_right.svg"), QStringLiteral("向右折叠"));
    m_minButton = createWindowButton(QStringLiteral("MinButton"), QStringLiteral(":/icons/window_minimize.svg"), QStringLiteral("最小化"));
    m_maxButton = createWindowButton(QStringLiteral("MaxButton"), QStringLiteral(":/icons/window_maximize.svg"), QStringLiteral("最大化/还原"));
    m_closeButton = createWindowButton(QStringLiteral("CloseButton"), QStringLiteral(":/icons/window_close.svg"), QStringLiteral("关闭"));

    QHBoxLayout *leftLayout = new QHBoxLayout;
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(8);
    leftLayout->addWidget(m_collapseLeftButton);
    leftLayout->addStretch(1);

    QWidget *leftBox = new QWidget(this);
    leftBox->setObjectName(QStringLiteral("TitleSideBox"));
    leftBox->setLayout(leftLayout);

    QHBoxLayout *rightLayout = new QHBoxLayout;
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(8);
    rightLayout->addStretch(1);
    rightLayout->addWidget(m_collapseRightButton);
    rightLayout->addWidget(m_minButton);
    rightLayout->addWidget(m_maxButton);
    rightLayout->addWidget(m_closeButton);

    QWidget *rightBox = new QWidget(this);
    rightBox->setObjectName(QStringLiteral("TitleSideBox"));
    rightBox->setLayout(rightLayout);

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 8, 12, 6);
    layout->setSpacing(0);
    layout->addWidget(leftBox, 1);
    layout->addWidget(m_titleLabel, 0);
    layout->addWidget(rightBox, 1);
    setLayout(layout);

    connect(m_collapseLeftButton, &QPushButton::clicked, this, &TitleBar::collapseLeftRequested);
    connect(m_collapseRightButton, &QPushButton::clicked, this, &TitleBar::collapseRightRequested);
    connect(m_minButton, &QPushButton::clicked, this, &TitleBar::minimizeRequested);
    connect(m_maxButton, &QPushButton::clicked, this, &TitleBar::maximizeRestoreRequested);
    connect(m_closeButton, &QPushButton::clicked, this, &TitleBar::closeRequested);

    QTimer::singleShot(0, this, &TitleBar::updateMaximizeIcon);
}

void TitleBar::setWindowTitleText(const QString &text)
{
    m_titleLabel->setText(text);
}

TitleBarHitRole TitleBar::hitTestGlobal(const QPoint &globalPos) const
{
    const QPoint localPos = mapFromGlobal(globalPos);
    if (!rect().contains(localPos)) {
        return TitleBarHitRole::None;
    }

    if (containsGlobalPoint(m_collapseLeftButton, globalPos)) {
        return TitleBarHitRole::CollapseLeft;
    }
    if (containsGlobalPoint(m_collapseRightButton, globalPos)) {
        return TitleBarHitRole::CollapseRight;
    }
    if (containsGlobalPoint(m_minButton, globalPos)) {
        return TitleBarHitRole::Minimize;
    }
    if (containsGlobalPoint(m_maxButton, globalPos)) {
        return TitleBarHitRole::Maximize;
    }
    if (containsGlobalPoint(m_closeButton, globalPos)) {
        return TitleBarHitRole::Close;
    }

    return TitleBarHitRole::Caption;
}

void TitleBar::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && canDragFrom(event->pos())) {
        emit maximizeRestoreRequested();
        event->accept();
        return;
    }
    QWidget::mouseDoubleClickEvent(event);
}

void TitleBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && canDragFrom(event->pos())) {
        m_leftButtonPressed = true;
        m_pressPosition = event->pos();
        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void TitleBar::mouseMoveEvent(QMouseEvent *event)
{
    if (m_leftButtonPressed && (event->buttons() & Qt::LeftButton)) {
        const int distance = (event->pos() - m_pressPosition).manhattanLength();
        if (distance >= QApplication::startDragDistance()) {
            m_leftButtonPressed = false;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            const QPoint globalPosition = event->globalPosition().toPoint();
#else
            const QPoint globalPosition = event->globalPos();
#endif
            const double xRatio = width() > 0
                    ? qBound(0.0, static_cast<double>(event->pos().x()) / static_cast<double>(width()), 1.0)
                    : 0.5;
            emit systemMoveRequested(globalPosition, xRatio);
            event->accept();
            return;
        }
    }

    QWidget::mouseMoveEvent(event);
}

void TitleBar::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_leftButtonPressed = false;
    }

    QWidget::mouseReleaseEvent(event);
}

bool TitleBar::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)
    if (event->type() == QEvent::WindowStateChange) {
        updateMaximizeIcon();
    }
    return QWidget::eventFilter(watched, event);
}

void TitleBar::updateMaximizeIcon()
{
    QWidget *win = windowWidget();
    const bool maximized = win && win->isMaximized();
    m_maxButton->setIcon(QIcon(maximized ? QStringLiteral(":/icons/window_restore.svg")
                                         : QStringLiteral(":/icons/window_maximize.svg")));
}

QPushButton *TitleBar::createWindowButton(const QString &objectName, const QString &iconPath, const QString &toolTip)
{
    QPushButton *button = new QPushButton(this);
    button->setObjectName(objectName);
    button->setToolTip(toolTip);
    button->setIcon(QIcon(iconPath));
    button->setIconSize(QSize(17, 17));
    button->setFixedSize(34, 32);
    button->setCursor(Qt::ArrowCursor);
    button->setFocusPolicy(Qt::NoFocus);
    return button;
}

QWidget *TitleBar::windowWidget() const
{
    return const_cast<TitleBar *>(this)->window();
}

bool TitleBar::canDragFrom(const QPoint &pos) const
{
    const QPoint globalPos = mapToGlobal(pos);
    return hitTestGlobal(globalPos) == TitleBarHitRole::Caption;
}

bool TitleBar::containsGlobalPoint(const QWidget *widget, const QPoint &globalPos) const
{
    if (!widget || !widget->isVisible()) {
        return false;
    }

    const QRect globalRect(widget->mapToGlobal(QPoint(0, 0)), widget->size());
    return globalRect.contains(globalPos);
}
