#ifndef DIAGNOSEWINDOW_H
#define DIAGNOSEWINDOW_H

#include <QWidget>
#include<QTimer>
#include "servicegroupmodel.h"
#include "udstracemodel.h"
#include "xmodule.h"
#include <QMutex>
#include <QWaitCondition>
#include "dydoip.h"
#include <QStringList>
#include <QMap>
#include <QTimer>
#include "wizbus_message.h"
#include "appsingleton.h"
#include "projectobject.h"
#include "conversion.h"

struct BasicSetting{
    int protocol=0;
    int chanel=0;
    int udsprotocol=0;
};

struct DocanSetting{
    QString requestId="0x0";
    QString responseId="0x0";

    bool canFdEnable=false;
    int canfdDlc=0;
    bool brsEnable=false;

    bool enableReqExtId=false;
    QString reqExtId="0x0";

    bool enableFramePading=false;
    QString framePading="0x0";

    bool enableRespExtId=false;
    QString respExtId="0x0";

    bool enableFCPading=false;
    QString FCPading="0x0";

    int blockSize=0;
    int stMin=0;

};

struct DoLinSetting{
    bool ismaster=true;
    int P2Time=0;

    bool enablePading=false;
    QString pading="0x0";

    int stMin=0;
    QString nad="0x0";

};

struct DoIpSetting{
    int ecuAddrType=0;
    int unicastPort=13400;
    int unicastIp=0xC0A80101;
    int directConnectIp=0x0;


    int sourceAddress=0;
    int targetAddress=0;
    QString detectUdpIp;
    int detectUdpPort;
    QString directIpv6;
    int directPort;

};
struct DyDoipSetting{
    //请求车辆信息
    int ecuAddrType=1;
    QString unicastIp="192.168.1.1";
    QString unicastIpv6="0";
    QString broadcastIp="255.255.255.255";
    QString multiIp="224.0.0.0";
    QStringList muliIpv6={"ff00",""};
    int unicastPort=13400;
    bool isfindVecIpv4=true;

    //tcp直连
    QString sourceAddress="0x0";
    QString targetAddress="0x0";
    bool isIpv4=true;
    QString directIpv4="0.0.0.0";
    QString directIpv6="0";
    int directPort=13400;
    bool isDirectConnect=false;
    int activeType=0x00;

    //
    bool enaVecInfo=false;
};

struct TestPresentSetting{
    bool testPresentEnable=false;
    bool isFunctionAddr=false;
    int  interval=4000;
    int  subFunction=0;
    bool isPositive=false;
};

struct tagCalSeedInfo
{
    uint32_t iSeedArrSize;
    uint8_t seed[64];
    uint32_t iSecurityLevel;
    char ipVariant[128];
    char dllPath[512];
};

struct tagCalKeyResult
{
    VKeyGenResultEx calRet;
    uint32_t realkeySize;
    uint8_t key[64];
};

enum IpVersion {
    IPv4,
    IPv6,
    Invalid
};

struct DgDoIpData{
    DgDoIpData(const DoIpRawData& raw):srcIp(QString(raw.srcIp)),destIp(QString(raw.destIp)),
        rawData(QByteArray(raw.rawData,raw.rawDataLen)),
        port(raw.port),isTx(raw.isTx),isTcp(raw.isTcp){
        time.stamp.time_t=raw.time/1000000;
        time.stamp.millisecond=raw.time%1000000/1000;
        time.stamp.microsecond=raw.time%1000000%1000;
        absoluteTime=impl.calAbsoluteTime(raw.time);
        QString ipAddress=srcIp.isEmpty()?destIp:srcIp;
        relativeTime=impl.calRelativeTime(ipAddress,absoluteTime);
    }
    QString srcIp;
    QString destIp;
    QByteArray rawData;
    wizbus::TIMESTAMP time; //us时间戳
    qint64 absoluteTime;
    qint64 relativeTime;
    short port;
    bool isTx;
    bool isTcp;
};

typedef std::shared_ptr<DgDoIpData> PDgDoIpData;

namespace Ui {
class DiagnoseWindow;
}

class CddData;

class DiagnoseWindow : public QWidget
{
    Q_OBJECT

public:

    explicit DiagnoseWindow(const QString& titile,int canm,int linm,QWidget *parent = nullptr);

