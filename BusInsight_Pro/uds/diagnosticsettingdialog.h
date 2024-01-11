#ifndef DIAGNOSTICSETTINGDIALOG_H
#define DIAGNOSTICSETTINGDIALOG_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QDialog>
#include "prot_iso13400.h"
#include "prot_iso15765.h"
#include "prot_iso17987.h"
#include "prot_tplayer.h"
#include "qprogressdialog.h"
#include "servicemodel.h"
#include <QSettings>
//#include "iconfig.h"
#include <QTcpSocket>
#include "channel.h"
#include <QAbstractButton>

class SettingsConfig;
class CddData;

namespace Ui {
class DiagnosticSettingDialog;
}

class DiagnosticSettingDialog : public QWidget//QDialog
{
    Q_OBJECT

public:
    explicit DiagnosticSettingDialog(QString name,IProject *pro, ServiceModel *model, QWidget *parent = 0);
    ~DiagnosticSettingDialog();
    QString m_channelName;
    int getBus() { return m_bus; }
    void onUpdateChnList(const QList<Channel> &chnList);
    QList<Channel> m_chnEnList;

    void setIsotpSettings(ISO15765Settings *isotpSettings);

    void setTpLayer(UDSTPLayerBase *tpLayer);

    ISO15765Settings *getIsotpSettings() const;

    DoIPClient *getDoip() const;
    DoLIN *getDolin() const;
//    ConnectDialog *m_connectDialog = nullptr;
    class ISO15765 *getIso15765() const;

    UDSTPLayerBase *getTpLayer() const;

    QString getCddFileName() const;

    QString getCfgFileName() const;

    UdsTesterPresentCyclic *getTesterPresentSettings() const;

    void updateISO15765WidgetSettings();

    void updateOvercan();
    void updateOverLIN();
    void showwarn();
    QString displaydata;

    QString m_truename;
    int m_cannums = 0;
    int m_linnums = 0;
    QProgressDialog *dialog = nullptr;
signals:
    void displayData(QString data);
    void showbox();
    void reqIdAndRespIdChanged();

    void sigSendRequestVehicleId();
    void sigTCPdata();

    void sigTransportLayerChanged(int);

    void unloadCdd();
    void sigshow();
    void passdata(m_reqandresID &mreqres);
    void passbusname(QString &m_busname);
    void servicetypechange(int index);

public slots:
    void canNumchange(int nums);
    void linNumchange(int nums);
    void linInfo();
    void p2timeshow(int index);

private slots:
    void onbustypeIndexChanged(int index);
    void onprotocaltypeIndexChanged(int index);
    void showdata();
    void recedata();
    void callbackrecdata();
    void on_listWidget_currentRowChanged(int currentRow);

    void on_pbISOTPAdvancedSetting_clicked(bool checked);

    void on_pbRefreshBtn_clicked();

    void on_pbLoadUdsCfg_clicked();

    void updateDoIPSettings();

    void doipEntityRoutineActivationChanged(bool isReady);

    void on_pbSaveUdsCfgBtn_clicked();

    void on_cmbNetWorkInterfaces_currentIndexChanged(int index);    

    void on_applybtn_clicked();

    void on_buttonBox_rejected();

    void on_buttonBox_clicked(QAbstractButton *button);

    void on_leTxReqId_editingFinished();

    void on_leRxId_editingFinished();

    void on_leRxFcId_editingFinished();

    void on_leRxFcExtId_editingFinished();

    void on_leTxExtId_editingFinished();

    void on_leStMinValue_editingFinished();

    void on_ckIsTxOnlyIsotpMsgDisplayed_toggled(bool checked);

    void on_ckIsRxFcExtIdIncluded_toggled(bool checked);

    void on_ckIsTxExtIdIncluded_toggled(bool checked);

    void on_ckIsOverwriteRxFcStMin_toggled(bool checked);

    void on_ckIsTxFramePadding_toggled(bool checked);

    void on_leTxPaddingValue_editingFinished();

    void on_leRxIdMask_editingFinished();

    void on_ckIsRxExtIdIncluded_toggled(bool checked);

    void on_leRxExtId_editingFinished();

    void on_leRxExtIdMask_editingFinished();

    void on_ckIsRxOnlyIsotpMsgDisplayed_toggled(bool checked);

    void on_leTxFcId_editingFinished();

    void on_ckIsTxFcExtIdIncluded_toggled(bool checked);

    void on_leTxFcExtId_editingFinished();

    void on_ckIsTxFcPadding_toggled(bool checked);

    void on_leTxFcPaddingValue_editingFinished();

    void on_leTxFcBlockSize_editingFinished();

    void on_leTxFcStMin_editingFinished();

    void on_rbTxFcFsValueCTS_toggled(bool checked);

    void on_rbTxFcFsValueWT_toggled(bool checked);

    void on_protocalBox_currentIndexChanged(int index);

    void on_cmbInterface_currentIndexChanged(int index);

    void on_gbTestPresentCyclic_toggled(bool arg1);

    void on_leTPRInterval_editingFinished();

    void on_ckSuppressPosRes0x3E_Cyclic_toggled(bool checked);

    void on_cmbSubFunction0x3E_Cyclic_currentIndexChanged(const int index);

    void on_rbPhysicalRequest0x3E_Cyclic_toggled(bool checked);

    void on_pbReqVehicleId_clicked();

    void on_pushButton_clicked();

    void on_pbUnLoadCdd_clicked();
    void rdbtclicked(int);
public:
    void loadCddClicked();
    QTcpSocket *m_tcpsocket;
private:
//    IniNode &m_iniNodeSetting;
    const QString m_rootNodeName;
    bool isValidInput(quint32 low, quint32 up, quint32 input, int decimal);

    void initTransportLayer();

    void updateTransportLayerSettigns();

    void updateDiagnosticSettings();

    void initIPv4Interfaces();
    QString getManualIp();
    QString getMulticastIp();
    QString getMultitcpIp();

public:
    int getInterface();

    void initUiDefaultValue();

    void fillTransportLayerConfig();

//    void fillUdsConfig();

    void backupConfig();
    void backupTransportLayer();
    void backupDoIPConfig();
    void backupISOTPConfig();
    void backupUdsConfig();

    void fillISO15765Settings();
    void fillDoIPSettings();
    void fillTesterPresentSettingsWidget();
    void fillGeneralSettings(QString fileName, int interfaceIndex);

    void feedbackUdsConfig();
    void feedbackConfig();


    UDSTPType &tplayerType();

private:
    Ui::DiagnosticSettingDialog *ui;

    UdsTesterPresentCyclic *m_testerPresentSettings = nullptr;

    ISO15765Settings *m_isotpSettings = nullptr;
    DoLIN *m_dolin = nullptr;
    UDSTPLayerBase *m_tpLayer = nullptr;

    DoIPClient *m_doip = nullptr;
    class ISO15765 *m_iso15765 = nullptr;
    IProject *m_pro = nullptr;


    //SettingsConfig *m_config = nullptr;
    QSettings *m_config = nullptr;
    int m_bus = 0;
    UDSTPType m_tplayerType = UDSOverCan;
    ServiceModel *m_model;
    CddData *m_cddData;
    QPoint canfdpos;
    QPoint propos;

    void readRemoteAddressConfig();
    QTimer *m_pTimer;
    QByteArray dl;
};

#endif // DIAGNOSTICSETTINGDIALOG_H
