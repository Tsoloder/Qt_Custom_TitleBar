#include "customtitlebar.h"
#include "titlebarconfig.h"
#include <QPainter>
#include <QMouseEvent>
#include <QScreen>
#include <QDebug>

CustomTitleBar::CustomTitleBar(QWidget *parent)
    : QWidget(parent), m_height(TitleBarConfig::baseHeight())
{
    setAutoFillBackground(true);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(45, 45, 48));
    pal.setColor(QPalette::WindowText, Qt::white);
    setPalette(pal);

    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(10, 0, 0, 0);
    m_layout->setSpacing(8);
    m_layout->setAlignment(Qt::AlignVCenter);

    m_iconLabel = new QLabel(this);
    m_iconLabel->setFixedSize(16, 16);

    m_titleLabel = new QLabel(this);
    m_titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_titleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_titleLabel->setStyleSheet("color: white; font-family: 'Segoe UI', sans-serif; font-size: 12px;");

    m_controls = new WindowControls(this);

    m_layout->addWidget(m_iconLabel);
    m_layout->addWidget(m_titleLabel);
    m_layout->addWidget(m_controls);

    setFixedHeight(m_height);
    setMinimumWidth(200);

    qDebug() << "CustomTitleBar created, height:" << m_height << "minWidth:" << minimumWidth();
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
    painter.fillRect(rect(), QColor(45, 45, 48));

    // 绘制底部边框线
    painter.setPen(QColor(60, 60, 63));
    painter.drawLine(0, height() - 1, width(), height() - 1);
}
