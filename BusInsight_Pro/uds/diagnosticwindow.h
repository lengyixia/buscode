#ifndef DIAGNOSTICWINDOW_H
#define DIAGNOSTICWINDOW_H

#include "diagnosticsettingdialog.h"
#include "udsserviceobject.h"
#include "serviceinfo.h"
#include "prot_iso15765.h"
#include "prot_iso13400.h"
#include "mainwindow.h"
//#include "iproject.h"
#include "isotpsetting.h"
#include "udstracemodel.h"
#include "prot_tplayer.h"
#include "udsclient.h"
#include "utils.h"
//#include "logwriter.h"
#include "writer.h"
#include "stringdata.h"
#include "notifier.h"

#include "servicemodel.h"
#include "wizbus_types.h"

#include <QModelIndex>
#include <QHash>
#include <QDialog>


class QMenu;
class IProject;
class CddMenuModel;
class ServiceData;

namespace Ui {
class DiagnosticWindow;
}

class UdsServiceObject;
class UdsTraceModel;
class QLineEdit;
class UDSTPLayerBase;
class UDSClient;
class IniNode;
class IProject;
class SimulationView;
class UdsAddServiceMenu;
class ISO15765Settings;
class UdsTesterPresentCyclic;
class LicenseManagement;
class CddData;


//诊断功能对话框
class DiagnosticWindow : public QWidget//QMainWindow
{
    Q_OBJECT
public:
    explicit DiagnosticWindow(QString name, /*IniNode &sectionConfig, *//*IProject *p, int bus*/int canNum,int linNum, QWidget *parent = nullptr, UDSTPType type = UDSOverCan);
    ~DiagnosticWindow();
    void fillConfig();
    void feedbackConfig(int idx, int seqNumber);

    UdsServiceObject* getServiceObjectByName(const QString& serviceName) { return m_model->getServiceObjectByName(serviceName); }
    UDSClient* getUdsClient() { return m_udsClient; }
    void diagSettingIsotp();
    void fillServiceData(ServiceObject *service);
    void play();
    enum ServiceListState {
        RUNNING,
        STOPPED
    };
    QString m_name;
    void updatedata(wb_uint8_t *datalen,wb_uint16_t dll);
    void updateLINdata(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen);

    QByteArray m_rrdata;
    QByteArray m_lindata;
    void passdata(m_reqandresID &mreqres);
    QString qid;
    QString pid;
    void updateServiceInfo();
    void updateCustomizeddata(QString displayData);
    int m_cannums = 0;
    int m_linnums = 0;
    QString m_busname = "CAN-1";
    ServiceModel *m_model; //显示custom group 的model

    ServiceTreeItem *m_curGroupItem = nullptr;
public slots:
    void newdiagnoseservice();
    void on_pbLaunchService0xFF_clicked();

    void updatebusname(QString &m_busName);
    void showDatalenError();

    void feedbackUdsConfig(QList<ServiceTreeItem *> &pGroupItemList,GroupServiceObject * &groupService,quint8 serviceId,quint32 requestId,quint32 responseId,QByteArray rawData);

    void addNewServiceGroupItem(QString groupName = "Diagnostic Task", quint32 interval = 0);
    void insertNewServiceGroupItem(QString groupName = "Diagnostic Task", quint32 interval = 0);
    void addNewDisplayGroupItem(QString groupName = "+ New Task", quint32 interval = 0);
    void addServiceToGroup(ServiceData &serviceData, int row);

private slots:
    void handleServiceAdded(int row);
    void handleNewDataInTraceTblView();
    void doipEntityRoutineActivationChanged(bool);
    void cddFileIsLoaded(bool state);
    void addNewServiceGroup(bool toggled);
    void handleServiceIsAble();
    void unloadCdd();

signals:
    void readDTCInformationDTCBytesHighCurrentIndexChanged(int index);
    void readDTCInformationDTCBytesMediumCurrentIndexChanged(int index);
    void readDTCInformationDTCBytesLowCurrentIndexChanged(int index);
    void sigSendRequestVehicleId();
    void sigCloseDoiPConnection();
    void intervalChanged(int delay);
    void m_play();
//    void updaterecdata();
    void passid(m_reqandresID &mreqres);
    void passRecdata(QByteArray mdata);
    void transtptype(UDSTPType m_tplayerType);

    void showdatalen();

private slots:
    void removeAllServices(bool toggled);
    void removeService(bool toggled);
//    void updateAllSerivesInfo();
//    void updateServiceInfo();

    // new start
    void on_rbMenuStandard_toggled(bool checked);

