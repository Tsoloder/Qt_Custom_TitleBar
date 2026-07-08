#ifndef FRAMELESSDIALOG_H
#define FRAMELESSDIALOG_H

#include "FramelessWindowCommon.h"

#include <QDialog>
#include <QRect>

class QFrame;
class QGraphicsDropShadowEffect;
class QVBoxLayout;
class TitleBar;

// FramelessDialog is the reusable base class for modal/non-modal QDialog windows.
// It keeps QDialog semantics such as exec(), accept() and reject().
class FramelessDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FramelessDialog(QWidget *parent = nullptr);
    ~FramelessDialog() override = default;

    // Basic integration API.
    void setTitleText(const QString &text);
    QVBoxLayout *contentLayout() const;
    QWidget *contentWidget() const;
    TitleBar *titleBar() const;

    // Optional tuning API for host projects.
    void setContentMargins(int left, int top, int right, int bottom);
    void setResizeBorderWidth(int width);
    int resizeBorderWidth() const;

    // Append project-level stylesheet without modifying the base theme.
    void setCustomStyleSheet(const QString &styleSheet);
    QString customStyleSheet() const;

    virtual void setDarkTheme(bool enabled);
    bool isDarkTheme() const;

signals:
    // These are forwarded from TitleBar. Host dialogs decide what to fold.
    void collapseLeftRequested();
    void collapseRightRequested();

protected:
    bool nativeEvent(const QByteArray &eventType, void *message, NativeEventResult *result) override;
    void changeEvent(QEvent *event) override;

    // Override this in derived dialogs to provide page-specific styles.
    // Do not call setStyleSheet(styleSheet() + ...); use this hook instead.
    virtual QString extraStyleSheet() const;
    void refreshStyleSheet();

private slots:
    void toggleMaximizeRestore();
    void startSystemMove(const QPoint &globalPos, double xRatio);
    void restoreFromMaximized();

private:
    void setupFrame();
    QString baseStyleSheet() const;
    void updateMaximizedAppearance();
    void recreateShadowEffect();
    void removeShadowEffect();

private:
    QFrame *m_shell;
    QGraphicsDropShadowEffect *m_shadowEffect;
    TitleBar *m_titleBar;
    QWidget *m_contentWidget;
    QVBoxLayout *m_contentLayout;
    int m_resizeBorderWidth;
    bool m_darkTheme;
    QRect m_normalGeometry;
    QString m_customStyleSheet;
};

#endif // FRAMELESSDIALOG_H
