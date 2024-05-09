#ifndef WORKWINDOWMANAGER_H
#define WORKWINDOWMANAGER_H

#include <QList>
#include <QMap>
#include <QRect>
class QMdiArea;
class QWidget;

class WorkWindowManager
{
public:
    void keep(QMdiArea *area);
    void load(QMdiArea *area);
    void removeWorkArea(QMdiArea *area);
    void deleteAllWorkWidget();

    void addWidget(QWidget *w);
    void removeWidget(QWidget *w);
    void addWorkWindowInfo(QMdiArea *area,QWidget *w,bool isMax,const QRect &geometry);

    QStringList getWindowInfoToStringList(const QList<QMdiArea*> &areaList,QWidget *w);
private:
    struct WindowInfo
    {
        QWidget *w;
        bool isMax;
        QRect geometry;

        WindowInfo(QWidget *_w,bool _isMax,const QRect &_geometry)
            : w(_w),isMax(_isMax),geometry(_geometry)
        {
        }
    };
    QMap<QMdiArea*,QList<WindowInfo>> m_allWorkWindowMap;
    QList<QWidget*> m_allWorkWidgets;
};

#endif // WORKWINDOWMANAGER_H
