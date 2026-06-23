# Qt5.12.2+VS2022 自定义标题栏设计文档

## 1. 需求分析

### 1.1 功能需求

| 需求项 | 描述 | 来源 |
|--------|------|------|
| Win11 交互逻辑 | 窗口控制按钮（最小化/最大化/关闭）、拖拽移动、双击最大化、窗口吸附对齐 | 用户选择 |
| 标题栏高度自定义 | 通过全局配置统一设置所有窗口的标题栏高度 | 用户选择 |
| 多屏 DPI 适配 | 窗口在不同 DPI 屏幕间移动时自动适配，保持清晰度 | 用户选择 |

### 1.2 技术约束

- Qt 版本：5.12.2
- 编译器：VS2022
- 目标平台：Windows 11

---

## 2. 架构设计

### 2.1 组件结构

```
┌─────────────────────────────────────────────────────────────┐
│                   FramelessWindow                           │
│  ┌─────────────────────────────────────────────────────┐    │
│  │              CustomTitleBar                          │    │
│  │  ┌─────────────┐ ┌─────────────────┐ ┌──────────┐   │    │
│  │  │  TitleLabel │ │   DragArea      │ │Controls  │   │    │
│  │  │ (窗口标题)   │ │ (拖拽区域)      │ │(最小/最大/关闭)│ │    │
│  │  └─────────────┘ └─────────────────┘ └──────────┘   │    │
│  └─────────────────────────────────────────────────────┘    │
│  ┌─────────────────────────────────────────────────────┐    │
│  │              CentralWidget (内容区域)                │    │
│  └─────────────────────────────────────────────────────┘    │
└─────────────────────────────────────────────────────────────┘
```

### 2.2 核心类设计

| 类名 | 职责 | 父类 |
|------|------|------|
| `CustomTitleBar` | 自定义标题栏组件，包含标题、控制按钮、拖拽区域 | `QWidget` |
| `FramelessWindow` | 无框窗口基类，集成标题栏和 DPI 适配 | `QMainWindow` |
| `WindowControls` | 窗口控制按钮组（最小化/最大化/关闭） | `QWidget` |

---

## 3. 关键实现方案

### 3.1 无框窗口基础

**方案**：使用 `Qt::FramelessWindowHint` 移除原生标题栏

```cpp
// FramelessWindow 构造函数中
setWindowFlags(Qt::Window | Qt::FramelessWindowHint | Qt::WindowSystemMenuHint);
```

**优点**：完全控制窗口外观，无原生标题栏干扰

**缺点**：需要自行实现所有窗口控制功能

---

### 3.2 拖拽移动实现

**方案**：重写 `mousePressEvent`/`mouseMoveEvent`，调用系统 API 实现原生拖拽体验

```cpp
void FramelessWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isDragArea(event->pos())) {
        QWindow *window = windowHandle();
        if (window) {
            window->startSystemMove();  // 调用系统拖拽，支持 Aero Snap
        }
    }
    QMainWindow::mousePressEvent(event);
}
```

**优点**：
- 支持 Win11 Aero Snap（窗口吸附）
- 支持系统级拖拽动画
- 支持任务栏预览

---

### 3.3 窗口控制按钮

**设计**：自定义按钮样式，模拟 Win11 视觉效果

| 按钮 | 功能 | 悬停效果 |
|------|------|----------|
| 最小化 | `showMinimized()` | 背景高亮 |
| 最大化/还原 | `showMaximized()` / `showNormal()` | 背景高亮 |
| 关闭 | `close()` | 红色高亮 |

**实现**：使用 `QPushButton` 自定义样式表

---

### 3.4 DPI 适配

**方案**：监听屏幕变化事件，动态调整标题栏高度

```cpp
void FramelessWindow::onScreenChanged(QScreen *screen)
{
    qreal dpr = screen->devicePixelRatio();
    int titleBarHeight = BASE_HEIGHT * dpr;
    m_titleBar->setFixedHeight(titleBarHeight);
}
```

**触发时机**：
1. 窗口初始化时
2. 窗口移动到其他屏幕时（监听 `QWindow::screenChanged` 信号）

---

### 3.5 全局配置

**设计**：通过静态成员或配置文件统一管理标题栏高度

```cpp
// 全局配置类
class TitleBarConfig {
public:
    static int baseHeight() { return m_baseHeight; }
    static void setBaseHeight(int height) { m_baseHeight = height; }
private:
    static int m_baseHeight;  // 默认 32px
};
```

---

## 4. 交互逻辑

### 4.1 双击标题栏

```cpp
void CustomTitleBar::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QMainWindow *window = qobject_cast<QMainWindow*>(parent());
        if (window->isMaximized()) {
            window->showNormal();
        } else {
            window->showMaximized();
        }
    }
}
```

### 4.2 窗口边缘拖拽调整大小

**方案**：在窗口边缘区域监听鼠标事件，调用系统 resize

```cpp
void FramelessWindow::mousePressEvent(QMouseEvent *event)
{
    Qt::Edges edges = getResizingEdges(event->pos());
    if (edges != Qt::Edges()) {
        windowHandle()->startSystemResize(edges);
    }
}
```

---

## 5. 类图

```
┌─────────────────┐       ┌─────────────────┐
│ CustomTitleBar  │       │ WindowControls  │
├─────────────────┤       ├─────────────────┤
│ - m_titleLabel  │       │ - m_minBtn      │
│ - m_dragArea    │       │ - m_maxBtn      │
│ - m_controls    │       │ - m_closeBtn    │
├─────────────────┤       ├─────────────────┤
│ + setTitle()    │       │ + updateState() │
│ + setHeight()   │       └─────────────────┘
└────────┬────────┘
         │
         ▼
┌─────────────────┐       ┌─────────────────┐
│ FramelessWindow │───────│TitleBarConfig   │
├─────────────────┤       ├─────────────────┤
│ - m_titleBar    │       │ + baseHeight()  │
├─────────────────┤       │ + setBaseHeight()│
│ + setTitle()    │       └─────────────────┘
│ + onScreenChanged()
└─────────────────┘
```

---

## 6. 文件结构

```
src/
├── customtitlebar.cpp      # CustomTitleBar 实现
├── customtitlebar.h        # CustomTitleBar 头文件
├── framelesswindow.cpp     # FramelessWindow 实现
├── framelesswindow.h       # FramelessWindow 头文件
├── windowcontrols.cpp      # WindowControls 实现
├── windowcontrols.h        # WindowControls 头文件
├── titlebarconfig.h        # 全局配置类
└── main.cpp                # 示例入口
```

---

## 7. 测试要点

| 测试项 | 测试方法 |
|--------|----------|
| 拖拽移动 | 鼠标按住标题栏拖动窗口 |
| 双击最大化 | 双击标题栏验证最大化/还原切换 |
| 窗口控制按钮 | 点击最小化/最大化/关闭按钮 |
| DPI 适配 | 将窗口拖到不同 DPI 的显示器 |
| Aero Snap | 拖窗口到屏幕边缘验证吸附功能 |
| 边缘调整大小 | 鼠标悬停窗口边缘拖动调整大小 |

---

## 8. 兼容性

- Qt 5.12.2+
- Windows 10/11
- VS2022 编译环境