    void on_rbMenuCdd_toggled(bool checked);

    void showUdsSettingDialog();

    void on_diagsession_clicked();

    void launchAllServices();
    // QWidget interface

    // new end
    // void checkLicenseForDoIPDialog();

    void updateDoIPSettings();

//    void handleSMgrTreeViewCustomContextMenu(const QPoint &point);

//左侧树装结构点击
    void on_udsServiceManageTreeView_pressed(const QModelIndex &index);

    //void on_leTxReqId_editingFinished();

    //void on_leRxId_editingFinished();

    //void on_pb_UserJobsSave_clicked();

    void on_pb_AddDataIdentifier_RDByIdentifier_clicked();

    void on_pb_DeleteIdentifier_clicked();

    //void on_pbTPLayerAdvSettingShow_clicked(bool checked);

    void on_leDelay0xFE_editingFinished();

    void handleServiceNameChanged();

    void handleSuppressPosResChanged(bool);

    void on_cmbAccessType0x27_currentIndexChanged(int index);

    void on_cmbControlType0x28_currentIndexChanged(int index);

    void on_cbNormalComm0x28_toggled(bool checked);

    void on_cbNetworkManagement0x28_toggled(bool checked);

    void on_rbAllNetworks0x28_toggled(bool checked);

    void on_rbSpecificNetwork0x28_toggled(bool checked);

    void on_cbSpecificNetwork0x28_currentIndexChanged(int index);

    void on_rbThisNetwork0x28_toggled(bool checked);

    void on_leSeedAndKey0x27_editingFinished();

    void on_leMemorySize0x23_editingFinished();

    void on_cmbMemoryAddrLength0x23_currentIndexChanged(int index);

    void on_cmbMemorySizeLength0x23_currentIndexChanged(int index);

    void on_cmbStartMemoryAddress0x23_currentTextChanged(const QString &arg1);

    void on_leDataIdentifier0x24_editingFinished();

    void on_cmbTransmissionMode0x2A_currentIndexChanged(int index);

    void on_pbAddPeriodicIdentifier0x2A_clicked();

    void on_pbDelPeriodicIdentifier0x2A_clicked();

    void on_tblPeriodicIdentifier0x2A_cellChanged(int row, int column);

    void on_leDataIdentifier0x2E_editingFinished();

    void on_leDataRecord0x2E_editingFinished();

    void on_cmbPreDefinedClearType0x14_currentIndexChanged(int index);

    void on_leCustomDTCGroup0x14_editingFinished();

    void on_rbPreDefinedClear0x14_toggled(bool checked);

    void on_pteRawData0x34_textChanged();

    void on_pteRawData0x35_textChanged();

    void on_pteRawData0x36_textChanged();

    void on_pteRawData0x37_textChanged();

    void on_pteRawData0x3D_textChanged();

    void on_pteRawData0x83_textChanged();

    void on_pteRawData0x84_textChanged();

    void on_pteRawData0x86_textChanged();

    void on_pteRawData0x87_textChanged();

    void on_cmbSubFunction0x3E_currentIndexChanged(int index);

    void on_leRoutineIdentifier0x31_editingFinished();

    void on_cmbRoutineControlType0x31_currentIndexChanged(int index);

    void on_pteRawData0x31_textChanged();

    void on_ckDataIdentifier0x2F_toggled(bool checked);

    void on_cmbIoControlParameter0x2F_currentIndexChanged(int index);

    void on_leDataIdentifier0x2F_editingFinished();

    void on_pteControlState0x2F_textChanged();

    void on_ckControlMaskBits0x2F_toggled(bool checked);

    void on_pteControlEnableMask0x2F_textChanged();

    void on_cmbDefineByIdentifier0x2C_currentIndexChanged(int index);

    void on_cmbDidNumberUpper0x2C_currentIndexChanged(int index);

    void on_cmbDidNumberLower0x2C_currentIndexChanged(int index);

    void on_pteDataRecords0x2C_textChanged();

    void on_cmbSubFunction0x19_currentIndexChanged(int index);

    void on_cmbDTCStatusMask0x19_currentIndexChanged(int index);

    void on_cmbDTCSnapShotRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCStoredDataRecordNumber0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesHighExtDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCExtendedDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesLowExtDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesMediumExtDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCSeverityMask0x19_currentIndexChanged(int index);

    void on_cmbMemorySelection0x17_0x19_currentIndexChanged(int index);

    void on_cmbFunctionalGroupIdentifier0x42_0x19_currentIndexChanged(int index);

    void on_cmbDTCSettingType0x85_currentIndexChanged(int index);

