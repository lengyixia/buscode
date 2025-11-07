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

enum VKeyGenResultEx
{
  KGRE_Ok = 0,
  KGRE_BufferToSmall = 1,
  KGRE_SecurityLevelInvalid = 2,
  KGRE_VariantInvalid = 3,
  KGRE_UnspecifiedError = 4,
//mahg dingyi
  KGRE_CalKeyByteExe32Fail = 5,
  KGRE_OPEN_32EXEFAIL = 6
};

struct DownloadContent {
    quint8 dataFormatIdentifier=-1;
    quint8 addressIdentifier=-1;
    QByteArray memAddress;
    QByteArray memSize;
    QByteArray data;
    QString fileName;
};

struct DIDData {
      quint16 id;
      QByteArray data;
};

struct DiagnoseScriptPara
{
    bool isTask;
    QVariant result;
    int response;
    DiagnoseScriptPara() : isTask(false), result(), response(0) {}
    DiagnoseScriptPara(bool task, const QVariant& res, int resp)
        : isTask(task), result(res), response(resp) {}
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
    void startDiagnose(int protocol,const QString &namestr,int option,DiagnoseScriptPara &scriptPara,const QString pythonScriptData="");
    void setServiceState(ServiceState s);

    //获取最终发送的数据
    QByteArray getTxData(const QByteArray &scriptServiceData=QByteArray())const;

    //0xfd
    int parseFileToDownloadInfo(const QString &fileName,QList<PDownloadContent>& ret);
    VKeyGenResultEx getKeyByDLL(const QByteArray& seed,QByteArray& key);
    void updateUserData(bool isRequestSeed,QByteArray key=QByteArray());

    // 诊断时间参数，标记发送诊断请求的时间
    uint64_t m_maxSendRequestTime=1000;

    //basic
    QString Name;
    ItemKind kind;
    bool isExpand;

    //item
    int serviceId;
    bool isFunctionalRequest;//0:physical,1:function
    int internalRequestId; //本诊断服务使用的id
    int intermalResponseId;//本诊断服务使用的id
    bool enableNad7f=false;

    //最终发送的数据由id，serviceData，userDefineData拼接而成。
    QByteArray serviceData; // fd中占两字节第一字节存储dataforamt，第二字节存储addressFromat
    QByteArray userDefineData; // fd中存储MemoryAddress

    //某些页面额外的数据
    QByteArray userDefineData2; // fd中存储MemorySize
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
    QByteArray m_memoryAccess;
    QList<DownloadContent> *p_downloadContentList=nullptr;
    //fb数据
    QList<DIDData> m_didList;
    void assertRet(int retVal);

    /// @date: 2025.07.02 change by mahg
    /// @brief:添加用于与界面交互诊断结果的接收到的数据
    QByteArray receivedDiagData;//接收到的诊断数据
    std::function<void(const QByteArray& data)> recvDataCallBack=nullptr;
    void setRecvDiagData(const QByteArray& data);
    QList<ModelItem*> getServiceInGroup();
    QList<ModelItem*> getAllServiceGroup();

public:
    bool getDiagnosticServicePath(QString &servicePath);
    bool getDiagnosticServicePath(QString &servicePath) const;

};
#endif // SERVICEINFO_H
