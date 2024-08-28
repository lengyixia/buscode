#include "workmdisubwindow.h"
#include "workwindowproxystyle.h"
#include "appinputdialog.h"

#include <QDebug>
#include <QMdiArea>
#include <QMenu>
#include <windows.h>
#include <windowsx.h>
#include <QShowEvent>
#include <QDateTime>
#include <QTimer>

QMap<const QMdiArea*,Geomap> WorkMdiSubWindow:: GeometryMap;

WorkMdiSubWindow::WorkMdiSubWindow(const QRect &oriRect, QWidget *parent)
    : QMdiSubWindow(parent),originRect(oriRect)
{
    setAttribute(Qt::WA_DeleteOnClose,true);
}

WorkMdiSubWindow::~WorkMdiSubWindow()
{

}

WorkMdiSubWindow *WorkMdiSubWindow::createSubWindow(QMdiArea *area, QWidget *w, const QRect &rect)
{
    WorkMdiSubWindow *sub = new WorkMdiSubWindow(rect,nullptr);
//    sub->setWindowTitle(w->windowTitle());
//    sub->setStyle(new WorkWindowProxyStyle(sub));
//    sub->setWidget(w);
//    area->addSubWindow(sub);
//    sub->setGeometry(rect);
//    sub->show();

    /// @date: 2024.06.26 change by mahg
    /// @brief:添加此语句作用是防止在window最小化时关闭window，
    /// 此时关闭了window，导致window的wiget一直处于最小化状态，显示不出来
//    w->showNormal();

    /// @date: 2024.08.28 change by jyq
    /// @brief:将耗时的任务移动到后台线程中,例如replay窗口
    QTimer::singleShot(0, [w,area, sub,rect]() {
        sub->setVisible(false); // 禁用显示
        sub->setWindowTitle(w->windowTitle());
        sub->setStyle(new WorkWindowProxyStyle(sub));
        sub->setWidget(w);
        area->addSubWindow(sub);
        sub->setGeometry(rect);
        sub->setVisible(true);  // 重新启用显示
        sub->show();
        w->showNormal();
    });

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

QRect WorkMdiSubWindow::getGeometry(const QMdiArea * area, const QWidget *w)
{
    return GeometryMap.value(area).value(w);
}

void WorkMdiSubWindow::rmRect(const QWidget *w)
{
    for(auto& v:GeometryMap)
    {
        v.remove(w);
    }

}

void WorkMdiSubWindow::closeEvent(QCloseEvent *closeEvent)
{
    if(this->windowState()&Qt::WindowMinimized)//处于最小化
        GeometryMap[this->mdiArea()][widget()]=originRect;
    else
        GeometryMap[this->mdiArea()][widget()]=geometry();

    setWidget(nullptr);
    return QMdiSubWindow::closeEvent(closeEvent);
}

void WorkMdiSubWindow::moveEvent(QMoveEvent *event)
{
    emit sigSubWindowMoved();//移动时刷新tabwidget，消除拖影
    return QMdiSubWindow::moveEvent(event);
}



