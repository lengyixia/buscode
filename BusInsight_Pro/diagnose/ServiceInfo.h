#ifndef SERVICEINFO_H
#define SERVICEINFO_H
#include <QString>
#include <QList>
#include <QByteArray>
#include <QTextBlock>
#include "dealDllFile/std_dllapi.h"
#include <QDebug>
#include <QMessageBox>


#define UDS_NEGATIVE_RESPONSE_SID       0x7F

class DiagnoseWindow;
enum ServiceState {
    RUNNING,
    STOPPED
};

struct DownloadContent {
    quint8 dataFormatIdentifier;
    quint8 addressIdentifier;
    QByteArray memAddress;
    QByteArray memSize;
    QByteArray data;
    QString fileName;
};

struct DIDData {
      quint16 id;
      QByteArray data;
};

typedef QSharedPointer<DownloadContent> PDownloadContent;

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

    ModelItem(DiagnoseWindow* window);
    ModelItem(const QString& nm, ItemKind kd, ModelItem *parent,DiagnoseWindow* window,bool creatFromConfig=false);
    ModelItem(const QString& nm,int serviceId,const QByteArray& initdata,const QByteArray& userData,DiagnoseWindow* window);
    ~ModelItem();
    DiagnoseWindow* m_window; //服务所在的window

    //参数op:当为CAN诊断时为是否brs，当为lin诊断时是 P2Time
    void startDiagnose(int protocol, const QString& name, int option);
    void setServiceState(ServiceState s);

    //获取最终发送的数据
    QByteArray getTxData()const;

    //0xfd
    int parseFileToDownloadInfo(const QString &fileName,QList<PDownloadContent>& ret);
    enum VKeyGenResultEx
    {
      KGRE_Ok = 0,
      KGRE_BufferToSmall = 1,
      KGRE_SecurityLevelInvalid = 2,
      KGRE_VariantInvalid = 3,
      KGRE_UnspecifiedError = 4
    };


    typedef Function<VKeyGenResultEx,const unsigned char*,unsigned int,const unsigned int,
    const char*,unsigned char*,unsigned int,unsigned int&> dllFunc;

    VKeyGenResultEx getKeyByDLL(QByteArray seed)
    {
        QString funName("GenerateKeyEx");
        dllFunc func(this->DllPath.toLatin1().data(),funName.toLatin1().data());
        func.resolveFunction();
        qDebug()<<"func.adress()"<<func.adress();
        if(func.adress()==nullptr)
        {
            QString str("warning");
            QMessageBox::warning(nullptr,str,"can not find func");
            return KGRE_UnspecifiedError;
        }

        QByteArray keyData(seed.size(), 0); //assume the size of the key equals size of seed
        unsigned int oActualKeyArraySize = 0;
        VKeyGenResultEx ret = func(reinterpret_cast<unsigned char*>(seed.data()),seed.size(),accessType,nullptr, (unsigned char*)keyData.data(), keyData.size(), oActualKeyArraySize);
        key_0XFC.clear();
        key_0XFC.append(keyData);
        return ret;
    }

    void updateUserData(bool isRequestSeed);

    //basic
    QString Name;
    ItemKind kind;
    bool isExpand;

    //item
    int serviceId;
    bool isFunctionalRequest;//0:physical,1:function
    int internalRequestId; //本诊断服务使用的id
    int intermalResponseId;//本诊断服务使用的id

    //最终发送的数据由id，serviceData，userDefineData拼接而成。
    QByteArray serviceData;
    QByteArray userDefineData;

    //某些页面额外的数据
    QByteArray userDefineData2;
    char comboxIndex=0;
    bool otherBool1=false;
    bool otherBool2=false;


    bool isEnable;
    bool noResponse=false;//只发请求不要回复
    bool useServiceId=true;
    int useDataKind=0;//0:使用所有数据，1：使用用户数据，2：使用servicedata

    QString DllPath;
    ServiceState state=STOPPED;
    QList<ModelItem*> child;
    ModelItem* m_parent;

    //fd数据
    quint8 m_dataFormatIdentifier;
    quint8 m_addressAndLengthFormatIdentifier;

    //fb数据
    QList<DIDData> m_didList;

    //fc数据
    //fc数据
    QByteArray seed_OxFC;
    QByteArray key_0XFC;
    bool isManual=true;
    quint8 accessType;
    QByteArray dataRecord;

};
#endif // SERVICEINFO_H
