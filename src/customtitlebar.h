#pragma once

#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include "windowcontrols.h"

class CustomTitleBar : public QWidget
{
    Q_OBJECT

public:
    explicit CustomTitleBar(QWidget *parent = nullptr);

    QString title() const;
    void setTitle(const QString &title);

    void setHeight(int height);
    int height() const;

    void setWindowIcon(const QIcon &icon);
    QIcon windowIcon() const;

    void updateMaximizeButton(bool isMaximized);

signals:
    void doubleClicked();

protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    QLabel *m_titleLabel;
    QLabel *m_iconLabel;
    WindowControls *m_controls;
    QHBoxLayout *m_layout;
    int m_height;
};
