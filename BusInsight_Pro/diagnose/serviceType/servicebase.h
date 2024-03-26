#ifndef SERVICEBASE_H
#define SERVICEBASE_H

#include <QWidget>
#include "ServiceInfo.h"
#include <QDebug>
//注意：2A,2C,2F,22,FB,FC,FD,Service_scrtyaccess功能没实现
class ServiceBase : public QWidget
{
    Q_OBJECT
public:
    explicit ServiceBase(ModelItem*,QWidget *parent = nullptr);

    void initPage();
    void noticfyChange();
public slots:
    void setName();
    void setServiceData(const QByteArray& data);
    void changServiceData(char value,int pos);
    void setUserDefineDataArray(const QByteArray& data);
    void setUserDefineData();
    void setRequestId();
    void setResponseId();

    void setIsFunctional(bool b);

    void launch();
signals:
    void startDiag(ModelItem*);
    void sendDataChanged(const QString& arr);

protected:
    ModelItem* item;
};

#endif // SERVICEBASE_H
