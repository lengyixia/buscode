#ifndef WEAKUPDIALOG_H
#define WEAKUPDIALOG_H

#include <QDialog>
#include "xtrigger.h"
#include <QDomNode>

class IProject;

class CarConfigDialog;
class QTimer;

namespace Ui {
class CarConfigWindow;
}

class CarConfigWindow : public QDialog
{
    Q_OBJECT

public:
    explicit CarConfigWindow(/*IProject *pro,*/ QWidget *parent = 0);
    ~CarConfigWindow();

private slots:
    void on_pbLoadCarCfg_clicked();

    void on_pbSetupCarCfg_clicked();

    void on_pbStart_clicked();
private:
    Ui::CarConfigWindow *ui;
    IProject *m_pro = nullptr;
    qint32 m_UpdateInterval;

    void updateFrMsgSignal(const QString &frameName, const QList<QString> sigNames, const QList<double> sigPhyValue);
    void addMsg(const QString &msgName);
    void initMsgToSend(const QStringList &msglist);
    void disableCarConfig(const QString &frameName);
    const ASAM::FIBEX::FBSignal* getSignalByName(const QString &frameName, const QString &sigName);
    QList<XFrameData> m_pSendDatas;

    const QString m_usgModeSignalName = "VehModMngtGlbSafe1UsgModSts";
    const QString m_usgModeSignalName_UB = "VehModMngtGlbSafe1_UB";

    CarConfigDialog *m_carConfigDialog = nullptr;
    QTimer *m_timer = nullptr;

    void sendCarConfig();
    quint8 getCCPConfigValue(quint32 ccp);

    const QString carCfgPrmFrameName = "CemBackBoneFr06";
    const QList<QString> carConfigSignals{"VehCfgPrmBlkIDBytePosn1",
                                 "VehCfgPrmCCPBytePosn2",
                                 "VehCfgPrmCCPBytePosn3",
                                 "VehCfgPrmCCPBytePosn4",
                                 "VehCfgPrmCCPBytePosn5",
                                 "VehCfgPrmCCPBytePosn6",
                                 "VehCfgPrmCCPBytePosn7",
                                 "VehCfgPrmCCPBytePosn8",
                                         "VehCfgPrm_UB"};
    const QString carCfgPrmExtFrameName = "CemBackBoneFr23";
    const QList<QString> carConfigExtSignals{"VehCfgPrmExtBlkIDBytePosn1",
                                    "VehCfgPrmExtCCPBytePosn2",
                                    "VehCfgPrmExtCCPBytePosn3",
                                    "VehCfgPrmExtCCPBytePosn4",
                                    "VehCfgPrmExtCCPBytePosn5",
                                    "VehCfgPrmExtCCPBytePosn6",
                                    "VehCfgPrmExtCCPBytePosn7",
                                    "VehCfgPrmExtCCPBytePosn8",
                                            "VehCfgPrmExt_UB"};

    const QString m_profile = "Profile";
    const QString m_dataId = "DataId";
    const QString m_dataIdMode = "DataIdMode";
    const QString m_crcOffset = "CRCOffset";
    const QString m_maxDeltCntrOffset = "MaxDeltaCounterInit";
    const QString m_counterOffset = "CounterOffset";

    ASAM::FIBEX::Fibex *m_pNetwork;
    const ASAM::FIBEX::FBEcu *m_pNode;
    const QString m_nodeName = "CEM";
};

#endif // CARCONFIGWINDOW_H
