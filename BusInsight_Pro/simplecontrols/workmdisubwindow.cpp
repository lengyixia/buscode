#include "workmdisubwindow.h"
#include "workwindowproxystyle.h"
#include "appinputdialog.h"

#include <QDebug>
#include <QMdiArea>
#include <QMenu>
#include <windows.h>
#include <windowsx.h>
#include <QShowEvent>

QMap<const QMdiArea*,Geomap> WorkMdiSubWindow:: GeometryMap;

WorkMdiSubWindow::WorkMdiSubWindow(const QRect &oriRect, QWidget *parent)
    : QMdiSubWindow(parent),originRect(oriRect)
{
    setAttribute(Qt::WA_DeleteOnClose,true);
}

WorkMdiSubWindow::~WorkMdiSubWindow()
{
    qDebug() << __func__;
}

WorkMdiSubWindow *WorkMdiSubWindow::createSubWindow(QMdiArea *area, QWidget *w, const QRect &rect)
{
    WorkMdiSubWindow *sub = new WorkMdiSubWindow(rect,nullptr);
    sub->setWindowTitle(w->windowTitle());
    sub->setStyle(new WorkWindowProxyStyle(sub));
    sub->setWidget(w);
    area->addSubWindow(sub);
    sub->setGeometry(rect);
    sub->show();

    /// @date: 2024.06.26 change by mahg
    /// @brief:添加此语句作用是防止在window最小化时关闭window，
    /// 此时关闭了window，导致window的wiget一直处于最小化状态，显示不出来
    w->showNormal();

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
    qDebug()<<"WorkMdiSubWindow::resizeEvent(QResizeEvent *resizeEvent)";
    emit sigSubWindowMoved();
    return QMdiSubWindow::moveEvent(event);
}