    void on_cmbDiagSession0x10_currentIndexChanged(int index);

    void on_cmbResetType0x11_currentIndexChanged(int index);

    void on_pteRawData0xFF_textChanged();

    void on_pbLoadDIDFromCsv_clicked();

    void on_pbReadDIDDeleteAll_clicked();

    void on_pbAddDataIdentifier0xFB_clicked();

    void on_pbDeleteIdentifier0xFB_clicked();

    void on_pbDeleteAllIdentifiers0xFB_clicked();

    void on_pbExportToCsv0x22_clicked();

    void on_pbLoadDIDFromCsv0xFB_clicked();

    void on_pbLoadAlgrthmScript0xFC_clicked();

    void on_leDataRecord0xFC_editingFinished();

    void on_leKey0xFC_editingFinished();

    void on_cmbDataFormatIdentifier0xFD_currentIndexChanged(int index);

    void on_cmbAddressAndLengthFormatIdentifier0xFD_currentIndexChanged(int index);

    void on_leMemoryAddress0xFD_editingFinished();

    void on_leMemorySize0xFD_editingFinished();

    void on_pbLoadFirmware0xFD_clicked();

    void on_cmbLoadKeyBy0xFC_currentIndexChanged(int index);

    void on_leBinFileFullName0xFD_editingFinished();

    void on_leScriptFileName0xFC_editingFinished();

    void on_leGroupServicesDelay_editingFinished();


    void on_udsServiceManageTreeView_doubleClicked(const QModelIndex &index);

protected:

private:
    // new start
    void initUi();
    void initServiceListTreeView();
    void initToobars();
    void initTraceView();
    void stdMenuDoubleClicked(const QModelIndex &index);
    void cddMenuDoubleClicked(const QModelIndex &index);

    void initDiagnosticSettingDialog();

    void createUdsTraceContexMenu();
    void handleUdsTraceTblViewCustomContextMenu(const QPoint &point);
    void updateTransportLayer(int i);
    void setGroupControlEnabled(bool enabled);
    Ui::DiagnosticWindow *ui;
    DiagnosticSettingDialog *m_settingDialog = nullptr;
    QMenu *m_serviceContexMenu;
    IProject *m_pro = nullptr;

    int taskNum = 1;

    // new end
    void fillDoIPSettings();
    void feedbackDoIPConfig();
    void initIPv4Interfaces();
    void initCanConnection();
    void initSecurityAccessFunctionBlock();
    void initReadDIDService();
    void initWriteDIDService();
    void initComboxSubFunctions();
    bool isPreDefinedGrouptOfDtc(const QByteArray &groupOfDtc);
    void handleSecurityAccessLoadKeyAction();
    void handleRequestIdEditingFinished();
    void handleResponseIdEditingFinished();
    void initControlDTCSettingComboBox();
    //void initSecurityAccessLineEditButton();
    void initRequestIdConnections();
    void initResponseIdConnections();
    void initLaunchServiceConnections();
    void initReadDTCInformationDTCStatusMaskBitsConnections();
    void initReadDTCInformationDTCBytesConnections();
    void initComboxValuesInReadDTCInformation();
    void initDTCStatusMaskConnections();
    void initWidgetContainers();
    void initSuppressPosResConnections();
    void initTestPresentWidgetSettings();
    void initHexInputWidgetsValidator();
    void initWidgetIndexTable();
    bool ScanIsotpSetting();
    void configureISOTPSetting();
    void configureReceiveData(int chn);
    void configureTransmitData(int chn);
    void receiveMessageConfiguration(int chn);
    void flowControlMessageConfiguration(int chn);
    void getISOTPSettings();
    void handleCurClickedServiceAction();
    void handleAllServicesSent();
    void handleLaunchService();
    void handleDTCBytesSnapShotRecordNumberChanged();
    void handleReadDTCInformationDTCBytesSnapShotRecordChanged();
    void handleReadDTCInformationDTCBytesExtDataRecordChanged();
    void handleReadDTCInformationSpecificBits(int index, bool checked);
    void handleReadDTCInformationMaskBits(int index, bool checked);
    void handleReadDTCInformationStatusMaskComboxChanged(int index);
    void updateRawDataDisplay(UdsServiceObject *service);
    void handleDTCSeverityMaskToggled(int index, bool checked);
    quint8 getSeverityMaskByIndex(int index);
    void getAndSaveServiceDataFromWidget(UdsServiceObject *service);
    void feedbackIsotpConfig();

    void feedbackGeneralSetting();

