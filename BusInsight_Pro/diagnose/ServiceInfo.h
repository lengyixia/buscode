#ifndef SERVICEINFO_H
#define SERVICEINFO_H
#include <QString>
#include <QList>
#include <QByteArray>

enum ServiceState {
    RUNNING,
    STOPPED
};

class ModelItem
{
public:
    enum ItemKind{
        RootItem=0,
        ServiceGroup =1,
        ServiceItem,
        NewGroup,
        NewService
    };

    ModelItem(const QString& nm, ItemKind kd, ModelItem *parent);
    ModelItem(const QString& nm,int serviceId,const QByteArray& initdata,const QByteArray& userData);
    ~ModelItem();

    //获取最终发送的数据
    QByteArray getTxData()const;
    QByteArray getDisplayData()const;
    //group
    QString Name;
    ItemKind kind;
    int delayBetweenService;

    int serviceId;
    bool isFunctionalRequest;//0:physical,1:function
    int internalRequestId; //本诊断服务使用的id
    int intermalResponseId;//本诊断服务使用的id

    //最终发送的数据由id，serviceData，userDefineData拼接而成。
    QByteArray serviceData;
    QByteArray userDefineData;
    bool isEnable;
    bool noResponse=false;//只发请求不要回复
    bool userDataEnable=false;
    bool otherBool1=false;
    bool otehrBool2=false;
    QString DllPath;
    ServiceState state;
    QList<ModelItem*> child;
    ModelItem* m_parent;
};
#endif // SERVICEINFO_H
