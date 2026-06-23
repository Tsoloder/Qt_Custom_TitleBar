#pragma once

#include <QMainWindow>
#include "customtitlebar.h"

class FramelessWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit FramelessWindow(QWidget *parent = nullptr);

    CustomTitleBar *titleBar() const;
    QWidget *contentArea() const;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void changeEvent(QEvent *event) override;
    void showEvent(QShowEvent *event) override;

private slots:
    void onTitleBarDoubleClicked();
    void onScreenChanged(QScreen *screen);

private:
    void initTitleBar();
    Qt::Edges getResizingEdges(const QPoint &pos);

    CustomTitleBar *m_titleBar;
    QWidget *m_contentArea;
    bool m_isDragging;
    QPoint m_dragStartPos;
    int m_resizeBorderWidth;
};
