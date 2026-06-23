#pragma once

#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>

class WindowControls : public QWidget
{
    Q_OBJECT

public:
    explicit WindowControls(QWidget *parent = nullptr);

    void updateMaximizeButton(bool isMaximized);
    void setButtonSize(int size);

private:
    QPushButton *m_minBtn;
    QPushButton *m_maxBtn;
    QPushButton *m_closeBtn;
    QHBoxLayout *m_layout;

    void createButtons();
    void setupButtonStyles();
    void connectSignals();
};
