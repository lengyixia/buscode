#ifndef WORKMDISUBWINDOW_H
#define WORKMDISUBWINDOW_H

#include <QMdiSubWindow>
#include <QMap>

 typedef QMap<const QWidget*,QRect> Geomap;
/// @date: 2024.05.07 change by whm
/// @brief:实现关闭时不删除其中的widget的功能
class WorkMdiSubWindow : public QMdiSubWindow
{
    Q_OBJECT
public:

    explicit WorkMdiSubWindow(const QRect& oriRect,QWidget *parent = nullptr);
    ~WorkMdiSubWindow();
    static WorkMdiSubWindow *createSubWindow(QMdiArea *area, QWidget *w, const QRect &size);
    static void closeSubWindow(QMdiArea *area,QWidget *w);

    static QRect getGeometry(const QMdiArea*,const QWidget* w);
    static void rmRect(const QWidget* w);

protected:
    void closeEvent(QCloseEvent *closeEvent) override;
    void moveEvent(QMoveEvent *event)override;
private:
    static QMap<const QMdiArea*,Geomap> GeometryMap;
    QRect originRect; //刚被创建出来时的大小，用来在最小化状态关闭时存储原始大小
signals:
    void sigSubWindowMoved();

};

#endif // WORKMDISUBWINDOW_H
