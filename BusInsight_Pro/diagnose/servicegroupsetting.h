#ifndef SERVICEGROUPSETTING_H
#define SERVICEGROUPSETTING_H

#include <QWidget>
#include "ServiceInfo.h"
#include <QThread>
#include <diagnosewindow.h>

namespace Ui {
class ServiceGroupSetting;
}

class ServiceGroupSetting : public QWidget
{
    Q_OBJECT

public:
    explicit ServiceGroupSetting(ModelItem* GroupItem,DiagnoseWindow* window,QWidget *parent = nullptr);
    ~ServiceGroupSetting();
public slots:
    void flushBtnStatus();

private slots:
    void on_pbLaunchGroupServices_clicked();
    void on_leGroupServiceName_editingFinished();
    void on_leGroupServicesDelay_editingFinished();

    void on_spMaxSendRequestTime_valueChanged(int arg1);

signals:
    void onRunInThread(ModelItem* modelItem);
    void onStopService();

private:
    Ui::ServiceGroupSetting *ui;
    DiagnoseWindow* mWndow;
    ModelItem* groupItem;
    QString lastEditName; // 用于存储上次更改的Group名字

};

#endif // SERVICEGROUPSETTING_H