    //读取项目时根据配置文件创建
    DiagnoseWindow(const WizbusPorject::PAttriArray& config,QWidget *parent = nullptr);
    ~DiagnoseWindow();

    void setCanNum(int num);
    void setLinNum(int num);

    QString  windowName;
    BasicSetting basicSetting;
    DocanSetting docanSetting;
    DoLinSetting dolinSetting;
    DoIpSetting doipSetting;
    DyDoipSetting dydoipSetting;
    TestPresentSetting presentSetting;

    ModelItem* getRootItem()const{return model->getRootItem();}
    bool getneededInfo(QString& name,int&,int&);
    Instance getInstance()const;
    bool isDiagnosing=false;
    bool m_enableNad7f=false;
public slots:
//发送诊断数据并等待回复
    void sendCycServiceDiagnoseCmd();
    void showDiagnoseData(const QString &dateTime,const QString &serviceName,const QByteArray& data,bool isResponse,int ret,const QString& retString);
    void callPythonScript(const QString &dateTime, const QByteArray &requestData,const QByteArray &data,bool isResponse,int ret,const QString &serviceName,QVariant *result);
    void showKeyValueCalculationFailurePromptBox(int retValue);
    void showKeyOrDllErrorDialog();
    void showKeyOrDllLoadErrorDialog();
    void runInThread(ModelItem* modelItem);
    void stopGrpService();
    bool getIsDignosing()const;
    ModelItem* getCurrRunItem()const;

    bool sendSeedCakKey32(const tagCalSeedInfo& seed,tagCalKeyResult& key);
    void diagnosticMessageBox(const QString &title,const QString &text);
    void onStartUdsService(const QString &serviceName,int &result);
    void onStartUdsServiceGroup(const QString &groupName,int &result);

signals:
    void showDiagnoseError(const QString& error);
    void flushGrpSerice();
    void recvDoIpData(PDgDoIpData);
    void notifyCustomCheckBoxStateChanged(bool state);


private slots:

    void on_protocalBox_currentIndexChanged(int index);

    void on_applySettings_clicked();

    void on_udsServiceManageTreeView_doubleClicked(const QModelIndex &index);

    void on_udsServiceManageTreeView_clicked(const QModelIndex &index);

    void on_leTxReqId_editingFinished();

    void on_leRxId_editingFinished();

    void on_CanfdDiagSetting_toggled(bool arg1);

    void on_canfdDLC_currentIndexChanged(int index);

    void on_enableCanfdBrs_toggled(bool checked);

    void on_ckIsTxExtIdIncluded_toggled(bool checked);

    void on_leTxExtId_editingFinished();

    void on_ckIsTxFramePadding_toggled(bool checked);

    void on_leTxPaddingValue_editingFinished();

    void on_ckIsRxExtIdIncluded_toggled(bool checked);

    void on_leRxExtId_editingFinished();

    void on_ckIsTxFcPadding_toggled(bool checked);

    void on_leTxFcPaddingValue_editingFinished();

    void on_master_toggled(bool checked);

    void on_padding2_toggled(bool checked);

    void on_padding_editingFinished();

    void on_nad_editingFinished();

    void on_udsServiceManageTreeView_customContextMenuRequested(const QPoint &pos);

    void on_udsTraceTblView_customContextMenuRequested(const QPoint &pos);

    void on_gbTestPresentCyclic_toggled(bool arg1);

    void on_pushButton_startCyclicService_clicked(bool checked);

    void on_udsServiceManageTreeView_collapsed(const QModelIndex &index);

    void on_udsServiceManageTreeView_expanded(const QModelIndex &index);

    void expandTreeView();

    void requestDiagnose();

    void on_linp2time_textChanged(const QString &arg1);

    void on_linstmin_textChanged(const QString &arg1);

    void on_blocSize_textChanged(const QString &arg1);

    void on_Stmminvalue_textChanged(const QString &arg1);

    void on_rbFunctionalRequest0x3E_Cyclic_toggled(bool checked);

    void on_spinBox_3_valueChanged(int arg1);

    void on_cmbSubFunction0x3E_Cyclic_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x3E_Cyclic_toggled(bool checked);

    void on_pushButton_clicked();

    void on_pb_requestVid_clicked();

    void on_le_ReqIp1_editingFinished();

    void on_le_ReqIp2_editingFinished();

