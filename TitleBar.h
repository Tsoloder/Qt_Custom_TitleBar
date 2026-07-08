#ifndef TITLEBAR_H
#define TITLEBAR_H

#include <QWidget>
#include <QPoint>

class QLabel;
class QPushButton;

enum class TitleBarHitRole
{
    None,
    Caption,
    CollapseLeft,
    CollapseRight,
    Minimize,
    Maximize,
    Close
};

class TitleBar : public QWidget
{
    Q_OBJECT

public:
    explicit TitleBar(QWidget *parent = nullptr);
    void setWindowTitleText(const QString &text);
    TitleBarHitRole hitTestGlobal(const QPoint &globalPos) const;

signals:
    void collapseLeftRequested();
    void collapseRightRequested();
    void systemMoveRequested(const QPoint &globalPos, double xRatio);
    void minimizeRequested();
    void maximizeRestoreRequested();
    void closeRequested();

protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void updateMaximizeIcon();

private:
    QPushButton *createWindowButton(const QString &objectName, const QString &iconPath, const QString &toolTip);
    QWidget *windowWidget() const;
    bool canDragFrom(const QPoint &pos) const;
    bool containsGlobalPoint(const QWidget *widget, const QPoint &globalPos) const;

private:
    QLabel *m_titleLabel;
    QPushButton *m_collapseLeftButton;
    QPushButton *m_collapseRightButton;
    QPushButton *m_minButton;
    QPushButton *m_maxButton;
    QPushButton *m_closeButton;
    QPoint m_pressPosition;
    bool m_leftButtonPressed;
};

#endif // TITLEBAR_H
