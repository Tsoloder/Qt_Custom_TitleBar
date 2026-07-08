#include "MainWindow.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QTextEdit>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : FramelessWidget(parent),
      m_sideBar(nullptr),
      m_mainPanel(nullptr)
{
    setMinimumSize(920, 580);
    resize(1180, 760);
    setTitleText(QStringLiteral("Hana 风格 Qt 自定义标题栏"));

    setupUi();
    refreshStyleSheet();

    connect(this, &FramelessWidget::collapseLeftRequested, this, [this]() {
        if (m_sideBar) {
            m_sideBar->setVisible(!m_sideBar->isVisible());
        }
    });

    connect(this, &FramelessWidget::collapseRightRequested, this, [this]() {
        if (m_mainPanel) {
            m_mainPanel->setVisible(!m_mainPanel->isVisible());
        }
    });
}

void MainWindow::setupUi()
{
    QFrame *content = new QFrame(contentWidget());
    content->setObjectName(QStringLiteral("DemoContent"));

    QHBoxLayout *contentBox = new QHBoxLayout(content);
    contentBox->setContentsMargins(0, 0, 0, 0);
    contentBox->setSpacing(14);

    m_sideBar = new QListWidget(content);
    m_sideBar->setObjectName(QStringLiteral("SideBar"));
    m_sideBar->setFixedWidth(230);
    m_sideBar->addItems(QStringList() << QStringLiteral("会话")
                                      << QStringLiteral("工作区")
                                      << QStringLiteral("技能")
                                      << QStringLiteral("设置"));
    m_sideBar->setCurrentRow(0);

    m_mainPanel = new QFrame(content);
    m_mainPanel->setObjectName(QStringLiteral("MainPanel"));

    QVBoxLayout *panelLayout = new QVBoxLayout(m_mainPanel);
    panelLayout->setContentsMargins(24, 22, 24, 24);
    panelLayout->setSpacing(16);

    QLabel *hero = new QLabel(QStringLiteral("把 Web/Electron 的柔和标题栏，移植到 Qt Widgets"), m_mainPanel);
    hero->setObjectName(QStringLiteral("HeroTitle"));

    QLabel *sub = new QLabel(QStringLiteral("现在 MainWindow 已继承 FramelessWidget，普通窗口可以直接复用这一套标题栏基类。"), m_mainPanel);
    sub->setObjectName(QStringLiteral("HeroSubTitle"));
    sub->setWordWrap(true);

    QTextEdit *editor = new QTextEdit(m_mainPanel);
    editor->setObjectName(QStringLiteral("DemoEditor"));
    editor->setPlainText(QStringLiteral("这里是内容区域示例。\n\n当前示例窗口已经改为继承 FramelessWidget：\n- TitleBar、无边框、阴影、圆角、缩放都由基类负责。\n- MainWindow 只负责自己的业务内容。\n- 左侧折叠按钮会隐藏/显示左侧列表。\n- 右侧折叠按钮会隐藏/显示主内容面板。\n\n你的 QWidget 业务窗口也可以按这个方式继承 FramelessWidget。"));

    panelLayout->addWidget(hero);
    panelLayout->addWidget(sub);
    panelLayout->addWidget(editor, 1);

    contentBox->addWidget(m_sideBar);
    contentBox->addWidget(m_mainPanel, 1);

    contentLayout()->addWidget(content);
}

QString MainWindow::extraStyleSheet() const
{
    return isDarkTheme()
            ? QStringLiteral(R"(
                #DemoContent {
                    background: transparent;
                }
                #SideBar {
                    background: rgba(255, 255, 255, 28);
                    border: 1px solid rgba(255, 255, 255, 22);
                    border-radius: 16px;
                    padding: 10px;
                    color: #cfc7bd;
                    outline: none;
                }
                #SideBar::item {
                    min-height: 38px;
                    padding-left: 14px;
                    border-radius: 11px;
                }
                #SideBar::item:selected {
                    background: rgba(227, 196, 164, 42);
                    color: #f2e8dd;
                }
                #SideBar::item:hover:!selected {
                    background: rgba(255, 255, 255, 32);
                }
                #MainPanel {
                    background: rgba(255, 255, 255, 28);
                    border: 1px solid rgba(255, 255, 255, 22);
                    border-radius: 18px;
                }
                #HeroTitle {
                    color: #f1ece6;
                    font-size: 24px;
                    font-weight: 700;
                }
                #HeroSubTitle {
                    color: #b7aea5;
                    font-size: 13px;
                }
                #DemoEditor {
                    background: #1d1f26;
                    border: 1px solid rgba(255, 255, 255, 24);
                    border-radius: 14px;
                    padding: 14px;
                    color: #ded8cf;
                    selection-background-color: rgba(227, 196, 164, 80);
                }
            )")
            : QStringLiteral(R"(
                #DemoContent {
                    background: transparent;
                }
                #SideBar {
                    background: rgba(255, 255, 255, 105);
                    border: 1px solid rgba(132, 108, 89, 28);
                    border-radius: 16px;
                    padding: 10px;
                    color: #5f5048;
                    outline: none;
                }
                #SideBar::item {
                    min-height: 38px;
                    padding-left: 14px;
                    border-radius: 11px;
                }
                #SideBar::item:selected {
                    background: #ead8c5;
                    color: #3f3029;
                }
                #SideBar::item:hover:!selected {
                    background: rgba(234, 216, 197, 90);
                }
                #MainPanel {
                    background: rgba(255, 255, 255, 150);
                    border: 1px solid rgba(132, 108, 89, 25);
                    border-radius: 18px;
                }
                #HeroTitle {
                    color: #332821;
                    font-size: 24px;
                    font-weight: 700;
                }
                #HeroSubTitle {
                    color: #7d6c5f;
                    font-size: 13px;
                }
                #DemoEditor {
                    background: #fffaf3;
                    border: 1px solid rgba(132, 108, 89, 32);
                    border-radius: 14px;
                    padding: 14px;
                    color: #4e4037;
                    selection-background-color: #e8c7aa;
                }
            )");
}
