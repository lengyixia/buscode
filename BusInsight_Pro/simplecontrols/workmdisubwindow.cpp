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

WorkMdiSubWindow::WorkMdiSubWindow(QWidget *parent)
    : QMdiSubWindow(parent)
{
    setAttribute(Qt::WA_DeleteOnClose,true);
}

WorkMdiSubWindow::~WorkMdiSubWindow()
{
    qDebug() << __func__;
}

WorkMdiSubWindow *WorkMdiSubWindow::createSubWindow(QMdiArea *area, QWidget *w, const QRect &rect)
{
    WorkMdiSubWindow *sub = new WorkMdiSubWindow(nullptr);
    sub->setWindowTitle(w->windowTitle());
    sub->setStyle(new WorkWindowProxyStyle(sub));
    sub->setWidget(w);
    area->addSubWindow(sub);
    sub->setGeometry(rect);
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
    GeometryMap[this->mdiArea()][widget()]=geometry();

    setWidget(nullptr);
    return QMdiSubWindow::closeEvent(closeEvent);
}

