#include "workmdisubwindow.h"
#include "workwindowproxystyle.h"
#include "appinputdialog.h"

#include <QDebug>
#include <QMdiArea>
#include <QMenu>
#include <windows.h>
#include <windowsx.h>

WorkMdiSubWindow::WorkMdiSubWindow(QWidget *parent)
    : QMdiSubWindow(parent)
{
    /// @date: 2024.06.25 change by mahg
    /// @brief:不再关闭即删除
//    setAttribute(Qt::WA_DeleteOnClose,true);
}

WorkMdiSubWindow::~WorkMdiSubWindow()
{
    qDebug() << __func__;
}

WorkMdiSubWindow *WorkMdiSubWindow::createSubWindow(QMdiArea *area, QWidget *w, const QSize &size)
{
    WorkMdiSubWindow *sub = new WorkMdiSubWindow();
    sub->setWindowTitle(w->windowTitle());
    sub->setStyle(new WorkWindowProxyStyle(sub));
    sub->setWidget(w);
    sub->setGeometry(QRect(QPoint(0,0),size));

    area->addSubWindow(sub);
    sub->show();

    //添加修改窗口名字的功能
    QMenu *systemMenu = sub->systemMenu();
    systemMenu->clear();
    QAction *renameAct = systemMenu->addAction(tr("Rename"));
    connect(renameAct,&QAction::triggered,[w](){
        QString newName = AppInputDialog::getText(nullptr,tr("Rename"),tr("Please input new window name."),w->windowTitle());
        if(newName.isEmpty()) return;
        w->setWindowTitle(newName);
    });
    return sub;

}

void WorkMdiSubWindow::closeSubWindow(QMdiArea *area, QWidget *w)
{
    for(auto sub : area->subWindowList())
    {
        if(sub->widget() == w)
        {
            sub->close();
            return;
        }
    }
}

//void WorkMdiSubWindow::closeEvent(QCloseEvent *closeEvent)
//{
//    setWidget(nullptr);
//    return QMdiSubWindow::closeEvent(closeEvent);
//}

