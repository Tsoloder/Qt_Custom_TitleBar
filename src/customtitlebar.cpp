#include "customtitlebar.h"
#include "titlebarconfig.h"
#include <QPainter>
#include <QMouseEvent>
#include <QScreen>

CustomTitleBar::CustomTitleBar(QWidget *parent)
    : QWidget(parent), m_height(TitleBarConfig::baseHeight())
{
    setAttribute(Qt::WA_StyledBackground);

    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(10, 0, 0, 0);
    m_layout->setSpacing(8);
    m_layout->setAlignment(Qt::AlignVCenter);

    m_iconLabel = new QLabel(this);
    m_iconLabel->setFixedSize(16, 16);

    m_titleLabel = new QLabel(this);
    m_titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_titleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    m_controls = new WindowControls(this);

    m_layout->addWidget(m_iconLabel);
    m_layout->addWidget(m_titleLabel);
    m_layout->addWidget(m_controls);

    QString styleSheet = QString(R"(
        QWidget {
            background-color: #1e1e1e;
            color: #ffffff;
            font-family: "Segoe UI", sans-serif;
            font-size: 12px;
        }
        QLabel {
            background: transparent;
        }
    )");

    setStyleSheet(styleSheet);
    setFixedHeight(m_height);
}

QString CustomTitleBar::title() const
{
    return m_titleLabel->text();
}

void CustomTitleBar::setTitle(const QString &title)
{
    m_titleLabel->setText(title);
}

void CustomTitleBar::setHeight(int height)
{
    int minH = TitleBarConfig::minimumHeight();
    int maxH = TitleBarConfig::maximumHeight();
    m_height = qBound(minH, height, maxH);
    setFixedHeight(m_height);
    m_controls->setButtonSize(m_height);
}

int CustomTitleBar::height() const
{
    return m_height;
}

void CustomTitleBar::setWindowIcon(const QIcon &icon)
{
    if (!icon.isNull()) {
        m_iconLabel->setPixmap(icon.pixmap(16, 16));
    }
}

QIcon CustomTitleBar::windowIcon() const
{
    if (m_iconLabel->pixmap()) {
        return QIcon(*m_iconLabel->pixmap());
    }
    return QIcon();
}

void CustomTitleBar::updateMaximizeButton(bool isMaximized)
{
    m_controls->updateMaximizeButton(isMaximized);
}

void CustomTitleBar::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit doubleClicked();
    }
    QWidget::mouseDoubleClickEvent(event);
}

void CustomTitleBar::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setPen(Qt::transparent);
    painter.setBrush(QColor(30, 30, 30));
    painter.drawRect(rect());
}