#ifndef DIAGNOSEWINDOW_H
#define DIAGNOSEWINDOW_H

#include <QWidget>
#include<QTimer>
#include "servicegroupmodel.h"
#include "udstracemodel.h"
#include "xmodule.h"

struct BasicSetting{
    int protocol=0;
    int chanel=0;
    int udsprotocol=0;
    bool enable=false;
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

    QString blockSize=0;
    QString stMin=0;

};

struct DoLinSetting{
    bool ismaster=true;
    int serviceType=0;
    QString P2Time="0x0";

    bool enablePading=false;
    QString pading="0x0";

    QString stMin="0";
    QString nad="0x0";

};

struct DoIpSetting{
    int ecuAddrType=0;
    int unicastPort=13400;
    int unicastIp=0xC0A80101;
    int multicastIp=0Xc0a80100;
    int multicastPort=13400;
    int directConnectIp=0x0;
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

    ModelItem* getRootItem()const{return model->getRootItem();}
public slots:
//发送诊断数据并等待回复
    bool sendDiagnoseCmd(ModelItem* item);
    void sendServiceDiagnoseCmd(ModelItem* item);
    void sendCycServiceDiagnoseCmd();

signals:
    void showDiagnoseError(const QString& error);
    void showDiagnoseData(const QString &dateTime,const QByteArray& data,bool isResponse,int ret);

private slots:
    void on_DiagSetting_clicked();

    void on_DiagnoseTask_clicked();

    void on_protocalBox_currentIndexChanged(int index);

    void on_pushButton_3_clicked();

    void on_applySettings_clicked();

    void on_udsServiceManageTreeView_doubleClicked(const QModelIndex &index);

    void on_udsServiceManageTreeView_clicked(const QModelIndex &index);


    void on_busChannel_currentIndexChanged(int index);

    void on_DocanEnable_toggled(bool checked);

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

    void on_leTxFcBlockSize_editingFinished();

    void on_leTxFcStMin_editingFinished();

    void on_master_toggled(bool checked);

    void on_servicetype_currentIndexChanged(int index);

    void on_p2time_editingFinished();

    void on_padding2_toggled(bool checked);

    void on_padding_editingFinished();

    void on_stmin_editingFinished();

    void on_nad_editingFinished();

    void on_autoDetect_clicked();

    void on_manuset_clicked();

    void on_multicast_clicked();

    void on_port_editingFinished();

    void on_ip1_editingFinished();

    void on_ip2_editingFinished();

    void on_ip3_editingFinished();

    void on_ip4_editingFinished();

    void on_muip1_editingFinished();

    void on_muip2_editingFinished();

    void on_muip3_editingFinished();

    void on_muip4_editingFinished();

    void on_lineEdit_3_editingFinished();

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

private:
    Ui::DiagnoseWindow *ui;
    int canNum;
    int linNum;
    QTimer m_cyclicServiceTimer;

    int serviceGroupNumber=2;

    ServiceGroupModel* model=nullptr;
    UdsTraceModel* traceModel=nullptr;


};

#endif // DIAGNOSEWINDOW_H
