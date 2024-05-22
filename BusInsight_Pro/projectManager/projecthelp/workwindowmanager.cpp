#include "workwindowmanager.h"
#include "workmdisubwindow.h"

#include <QDebug>
#include <QMdiArea>
#include <QMdiSubWindow>

void WorkWindowManager::keep(QMdiArea *area)
{
    QList<WindowInfo> infoList;
    for(auto& sub : area->subWindowList())
    {
        infoList.append(WindowInfo(sub->widget(),sub->isMaximized(),sub->geometry()));
    }
    m_allWorkWindowMap[area] = infoList;
}

void WorkWindowManager::load(QMdiArea *area)
{
    if(!m_allWorkWindowMap.contains(area)) return;
    WindowInfo *maxInfo = nullptr;
    for(auto &info : m_allWorkWindowMap[area])
    {
        if(!m_allWorkWidgets.contains(info.w))
        {
            qDebug() << "is deleted";
            continue;
        }

        if(info.isMax)
        {
            maxInfo = &info;
            continue;
        }
        WorkMdiSubWindow *sub = WorkMdiSubWindow::createSubWindow(area,info.w,info.geometry.size());
        sub->move(info.geometry.topLeft());
    }

    if(maxInfo)
    {
        WorkMdiSubWindow *sub = WorkMdiSubWindow::createSubWindow(area,maxInfo->w,maxInfo->geometry.size());
        sub->setWindowState(sub->windowState() | Qt::WindowMaximized);
    }
    m_allWorkWindowMap.remove(area);
}

void WorkWindowManager::removeWorkArea(QMdiArea *area)
{
    m_allWorkWindowMap.remove(area);
}

void WorkWindowManager::deleteAllWorkWidget()
{
    m_allWorkWindowMap.clear();
    qDeleteAll(m_allWorkWidgets);
    m_allWorkWidgets.clear();
}

void WorkWindowManager::addWidget(QWidget *w)
{
    m_allWorkWidgets.append(w);
}

void WorkWindowManager::removeWidget(QWidget *w)
{
    m_allWorkWidgets.removeOne(w);
}

void WorkWindowManager::addWorkWindowInfo(QMdiArea *area, QWidget *w, bool isMax, const QRect &geometry)
{
    m_allWorkWindowMap[area].push_back(WindowInfo(w,isMax,geometry));
}

//返回workwindow要保存的信息
//格式：idx,isMax,[geometry]
QStringList WorkWindowManager::getWindowInfoToStringList(const QList<QMdiArea *> &areaList, QWidget *w)
{
    QStringList res;
    if(!m_allWorkWidgets.contains(w)) return res;

    for(int i=0;i<areaList.size();++i)
    {
        if(!m_allWorkWindowMap.contains(areaList[i])) continue;
        for(auto &info : m_allWorkWindowMap[areaList[i]])
        {
            if(info.w != w) continue;
            QStringList tmp;
            tmp << QString::number(i);
            tmp << QString::number(info.isMax);
            tmp << QString::number(info.geometry.x());
            tmp << QString::number(info.geometry.y());
            tmp << QString::number(info.geometry.width());
            tmp << QString::number(info.geometry.height());
            res.push_back(tmp.join(","));
        }
    }
    return res;
}
