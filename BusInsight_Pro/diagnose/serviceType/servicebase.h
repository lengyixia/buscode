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
    virtual ~ServiceBase();
    void initPage();
    void noticfyChange();
    ModelItem* getItem()const{return item;}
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
    void startDiagnose(int protocol,const QString& name,int option);
signals:
    void requestDiagnose();
    void sendDataChanged(const QString& arr);
    void showDiagnoseData(const QString &dateTime,const QByteArray& data,bool isResponse,int ret);
    /// @date: 2025.07.02 change by mahg
    /// @brief: 添加一个用于处理接收到的诊断数据的回调函数
private:
    virtual void recvDiagnoseData(const QByteArray& data);
    QString lastEditStr;
protected:
    ModelItem* item;
};

#endif // SERVICEBASE_H