    void fillGeneralSetting(QString fileName, int interfaceIndex);
    void feedbackCfgConfig();
    void fillCfgSetting();
    void feedbackTesterPresentConfig();
    quint32 getLineEditValue(bool &ok, QLineEdit *le, quint32 min, quint32 max, int format = 16);
    QString convertByteArrayToQString(QByteArray &ba, quint8 len, int format = 16);
    void traceTblContextCopy();
    void fillISO15765Settings();
    void fillTesterPresentSettings();
    void enableServiceNameEditFunction();
//    void createUdsTraceContexMenu();
    void fillPteRawDataDisplay(UdsServiceObject *service);
    void handleDTCBytesChanged();
    bool isValidInput(quint32 low, quint32 up, quint32 input, int decimal = 10);
    void updateReadDataByIdentifierTableWidgetIndex();
    void updatePeriodicIdentifierTableWidgetIndexColumn();
    void updateReadDIDTableblViewIndex();
    void handleReadDataIdentifierModelDataChanged();
    void updateReadDIDModelData(const QList<DIDInfo> &list);
    bool messageBoxInfoDevIsConnected();
    void collectDataToStrData(QtCSV::StringData &data);
    void updateWriteDataByIdentifiersFuncBlockTableView();
    void updateWriteDataByIdentifiersFuncBlockModel();
    void updateWriteDataByIdentifiersFuncBlockTableViewIndex();
    void handleSecurityAccessFuncBlockAccessTypeChanged(int index);
    void setSecurityAccessScriptLoadStatus(int ret);
    void initPhyscialRequestAndFunctionalRequestRadioBox();
    void handleRequestTypeChanged(bool checked);
    void fillCommonWidgets(UdsServiceObject *service);
    void handReadDataIdentifiersResponse(const UdsLogFormat &response);
    void addCddServiceInfo(CddMenuModel *model);
    void createCddServiceData(QString itemText, ServiceData &cddServiceData);
    void createStdServiceData(QString itemText, ServiceData &stdServiceData);
    UdsServiceObject *getCurrentUdsService();
    void handleInsertServiceAction(QModelIndex index, QAction *action);
    void handleUdsServiceTreeViewCustomContextMenu(const QPoint &point);
    void updateServiceId(ServiceObject *service);
    void loadPreviousIsotpProject();
    void loadPreviousDoipProject();

    UdsAddServiceMenu *m_addServiceMenu;

    LicenseManagement * m_licenser;

    quint32 m_requestId = 0;
    quint32 m_responseId = 0;
    quint32 m_functionId = 0;
    quint32 m_rxFCId = 0;
    quint32 m_txFCId = 0;
    quint8 m_currentChannel = 0;    

//    IniNode &m_sectionConfig;
//    IniNode &m_doipOldConfigNode;
    ServiceListState m_serviceListState;

    UdsTesterPresentCyclic *m_testerPresentSettings = nullptr;

    //IProject *m_pro;
    QString m_windowTitle;

    ISO15765Settings *m_isotpSettings = nullptr;
    class ISO15765 *m_iso15765 = nullptr;

    UDSTPLayerBase *m_tplayer = nullptr;

    UDSClient *m_udsClient = nullptr;

    DoIPClient *m_doip = nullptr;
    DoLIN *m_dolin = nullptr;
    /// @date: 2023.05.31 change by mahg
    /// @brief:Not used
//    UdsServiceObject *m_preService = nullptr;
    ServiceObject *m_curService = nullptr;
    ServiceTreeItem *m_curItem = nullptr;
    QModelIndex m_curModelIndex;

    GroupServiceObject * m_currentServiceGroup = nullptr;
    QAction *cfgWindow;
    QAction *loadCddWindow;

    QMenu *m_udsTraceContexMenu;
    QAction *m_udsTraceClearAction;
    QAction *m_udsTraceCopyAction;
    QAction *m_udsTraceLogAction;

    QAction *m_securityAccessLoadKeyAction;

    QStandardItemModel *m_readDIDModel;
    QStandardItemModel *m_writeDIDFBModel;
    QHash<ServiceType, int> m_udsWidgetTable;

    bool m_devIsConnected;

    UDSTPType m_tplayerType;


    UdsTraceModel *m_udsTraceModel;
    QAction *m_deleteGroupAction;
    QAction *m_newGroupAction;
    QAction *m_clear;
    QAction *m_remove;
    QMenu *m_addMenu;

    CddData *m_cddData;
    quint32 lastIsotpReqId;
    QString groupName;

//    QButtonGroup *m_topBtnGroup = nullptr;

protected:
//    void contextMenuEvent(QContextMenuEvent *event);
};

#endif // DIAGNOSTICDIALOG_H

