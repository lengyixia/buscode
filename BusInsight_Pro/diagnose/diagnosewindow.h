#ifndef DIAGNOSEWINDOW_H
#define DIAGNOSEWINDOW_H

#include <QWidget>
#include<QTimer>
#include "servicegroupmodel.h"
#include "udstracemodel.h"
#include "xmodule.h"
#include "prot_iso13400.h"
#include "dydoip.h"
#include <QMutex>
#include <QWaitCondition>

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

namespace Ui {
class DiagnoseWindow;
}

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
    TestPresentSetting presentSetting;

    ModelItem* getRootItem()const{return model->getRootItem();}
    bool getneededInfo(QString& name,int&,int&);
public slots:
//发送诊断数据并等待回复
    void sendCycServiceDiagnoseCmd();
    void showDiagnoseData(const QString &dateTime,const QByteArray& data,bool isResponse,int ret);
    int sendDoipData(const QByteArray& data);
    void runInThread(ModelItem* modelItem);
    void stopGrpService();
    bool getIsDignosing()const;
    ModelItem* getCurrRunItem()const;

    bool sendSeedCakKey32(const tagCalSeedInfo& seed,tagCalKeyResult& key);

signals:
    void showDiagnoseError(const QString& error);
    void flushGrpSerice();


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

    void on_autoDetect_clicked();

    void on_manuset_clicked();

    void on_multicast_clicked();

    void on_port_editingFinished();

    void on_muip1_editingFinished();

    void on_muip2_editingFinished();

    void on_muip3_editingFinished();

    void on_muip4_editingFinished();

    void on_tcpip1_editingFinished();

    void on_tcpip2_editingFinished();

    void on_tcpip3_editingFinished();

    void on_tcpip4_editingFinished();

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

    void on_pbRefreshBtn_clicked();

    void on_spinBox_textChanged(const QString &arg1);

    void on_spinBox_2_textChanged(const QString &arg1);

    void on_pbReqVehicleId_clicked();

    void updateDoippage();
    void doipEntityRoutineActivationChanged(bool b);

    void on_connectDirect_clicked();

    void on_multicast_toggled(bool checked);

    void recvDoipData(AckNolegeType msg);

    void on_rbFunctionalRequest0x3E_Cyclic_toggled(bool checked);

    void on_spinBox_3_valueChanged(int arg1);

    void on_cmbSubFunction0x3E_Cyclic_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x3E_Cyclic_toggled(bool checked);

    void on_pushButton_clicked();

    void buildSharedComm();
    bool readShmKey(tagCalKeyResult& key);

private:
    Ui::DiagnoseWindow *ui;
    int canNum;
    int linNum;
    QTimer m_cyclicServiceTimer;
    int serviceGroupNumber=2;
    ServiceGroupModel* model=nullptr;
    UdsTraceModel* traceModel=nullptr;
    QMap<int,QString> protocolLayerMap;
    DoIPClient* m_doip=nullptr;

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
    bool isDiagnosing=false;

    void * pSendSeedBuffer=nullptr;
    HANDLE seedMap=nullptr;
    Instance* ins;
};

#endif // DIAGNOSEWINDOW_H