    void on_le_ReqIp3_editingFinished();

    void on_le_ReqIp4_editingFinished();

    void on_rb_useVehicleInfo_toggled(bool checked);

    void on_rb_BroadCast_toggled(bool checked);

    void on_rb_UniCast_toggled(bool checked);

    void on_rb_MultiCast_toggled(bool checked);

    void on_rb_DirectTcpConn_toggled(bool checked);

    void on_radioButton_15_toggled(bool checked);

    void on_radioButton_16_toggled(bool checked);

    void on_lineEdit_editingFinished();

    void on_le_Ipv41_editingFinished();

    void on_le_Ipv42_editingFinished();

    void on_le_Ipv43_editingFinished();

    void on_le_Ipv44_editingFinished();

    void on_rootSstackWidget_currentChanged(int index);

    void on_cb_VehicleInfo_currentIndexChanged(const QString &arg1);

    void on_le_Ipv6_editingFinished();
    
    void on_le_Port_editingFinished();

    void on_rb_FindVecIpv4_toggled(bool checked);

    void on_rb_findVecIpv6_toggled(bool checked);

    void on_lineEditSingleCastIpv6_editingFinished();

    void on_lineEditIpv6MultiCast2_editingFinished();

    void on_le_ReqIp2_4_editingFinished();

    void on_le_ReqIp3_4_editingFinished();

    void on_le_ReqIp4_4_editingFinished();

    void on_le_ReqIp1_5_editingFinished();

    void on_le_ReqIp2_5_editingFinished();

    void on_le_ReqIp3_5_editingFinished();

    void on_cb_activeType_currentIndexChanged(int index);

    void on_cb_multicastip1_currentIndexChanged(const QString &arg1);

    void on_groupBox_8_toggled(bool arg1);

    void on_cb_Ipv6Multi_currentIndexChanged(const QString &arg1);

    void on_sourceAddess_editingFinished();

    void on_targetAddess_editingFinished();

    void updateVehicleInfo(tagVehicleInfo info);


    void on_pushButtonLoadCdd_clicked();

    void on_pushButtonSave_clicked();

    void on_pushButtonRefreshCan_clicked();

    void on_pushButtonRefreshLin_clicked();

private:
    Ui::DiagnoseWindow *ui;
    int canNum;
    int linNum;
    QTimer m_cyclicServiceTimer;
    int serviceGroupNumber=2;
    ServiceGroupModel* model=nullptr;
    UdsTraceModel* traceModel=nullptr;
    QMap<int,QString> protocolLayerMap;
//    DoIPClient* m_doip=nullptr;

    QString getIp()const;
    QString getDirectConnectIp()const;
    /// @date: 2024.08.19 change by mahg
    /// @brief:添加，解决当正在显示一个item的信息时删除这个item，右边的信息不更新，
    /// 此时编辑右边信息会导致崩溃问题。
    void showItemInfo(ModelItem *item);
    void runServiceGroup(ModelItem* modelItem);
    ModelItem* currentShowitem=nullptr;
    ModelItem* currentRunitem=nullptr;
    QThread* thread=nullptr;
    QWaitCondition diagcondition;
    QMutex mutex;

    void * pSendSeedBuffer=nullptr;
    HANDLE seedMap=nullptr;
    Instance doipInstance;

    void updateReqIpAddress();
    void updateVehicleInfo();
    void initCmbActiveType();
    void initCmbIpv6Multi();
    bool checkV4(QString s);
    bool checkV6(QString s);
    IpVersion checkIpv4(const char* ipAddress);
    QStringList udpWorkAddress;
    QStringList udpWorkAddress_multi;
    QStringList udpWorkAddress_broadcast;
    QStringList tcpDirectAddressIpv4;
    QMap<QByteArray,VehicleInfo> activeVehicleInfoMap;
    QTimer timer;

    void vehicleInfoCb(const tagVehicleInfo *info);
    QString getCalculateSeedErrorString(int ret);
    ModelItem * getNextExecDiagnose(ModelItem *pModelItem,const QList<ModelItem*>& modelList);
    ModelItem *getModelItemByName(const QString &modelName,const QList<ModelItem*>& modelList);
    static int windowNumbers;
    CddData *m_cddData{nullptr};


};

#endif // DIAGNOSEWINDOW_H
