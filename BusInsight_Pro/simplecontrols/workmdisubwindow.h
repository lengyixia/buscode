#ifndef WORKMDISUBWINDOW_H
#define WORKMDISUBWINDOW_H

#include <QMdiSubWindow>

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
    void closeEvent(QCloseEvent *closeEvent) override;
};

#endif // WORKMDISUBWINDOW_H
