#ifndef DIAGNOSEWINDOW_H
#define DIAGNOSEWINDOW_H

#include <QWidget>
#include "servicegroupmodel.h"
#include "udstracemodel.h"
#include "xmodule.h"

struct BasicSetting{
    int protocol;
    int chanel;
    int udsprotocol;
    bool enable;
};

struct DocanSetting{
    QString requestId;
    QString responseId;

    bool canFdEnable;
    int canfdDlc;
    bool brsEnable;

    bool enableReqExtId;
    QString reqExtId;

    bool enableFramePading;
    QString framePading;

    bool enableRespExtId;
    QString respExtId;

    bool enableFCPading;
    QString FCPading;

    QString blockSize;
    QString stMin;

};

struct DoLinSetting{
    int serviceType=0;
    QString P2Time;

    bool enablePading;
    QString pading;

    QString stMin;
    QString nad;

};

struct DoIpSetting{
    int ecuAddrType=0;
    int unicastPort=13400;
    int unicastIp;
    int multicastIp;
    int multicastPort;
    int directConnectIp;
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


private:
    Ui::DiagnoseWindow *ui;
    int canNum;
    int linNum;

    ServiceGroupModel* model=nullptr;
    UdsTraceModel* traceModel=nullptr;


};

#endif // DIAGNOSEWINDOW_H
