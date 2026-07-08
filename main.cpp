#include "MainWindow.h"

#include <QApplication>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Qt Custom TitleBar"));
    QApplication::setOrganizationName(QStringLiteral("HanaStyle"));

    QFont font(QStringLiteral("Microsoft YaHei UI"));
    font.setPointSize(9);
    app.setFont(font);

    MainWindow window;
    window.resize(1180, 760);
    window.show();

    return app.exec();
}
