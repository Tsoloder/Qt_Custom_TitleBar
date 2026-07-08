# Qt_Custom_TitleBar

基于 Qt5.12.2 + VS2022 + Qt VS Tools 的自定义标题栏示例。

## 效果

参考 HanaAgent/openhanako 的桌面端视觉方向：

- 暖色、柔和、低对比度的顶部标题栏
- 无边框窗口
- 圆角窗口壳与阴影
- SVG 标题栏图标，适合高 DPI
- 支持 Win11 原生标题栏拖拽逻辑，标题栏空白区域返回 `HTCAPTION`
- 支持拖动到屏幕顶部/边缘时的 Windows Snap 选择与吸附行为
- 支持最大化按钮悬停触发 Win11 Snap Layout 菜单，最大化按钮区域返回 `HTMAXBUTTON`
- 支持双击标题栏最大化/还原
- 支持最小化、最大化/还原、关闭
- Windows 下支持边缘和四角缩放
- Windows 10/11 DWM 能力检测与增强：暗色窗口属性、Win11 圆角，旧系统自动退化

## 开发环境

- Qt 5.12.2
- Visual Studio 2022
- Qt VS Tools
- Qt modules: widgets, svg
- Windows 增强效果通过 `WindowsWindowEffects` 封装，使用 `RtlGetVersion` 检测系统版本，DWM 调用失败时自动忽略。

## 在 Visual Studio 中打开

1. 安装并配置 Qt VS Tools，使 VS 能识别 Qt 5.12.2 Kit。
2. 在 VS 中选择 `Qt VS Tools` -> `Open Qt Project File (.pro)`。
3. 打开 `Qt_Custom_TitleBar.pro`。
4. 选择对应的 Qt 5.12.2 msvc kit 后构建运行。

## 文件说明

- `MainWindow.*`：继承 `FramelessWidget` 的示例主窗口，只负责示例内容区。
- `FramelessWidget.*`：普通 QWidget 顶层窗口的无边框基类。
- `FramelessDialog.*`：QDialog 对话框的无边框基类。
- `WindowsWindowEffects.*`：Windows 版本检测和 DWM 增强效果封装。
- `TitleBar.*`：标题栏、SVG 按钮、Win11 命中测试、双击最大化。
- `resources.qrc`：Qt 资源文件。
- `resources/icons/*.svg`：标题栏所用 SVG 图标。

## 接入你自己的界面

推荐直接使用基础基类：

- `FramelessWidget`：普通 QWidget 顶层窗口使用。
- `FramelessDialog`：需要 `exec()` / `accept()` / `reject()` 的对话框使用。
- `TitleBar`：只作为标题栏控件，不建议业务窗口直接继承它。

核心接口：

```cpp
void setTitleText(const QString &text);
QVBoxLayout *contentLayout() const;
QWidget *contentWidget() const;
TitleBar *titleBar() const;

void setContentMargins(int left, int top, int right, int bottom);
void setResizeBorderWidth(int width);
int resizeBorderWidth() const;

void setCustomStyleSheet(const QString &styleSheet);
QString customStyleSheet() const;

virtual void setDarkTheme(bool enabled);
bool isDarkTheme() const;
```

样式扩展建议：

```cpp
protected:
    QString extraStyleSheet() const override;
```

不要在子类里使用：

```cpp
setStyleSheet(styleSheet() + newStyle);
```

否则主题切换后样式会重复叠加。推荐 override `extraStyleSheet()` 或调用 `setCustomStyleSheet()`。

普通窗口示例：

```cpp
class UserWindow : public FramelessWidget
{
public:
    explicit UserWindow(QWidget *parent = nullptr)
        : FramelessWidget(parent)
    {
        setTitleText(QStringLiteral("用户管理"));
        contentLayout()->addWidget(new UserManageWidget(this));
    }
};
```

对话框示例：

```cpp
class LoginDialog : public FramelessDialog
{
public:
    explicit LoginDialog(QWidget *parent = nullptr)
        : FramelessDialog(parent)
    {
        setTitleText(QStringLiteral("登录"));
        contentLayout()->addWidget(new LoginPanel(this));
    }
};
```

折叠按钮信号：

```cpp
connect(titleBar(), &TitleBar::collapseLeftRequested, this, []() {
    // 折叠左侧面板
});

connect(titleBar(), &TitleBar::collapseRightRequested, this, []() {
    // 折叠右侧面板
});
```

当前 `MainWindow` 示例已经改为继承 `FramelessWidget`，用于展示基础基类的标准用法。示例通过 override `extraStyleSheet()` 提供业务样式，避免样式表重复追加。新窗口建议优先继承 `FramelessWidget` 或 `FramelessDialog`。
