#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include "framelesswindow.h"
#include "titlebarconfig.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    TitleBarConfig::setBaseHeight(36);

    FramelessWindow window;
    window.setWindowTitle("Qt Custom Title Bar");
    window.resize(800, 600);

    QWidget *centralWidget = new QWidget(&window);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);

    QLabel *label = new QLabel("自定义标题栏示例", centralWidget);
    label->setStyleSheet("font-size: 20px; font-weight: bold; color: #ffffff;");

    QLabel *infoLabel = new QLabel(centralWidget);
    infoLabel->setText(
        "支持的功能：\n"
        "- 拖拽移动窗口\n"
        "- 双击标题栏最大化/还原\n"
        "- 窗口控制按钮（最小化/最大化/关闭）\n"
        "- 边缘拖拽调整大小\n"
        "- Win11 Aero Snap 窗口吸附\n"
        "- 多屏 DPI 自适应\n"
        "- 全局配置标题栏高度"
    );
    infoLabel->setStyleSheet("color: #cccccc; font-size: 13px;");
    infoLabel->setWordWrap(true);

    QPushButton *btn = new QPushButton("测试按钮", centralWidget);
    btn->setStyleSheet(R"(
        QPushButton {
            background-color: #0078d4;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 4px;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #1089e7;
        }
        QPushButton:pressed {
            background-color: #0063b1;
        }
    )");

    layout->addWidget(label, 0, Qt::AlignCenter);
    layout->addWidget(infoLabel);
    layout->addWidget(btn, 0, Qt::AlignCenter);

    centralWidget->setStyleSheet("background-color: #2d2d30;");
    window.setCentralWidget(centralWidget);

    window.show();

    return app.exec();
}