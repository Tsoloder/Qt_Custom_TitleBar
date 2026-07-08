#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "FramelessWidget.h"

class QFrame;
class QListWidget;

class MainWindow : public FramelessWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    QString extraStyleSheet() const override;

private:
    void setupUi();

private:
    QListWidget *m_sideBar;
    QFrame *m_mainPanel;
};

#endif // MAINWINDOW_H
