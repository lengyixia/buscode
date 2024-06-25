#ifndef WORKMDISUBWINDOW_H
#define WORKMDISUBWINDOW_H

#include <QMdiSubWindow>
#include <QWidget>

/// @date: 2024.05.07 change by whm
/// @brief:实现关闭时不删除其中的widget的功能
class WorkMdiSubWindow : public QMdiSubWindow
{
    Q_OBJECT
public:
    explicit WorkMdiSubWindow(QWidget *parent = nullptr);
    ~WorkMdiSubWindow();

    static WorkMdiSubWindow *createSubWindow(QMdiArea *area,QWidget *w,const QSize &size);
    static void closeSubWindow(QMdiArea *area,QWidget *w);

protected:
    /// @date: 2024.06.25 change by mahg
    /// @brief:mahg
//    void closeEvent(QCloseEvent *closeEvent) override;

private:
    QWidget* contentWidget;
};

#endif // WORKMDISUBWINDOW_H
