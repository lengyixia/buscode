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

private slots:
    void on_pbLaunchGroupServices_clicked();

    void on_leGroupServiceName_editingFinished();

    void on_leGroupServicesDelay_editingFinished();

private:
    Ui::ServiceGroupSetting *ui;
    ModelItem* groupItem;
    DiagnoseWindow* mWndow;
    QThread* thread=nullptr;

    void runServiceGroup();
};

#endif // SERVICEGROUPSETTING_H
