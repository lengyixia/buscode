#include "deviceconfig.h"
//#include "qscreen.h"
#include "qlineedit.h"
#include "qstandarditemmodel.h"
#include "ui_deviceconfig.h"
//#include "iproject.h"
#include "xcmdframe.h"
#include "utils.h"
#include "tprogressdialog.h"
#include <string.h>
//#include "appglobals.h"
//#include "bittimingdialog.h"
//#include "libqtfibex/inc/FibexFile.h"
//#include "libqtfibex/inc/FBSignal.h"
#include "xcmdframe.h"
//#include "log.h"
//#include "databasemanager.h"
#include "QThread"

#include <QDir>
#include <QFileDialog>
#include <QGroupBox>
#include <QIntValidator>
#include <QDataStream>
#include <QDesktopWidget>
#include <QMessageBox>
#include <QSignalMapper>
#include <QObject>
#include <QtConcurrent/QtConcurrentRun>
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "connobject.h"
#include "wizbus_can.h"
#include "wizbus_lin.h"
#include "wizbus_devsetting.h"
//#include "projectmanager.h"
#include <QPushButton>
#include "wizbus_types.h"
#include <vector>
#include <QStyleFactory>
//#include "projectobject.h"
#include <QtMath>
#include "appmessagebox.h"


extern bool isChinese;
/// @date: 2023.08.30 change by name
/// @brief:


enum {
    RATE_BY_PREDEFINED = 0,
    RATE_BY_CUSTOMIZED
};

enum {
	WGTIDX_BASICINFO = 0,
    WGTIDX_IPSETTINGS,
//    WGTIDX_FILTER,
    WGTIDX_MESSAGES,
//	WGTIDX_INTERFACES,
	WGTIDX_CAN1,
//	WGTIDX_CAN2,
	WGTIDX_LIN1,
//	WGTIDX_LIN2,
//    WGTIDX_FLEXRAY,
//    WGTIDX_ISO15765_2,
//    WGTIDX_OVER_CAN1,
//    WGTIDX_OVER_CAN2,
	WGTIDX_MANAGEMENT,  
	WGTIDX_END
};

#define WGTIDX_BEGIN WGTIDX_BASICINFO

const QStringList DeviceConfig::pageLabel = {
    tr("Device Info"),
    tr("IP Settings"),
//    tr("Filter"),
    tr("Cyclic Message"),
//    tr("Interface"),
    tr("CAN Settings"),
    tr("LIN Settings"),
//    QString(XCD_CONSTANTS::infNames[BUS_CAN1]),
//    QString(XCD_CONSTANTS::infNames[BUS_CAN2]),
//    QString(XCD_CONSTANTS::infNames[BUS_LIN1]),
//	QString(XCD_CONSTANTS::infNames[BUS_LIN2]),
//    QString(XCD_CONSTANTS::infNames[BUS_FLEXRAY1]),
//    "ISO15765-2",
//    "Over CAN1",
//    "Over CAN2",
    tr("Management"),
//    tr("Message Sender")
};

const char *DeviceConfig::type = "type";
const char *DeviceConfig::mode = "mode";
const char *DeviceConfig::freq = "freq";
const char *DeviceConfig::freqraw = "freqraw";

const char *DeviceConfig::version = "version";
const char *DeviceConfig::titleName = isChinese ? "设备设置" : "Device Settings";
const char *DeviceConfig::Interfaces = "Interfaces";

//const char *DeviceConfig::dbcTitle = "Open DBC file";
//const char *DeviceConfig::dbcHint = "Document files (*.dbc);;All files(*.*)";
//const char *DeviceConfig::ldfTitle = "Open LDF file";
//const char *DeviceConfig::ldfHint = "Document files (*.ldf);;All files(*.*)";
//const char *DeviceConfig::dbc = "DBC";
//const char *DeviceConfig::ldf = "LDF";
//const char *DeviceConfig::notConfigured = "Not Configured";


static SYS_CONF_ST g_defaultSysConf = {
	0x0000,
	// protocols
	{0x50, 0x58, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	// CAN
	{
        {0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0,/* BitTiming start *//*{0, 0, 0, 0, 0, 0, 0, 0, 0}*/ /*{0, 0, 0, 0, 0, 0, 0, 0, 0}*/},
        {0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0,/* BitTiming start *//*{0, 0, 0, 0, 0, 0, 0, 0, 0}*/ /*{0, 0, 0, 0, 0, 0, 0, 0, 0}*/},
	},
	// LIN
	{
        {
            0x20, 19200, 1,
            {
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()}
            }
        },
        {
            0x20, 19200, 1,
            {
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()},
                {0, 0, 0, QByteArray()}
            }
        }
	},
    //Ethernet
    {0,0,0,0, CLOSE},
//ISOTP
    {
        {
            /*TX*/
            false, false, false,  0,  0,  0,  false,
            /*RX*/
            0, 0, false, 0,  0, false,  false, false,
            /*flwCtrl*/
            0, 0, false, false, false, 0, 0
        },

        {
            /*TX*/
            false, false, false,  0,  0,  0,  false,
            /*RX*/
            0, 0, false, 0,  0, false,  false, false,
            /*flwCtrl*/
            0, 0, false, false, false, 0, 0
        }
    },
	// PMSG
	{
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()},
        {0, 0, 0, 0, false, QByteArray()}
	},

    //FILTER
    {
        {false, 0, QByteArray()},
        {false, 0, QByteArray()},
        {false, 0, QByteArray()},
        {false, 0, QByteArray()},
        {false, 0, QByteArray()},
        {false, 0, QByteArray()},
        {false, 0, QByteArray()},
        {false, 0, QByteArray()}
    },
    DISABLED,

    // FR CONF
    {
//        0,
//        {
//            0, 0, 0, 0, 0, 0, 0, 0,
//            0, 0, 0, 0, 0, 0, 0, 0,
//            0, 0, 0, 0, 0, 0, 0, 0,
//            {0, 0}
//        },
//        {
//            0, 0, 0, 0, 0, 0, 0, 0,
//            0, 0, 0, 0, 0, 0, 0, 0,
//            0, 0, 0, 0, 0, 0, 0, 0,
//            0, 0, {0, 0}
//        },
    },

    // MAGIC
	0x0000
};

struct FrItemInfo {
    FrItemInfo()
        : rowIndex(0)
        , name()
        , unit()
        , description()
    {}

    FrItemInfo(int r, QString n, QString u, QString d)
        : rowIndex(r)
        , name(n)
        , unit(u)
        , description(d)
    {}

    int rowIndex;
    QString name;
    QString unit;
    QString description;
};

static QMap<quint8, FrItemInfo> g_frClusterItemInfos = QMap<quint8, FrItemInfo>{
    {XCmdFrame::eFrCp_gColdstartAttempts, {0, "gColdstartAttempts", "#", "The maximum number of times that a node in this cluster is permitted to attempt to start the cluster by initiating schedule synchronization."}},
    {XCmdFrame::eFrCp_gdActionPointOffset, {0, "gdActionPointOffset", "MT", "Number of macroticks the action point is offset from the beginning of a static slots or symbol window."}},
    {XCmdFrame::eFrCp_gdCASRxLowMax, {0, "gdCASRxLowMax", "gdBit", ""}},
    {XCmdFrame::eFrCp_gdDynamicSlotIdlePhase, {0, "gdDynamicSlotIdlePhase", "Minislots", "The duration of the dynamic slot idle phase in minislots."}},
    {XCmdFrame::eFrCp_gdMinislot, {0, "gdMinislot", "MT", "The duration of a minislot in macroticks."}},
    {XCmdFrame::eFrCp_gdMinislotActionPointOffset, {0, "gdMinislotActionPointOffset", "MT", "Number of macroticks the minislot action point is offset from the beginning of a minislot."}},
    {XCmdFrame::eFrCp_gdStaticSlot, {0, "gdStaticSlot", "MT", "The duration of a slot in the static segment."}},
    {XCmdFrame::eFrCp_gdSymbolWindow, {0, "gdSymbolWindow", "MT", "The duration of the symbol window."}},
    {XCmdFrame::eFrCp_gdTSSTransmitter, {0, "gdTSSTransmitter", "gdBit", "Number of bits in the Transmission Start Sequence."}},
    {XCmdFrame::eFrCp_gdWakeupSymbolRxIdle, {0, "gdWakeupSymbolRxIdle", "gdBit", "Number of bits used by the node to test the duration of the \"idle\" portion of a received wakeup symbol."}},
    {XCmdFrame::eFrCp_gdWakeupSymbolRxLow, {0, "gdWakeupSymbolRxLow", "gdBit", "Number of bits used by the node to test the LOW portion of a received wakeup symbol."}},
    {XCmdFrame::eFrCp_gdWakeupSymbolRxWindow, {0, "gdWakeupSymbolRxWindow", "gdBit", "Number of bits used by a node to test the overall duration of a received wakeup symbol."}},
    {XCmdFrame::eFrCp_gdWakeupSymbolTxIdle, {0, "gdWakeupSymbolTxIdle", "gdBit", "Number of bits used by the node to transmit the idle phase between two low phases inside a wakeup pattern."}},
    {XCmdFrame::eFrCp_gdWakeupSymbolTxLow, {0, "gdWakeupSymbolTxLow", "gdBit", "Number of bits used by the node to transmit the low phase of a transmitted wakeup symbol."}},
    {XCmdFrame::eFrCp_gListenNoise, {0, "gListenNoise", "#", ""}},
    {XCmdFrame::eFrCp_gMacroPerCycle, {0, "gMacroPerCycle", "#", "The number of macroticks in a communication cycle"}},
    {XCmdFrame::eFrCp_gMaxWithoutClockCorrectionFatal, {0, "gMaxWithoutClockCorrectionFatal", "#", "Threshold used for testing the vClockCorrectionFailed counter."}},
    {XCmdFrame::eFrCp_gMaxWithoutClockCorrectionPassive, {0, "gMaxWithoutClockCorrectionPassive", "#", "Threshold used for testing the vClockCorrectionFailed counter."}},
    {XCmdFrame::eFrCp_gNumberOfMinislots, {0, "gNumberOfMinislots", "#", "Number of minislots in the dynamic segment."}},
    {XCmdFrame::eFrCp_gNumberOfStaticSlots, {0, "gNumberOfStaticSlots", "#", "The number of static slots in the static segment."}},
    {XCmdFrame::eFrCp_gOffsetCorrectionStart, {0, "gOffsetCorrectionStart", "#", "Start of the offset correction phase within the NIT, expressed as the number of macroticks from the start of cycle."}},
    {XCmdFrame::eFrCp_gPayloadLengthStatic, {0, "gPayloadLengthStatic", "#", "Payload length of a static frame (All static frames in a cluster have the same payload length)."}},
    {XCmdFrame::eFrCp_gSyncNodeMax, {0, "gSyncNodeMax", "#", "Maximum number of nodes that may send frames with the sync frame indicator bit set."}},
    {XCmdFrame::eFrCp_gNetworkManagementVectorLength, {0, "gNetworkManagementVectorLength", "#", ""}},
};

static QMap<quint8, FrItemInfo> g_frNodeItemInfos = QMap<quint8, FrItemInfo>{
    {XCmdFrame::eFrNp_pAllowHaltDueToClock, {0, "pAllowHaltDueToClock", "", "Boolean flag that controls the transition to the POC:halt state due to a clock synchronization errors."}},
    {XCmdFrame::eFrNp_pAllowPassiveToActive, {0, "pAllowPassiveToActive", "#", "Number of consecutive even/odd cycle pairs that must have valid clock correction terms before the CC will be allowed to transition from the POC:normal passive state to POC:normal active state."}},
    {XCmdFrame::eFrNp_pdAcceptedStartupRange, {0, "pdAcceptedStartupRange", "uT", "Expanded range of measured clock deviation allowed for startup frames during integration."}},
    {XCmdFrame::eFrNp_pClusterDriftDamping, {0, "pClusterDriftDamping", "uT", "Local cluster drift damping factor used for rate correction."}},
    {XCmdFrame::eFrNp_pDecodingCorrection, {0, "pDecodingCorrection", "uT", "Value used by the receiver to calculate the difference between primary time reference point and secondary time reference point."}},
    {XCmdFrame::eFrNp_pDelayCompensation_A, {0, "pDelayCompensation_A", "uT", "Value used to compensate for reception delays on channel A."}},
    {XCmdFrame::eFrNp_pDelayCompensation_B, {0, "pDelayCompensation_B", "uT", "Value used to compensate for reception delays on channel B."}},
    {XCmdFrame::eFrNp_pdListenTimeout, {0, "pdListenTimeout", "uT", "Upper limit for the start up listen timeout and wake up listen timeout."}},
    {XCmdFrame::eFrNp_pdMaxDrift, {0, "pdMaxDrift", "uT", "Maximum drift offset between two nodes that operate with unsynchronized clocks over one communication cycle."}},
    {XCmdFrame::eFrNp_pExternOffsetCorrection, {0, "pExternOffsetCorrection", "uT", "Number of microticks added or subtracted to the NIT to carry out a host-requested external offset correction."}},
    {XCmdFrame::eFrNp_pExternRateCorrection, {0, "pExternRateCorrection", "uT", "Number of microticks added or subtracted to the cycle to carry out a host-requested external rate correction."}},
    {XCmdFrame::eFrNp_pKeySlotId, {0, "pKeySlotId", "", ""}},
    {XCmdFrame::eFrNp_pKeySlotUsedForStartup, {0, "pKeySlotUsedForStartup", "", "The Key Slot is used to transmit a startup frame."}},
    {XCmdFrame::eFrNp_pKeySlotUsedForSync, {0, "pKeySlotUsedForSync", "", "The Key Slot is used to transmit a sync frame."}},
    {XCmdFrame::eFrNp_pLatestTx, {0, "pLatestTx", "#", "Number of the last minislot in which a frame transmission can start in the dynamic segment."}},
    {XCmdFrame::eFrNp_pMacroInitialOffset_A, {0, "pMacroInitialOffset_A", "MT", "Integer number of macroticks between the static slot boundary and the closest macrotick boundary of the secondary time reference point based on the nominal macrotick duration."}},
    {XCmdFrame::eFrNp_pMacroInitialOffset_B, {0, "pMacroInitialOffset_B", "MT", "Integer number of macroticks between the static slot boundary and the closest macrotick boundary of the secondary time reference point based on the nominal macrotick duration."}},
    {XCmdFrame::eFrNp_pMicroInitialOffset_A, {0, "pMicroInitialOffset_A", "uT", "Number of microticks between the closest macrotick boundary described by gMacroInitialOffset and the secondary time reference point."}},
    {XCmdFrame::eFrNp_pMicroInitialOffset_B, {0, "pMicroInitialOffset_B", "uT", "Number of microticks between the closest macrotick boundary described by gMacroInitialOffset and the secondary time reference point."}},
    {XCmdFrame::eFrNp_pMicroPerCycle, {0, "pMicroPerCycle", "uT", "Nominal number of microticks in the communication cycle of the local node."}},
    {XCmdFrame::eFrNp_pOffsetCorrectionOut, {0, "pOffsetCorrectionOut", "uT", "Magnitude of the maximum permissible offset correction value."}},
    {XCmdFrame::eFrNp_pRateCorrectionOut, {0, "pRateCorrectionOut", "uT", "Magnitude of the maximum permissible rate correction value."}},
    {XCmdFrame::eFrNp_pSingleSlotEnabled, {0, "pSingleSlotEnabled", "", "Flag indicating whether or not the node shall enter single slot mode following startup."}},
    {XCmdFrame::eFrNp_pWakeupChannel, {0, "pWakeupChannel", "", ""}},
    {XCmdFrame::eFrNp_pWakeupPattern, {0, "pWakeupPattern", "#", "Number of repetitions of the wakeup symbol that are combined to form a wakeup pattern when the node enters the POC:wakeup send state."}},
    {XCmdFrame::eFrNp_pPayloadLengthDynMax, {0, "pPayloadLengthDynMax", "#", ""}},
};

// reference to structure fr_ClusterParameters;
//static bool parseCmdResponseFrGetClusterAll(const QByteArray &data, fr_ClusterParameters &cluster)
//{
//    // 1 byte category + 30 bytes data + 2 bytes reserved
//    if (data.count() < 33) {
//        return false;
//    }

//    int i = 0;
//    i++; // skip the category byte
//    cluster.gColdstartAttempts = data.at(i++);
//    cluster.gdActionPointOffset = data.at(i++);
//    cluster.gdCASRxLowMax = data.at(i++);
//    cluster.gdDynamicSlotIdlePhase = data.at(i++);
//    cluster.gdMinislot = data.at(i++);
//    cluster.gdMinislotActionPointOffset = data.at(i++);
//    cluster.gdStaticSlot = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    cluster.gdSymbolWindow = data.at(i++);
//    cluster.gdTSSTransmitter = data.at(i++);
//    cluster.gdWakeupSymbolRxIdle = data.at(i++);
//    cluster.gdWakeupSymbolRxLow = data.at(i++);
//    cluster.gdWakeupSymbolRxWindow = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    cluster.gdWakeupSymbolTxIdle = data.at(i++);
//    cluster.gdWakeupSymbolTxLow = data.at(i++);
//    cluster.gListenNoise = data.at(i++);
//    cluster.gMaxWithoutClockCorrectionFatal = data.at(i++);
//    cluster.gMaxWithoutClockCorrectionPassive = data.at(i++);
//    cluster.gPayloadLengthStatic = data.at(i++);
//    cluster.gSyncNodeMax = data.at(i++);
//    cluster.gNetworkManagementVectorLength = data.at(i++);
//    cluster.gMacroPerCycle = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    cluster.gNumberOfMinislots = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    cluster.gNumberOfStaticSlots = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    cluster.gOffsetCorrectionStart = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;

//    return true;
//}

// reference to structure fr_NodeParameters
//static bool parseCmdResponseFrGetNodeAll(const QByteArray &data, fr_NodeParameters &node)
//{
//    // 1 byte category + 36 bytes data + 4 bytes reserved
//    if (data.count() < 41) {
//        return false;
//    }

//    int i = 0;
//    i++; // skip the category byte
//    node.pAllowHaltDueToClock = data.at(i++);
//    node.pAllowPassiveToActive = data.at(i++);
//    node.pdAcceptedStartupRange = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    node.pClusterDriftDamping = data.at(i++);
//    node.pDecodingCorrection = data.at(i++);
//    node.pDelayCompensation_A = data.at(i++);
//    node.pDelayCompensation_B = data.at(i++);
//    node.pdListenTimeout = Utils::Base::byteArray2Ux(data.mid(i, 4), 4);
//    i += 4;
////    node.maxDrift = data.at(i++);
//    node.pExternOffsetCorrection = data.at(i++);
//    node.pExternRateCorrection = data.at(i++);
//    node.pKeySlotId = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    node.pKeySlotUsedForStartup = data.at(i++);
//    node.pKeySlotUsedForSync = data.at(i++);
//    node.pLatestTx = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    node.pMacroInitialOffset_A = data.at(i++);
//    node.pMacroInitialOffset_B = data.at(i++);
//    node.pMicroInitialOffset_A = data.at(i++);
//    node.pMicroInitialOffset_B = data.at(i++);
//    node.pMicroPerCycle = Utils::Base::byteArray2Ux(data.mid(i, 4), 4);
//    i += 4;
//    node.pOffsetCorrectionOut = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    node.pRateCorrectionOut = Utils::Base::byteArray2Ux(data.mid(i, 2), 2);
//    i += 2;
//    node.pSingleSlotEnabled = data.at(i++);
//    node.pWakeupChannel = data.at(i++);
//    node.pWakeupPattern = data.at(i++);
//    node.pPayloadLengthDynMax = data.at(i++);

//    return true;
//}

DeviceConfig::DeviceConfig(/*IProject *p,*/ QWidget *parent,int cannum,int linnum) :
    QDialog(parent),
//	pro(p),
    cannums(cannum),
    linnums(linnum),
    ui(new Ui::DeviceConfig)
//    blockInterfaces(p->getConf(Interfaces))
//    m_isQueryResponseTimeout(true)
{
    ui->setupUi(this);
    ui->treeWidget->setStyle(QStyleFactory::create("windows"));

    for (int i = 0;i<ui->treeWidget->topLevelItemCount();i++)
    {
        QTreeWidgetItem *item = ui->treeWidget->topLevelItem(i);
        item->setIcon(0,QIcon(":/resource/mainwindow/expand.png"));
        ui->treeWidget->setIconSize(QSize(16,16));
//        item->setexpandedicon

    }

    /// @date: 2023.04.23 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font;
    font.setPointSize(9);
    font.setBold(false);
    font.setFamily("等线");
    ui->availableDevice->setFont(font);
    int colum=ui->treeWidget->topLevelItemCount();
    for(int i=0;i<colum;i++)
    {
        auto item=ui->treeWidget->topLevelItem(i);
        item->setFont(0,font);
    }
    ui->treeWidget->setStyleSheet({"border: 1px solid;"});
    ui->groupBox_2->setEnabled(false);
//    ui->frame->setStyleSheet(".QFrame{border:0.5px solid;}");
//    QFont font_1;
//    font_1.setPointSize(10);
//    font_1.setFamily("等线");
//    ui->treeWidget->setFont(font_1);
//    ui->tblFilter->setFont(font_1);
//    ui->tblPeriodicMsg->setFont(font_1);
//    ui->tblInfWidget->setFont(font_1);
//    ui->tblLIN1SST->setFont(font_1);
//    ui->tblLIN2SST->setFont(font_1);
//    ui->tblFR1Protocol->setFont(font_1);

    ui->comboBox->setAttribute(Qt::WA_InputMethodEnabled, false);
    ui->linSpeed1->setAttribute(Qt::WA_InputMethodEnabled, false);
    ui->tblPeriodicMsg->setAttribute(Qt::WA_InputMethodEnabled, false);

//    ui->tblPeriodicMsg->setAttribute(Qt::WA_InputMethodEnabled);
//    ui->tblPeriodicMsg->setAttribute(Qt::WA_KeyCompression);
//    ui->tblPeriodicMsg->setFocusPolicy(Qt::ClickFocus);
    ui->tblPeriodicMsg->setInputMethodHints(Qt::ImhHiddenText);
    ui->tblLIN1SST->setInputMethodHints(Qt::ImhHiddenText);


    /// @date: 2023.01.30 change by mahg
    /// @brief:解决单击文本列，光标没出来时，使用中文输入闪退问题
    ui->tblFilter->setInputMethodHints(Qt::ImhHiddenText);

    /// @date: 2023.03.29 change by laiyh
    /// @brief:设置默认打开显示页面
    ui->stackedWidget->setCurrentIndex(0);
    //ui->treeWidget->setCurrentItem(ui->treeWidget->topLevelItem(1));

    /// @date: 2023.04.10 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    initUIWidgets();
	initPMSGTable();
//    initFilterTable();
    initSSTTable(0);
    //initSSTTable(1);
//    initFR1ProtocolTable();
    if(isChinese)
    {
        setWindowTitle("设备设置");
    }
    else
    {
        setWindowTitle("Device Settings");
    }

	getHwAvailableInterface();
//	fillInterfaceTableWidget();
	fillInterfacesTree();
	createHelper();
	//loadBlankProject();
	//fillConfig();

    ui->btnCan1BtList->hide();
    ui->btnCan1Confirm->hide();
    ui->btnCan1FDBtList->hide();
    ui->btnCan1FDConfirm->hide();

	QObject::connect(&timer, SIGNAL(timeout()), this, SLOT(applayFinish()));
    m_responseTimeoutTimer = new QTimer(this);
    m_responseTimeoutTimer->setSingleShot(true);
    QObject::connect(m_responseTimeoutTimer, &QTimer::timeout, this, [=](){
        isQueryResponseTimeout = true;
//        fillInterfaceInfo();
    });

    QObject::connect(ui->availableDevice, static_cast<void (QComboBox::*)(const QString&)>(&QComboBox::currentIndexChanged),
                     this, &DeviceConfig::on_availableDeviceChanged);

    QObject::connect(ui->leCan1BtSpt, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     this, &DeviceConfig::on_cansamplepoint);

    QObject::connect(ui->leCan1FDBtSpt, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     this, &DeviceConfig::on_canfdsamplepoint);


    const QRect availableGeometry = QApplication::desktop()->availableGeometry(this);
    int h = availableGeometry.height() * 3 / 4;
    int w = h * 850 / 600;
    resize(w, h);


    connect(this, &DeviceConfig::emitQMessageBox, this, &DeviceConfig::SlotQMessageBox);

    QObject::connect(ui->comboBox->lineEdit(), &QLineEdit::returnPressed,this, &DeviceConfig::comboBox_returnPressed);

    ConnObject &connObj =  AppSingleton<ConnObject>::instance();
//    connect(&connObj,&ConnObject::updateChnList,this,&DeviceConfig::onUpdateChnList,Qt::QueuedConnection);
    connect(this,&DeviceConfig::senddata,this,&DeviceConfig::recshowdata);

    deviceinfo();
    if (cannums !=0)
    {
        onUpdatecanChnList(cannums);
    }

    if (linnums != 0)
    {
        onUpdateChnList(linnums);
    }

    connect(this,&DeviceConfig::sendCurname,&connObj,&ConnObject::curname);

    setWindowFlags(Qt::Drawer);

    ui->CANsetting->setEnabled(true);
    ui->terminalresistance->setEnabled(true);
    ui->groupBox->setEnabled(true);
    ui->fdBrsEnable1->setEnabled(true);
    ui->gbTrafficControlCAN1->setEnabled(true);
    ui->linvs1->setEnabled(true);
    ui->groupBox_3->setEnabled(true);

    connect(ui->curchannel,&QComboBox::currentTextChanged, this,&DeviceConfig::oncurchannelTextChanged);
    memset(m_samplepoint2,0,sizeof(m_samplepoint2));
    memset(m_samplepoint2,0,sizeof(m_samplepoint3));

}

/*!
 * \brief DeviceConfig::initUIWidgets
 * Init widgets which keep status whatever device connect
 */
void DeviceConfig::initUIWidgets()
{
    m_gpCan1StdRateMode = new QButtonGroup(this);
    m_gpCan1StdRateMode->addButton(ui->rbCan1StdRatePdv, RATE_BY_PREDEFINED);
    m_gpCan1StdRateMode->addButton(ui->rbCan1StdRateCtv, RATE_BY_CUSTOMIZED);
    connect(m_gpCan1StdRateMode, static_cast<void (QButtonGroup::*)(int, bool)>(&QButtonGroup::buttonToggled), this, &DeviceConfig::onManual_gpCan1StdRateMode_toggled);
    ui->rbCan1StdRatePdv->setChecked(true);
    m_gpCan2StdRateMode = new QButtonGroup(this);
    m_gpCan2StdRateMode->addButton(ui->rbCan2StdRatePdv, RATE_BY_PREDEFINED);
    m_gpCan2StdRateMode->addButton(ui->rbCan2StdRateCtv, RATE_BY_CUSTOMIZED);
    connect(m_gpCan2StdRateMode, static_cast<void (QButtonGroup::*)(int, bool)>(&QButtonGroup::buttonToggled), this, &DeviceConfig::onManual_gpCan2StdRateMode_toggled);
    ui->rbCan2StdRatePdv->setChecked(true);
    m_gpCan1FDRateMode = new QButtonGroup(this);
    m_gpCan1FDRateMode->addButton(ui->rbCan1FDRatePdv, RATE_BY_PREDEFINED);
    m_gpCan1FDRateMode->addButton(ui->rbCan1FDRateCtv, RATE_BY_CUSTOMIZED);
    connect(m_gpCan1FDRateMode, static_cast<void (QButtonGroup::*)(int, bool)>(&QButtonGroup::buttonToggled), this, &DeviceConfig::onManual_gpCan1FDRateMode_toggled);
    ui->rbCan1FDRatePdv->setChecked(true);
    m_gpCan2FDRateMode = new QButtonGroup(this);
    m_gpCan2FDRateMode->addButton(ui->rbCan2FDRatePdv, RATE_BY_PREDEFINED);
    m_gpCan2FDRateMode->addButton(ui->rbCan2FDRateCtv, RATE_BY_CUSTOMIZED);
    connect(m_gpCan2FDRateMode, static_cast<void (QButtonGroup::*)(int, bool)>(&QButtonGroup::buttonToggled), this, &DeviceConfig::onManual_gpCan2FDRateMode_toggled);
    ui->rbCan2FDRatePdv->setChecked(true);
	
	ui->le_ipSeg0->setValidator(new QIntValidator(0, 255, this));
    ui->le_ipSeg1->setValidator(new QIntValidator(0, 255, this));
    ui->le_ipSeg2->setValidator(new QIntValidator(0, 255, this));
    ui->le_ipSeg3->setValidator(new QIntValidator(0, 255, this));

    ui->le_subMaskSeg0->setValidator(new QIntValidator(0, 255, this));
    ui->le_subMaskSeg1->setValidator(new QIntValidator(0, 255, this));
    ui->le_subMaskSeg2->setValidator(new QIntValidator(0, 255, this));
    ui->le_subMaskSeg3->setValidator(new QIntValidator(0, 255, this));

    ui->le_defGateSeg0->setValidator(new QIntValidator(0, 255, this));
    ui->le_defGateSeg1->setValidator(new QIntValidator(0, 255, this));
    ui->le_defGateSeg2->setValidator(new QIntValidator(0, 255, this));
    ui->le_defGateSeg3->setValidator(new QIntValidator(0, 255, this));

    ui->le_port->setValidator(new QIntValidator(0, 65535, this));


}

static void clearSysConf(SYS_CONF_ST *sysConf)
{
	sysConf->magic1 = 0;
	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		sysConf->protocols[i] = 0;
	}

	for (int i = 0; i < CAN_NODE_NUM; i++) {
        memset(&sysConf->canConf[i], 0, sizeof(CAN_CONF_ST_t));
	}

    for (int i = 0; i < LIN_NODE_NUM; i++) {
        sysConf->linConf[i].ver = 0;
        sysConf->linConf[i].baudrate = 0;
        sysConf->linConf[i].autochksum = 0;
        for (int j = 0; j < LIN_SST_NUM; j++) {
            sysConf->linConf[i].sst[j].enable = 0;
            sysConf->linConf[i].sst[j].id = 0;
            sysConf->linConf[i].sst[j].chksum = 0;
            sysConf->linConf[i].sst[j].data = QByteArray();
        }
	}

    sysConf->ethConf.ip = 0;
    sysConf->ethConf.subMask = 0;
    sysConf->ethConf.gateWay = 0;
    sysConf->ethConf.port = 0;

	for (int i = 0; i < PERIOD_MSG_NUM; i++) {
		sysConf->periodConf[i].enable = 0;
		sysConf->periodConf[i].period= 0;
		sysConf->periodConf[i].delay = 0;
        sysConf->periodConf[i].bus = 0;
        sysConf->periodConf[i].isFD = false;
		sysConf->periodConf[i].data = QByteArray();
	}
	sysConf->magic2 = 0;
}

void DeviceConfig::presentDataInitialize()
{
//	bool isConneted = pro->getHwReady();
    bool isConnected = true;//WizbusPorject::ProjectManager::instance()->devIsConnected();
	for (int i = WGTIDX_BEGIN; i < WGTIDX_END; i++) {
        ui->stackedWidget->widget(i)->setEnabled(isConnected);
	}

//	ui->cbCAN1Enable->setChecked(false);
//    ui->widgetCAN1->setEnabled(true);
	ui->cbCAN2Enable->setChecked(false);
    ui->widgetCAN2->setEnabled(true);
//    ui->cbLIN1Enable->setChecked(false);
//    ui->widgetLIN1->setEnabled(true);
    ui->widgetLIN2->setEnabled(true);
    // not support now
    ui->ckFR1Enable->setChecked(true);
    ui->ckFR1Enable->setDisabled(true);
    ui->comboBox->lineEdit()->setPlaceholderText("af 80 c5");
	resetPeriodicMessageTable();
//    resetFilterTable();
    resetSSTTable(0);
    resetSSTTable(1);
    resetFR1ProtocolTable();

	canConfReadOptions[0] = CanReadOptionNone;
	canConfReadOptions[1] = CanReadOptionNone;
	linConfReadOptions = LinReadOptionNone;
	ethConfReadOptions = EthernetReadOptionNone;
	m_isFeedBackCanEnable[0] = false;
	m_isFeedBackCanEnable[1] = false;
    m_isFeedBackLinEnable[0] = false;
    m_isFeedBackLinEnable[1] = false;
    m_isFeedBackEthernetEnable = false;

	//clearSysConf(&m_sysConfRead);
	m_sysConfRead = g_defaultSysConf;
	clearSysConf(&m_sysConfWrite);

	fillConfig();
	// reload the config from device

	queryDeviceConfig();
}

/*!
 * \brief DeviceConfig::initAndShow
 * Init widgets which maybe change when connect to different device
 */
void DeviceConfig::initAndShow()
{
    ui->leCan1BtDiv8->show();
    ui->lbCan1BtDiv8->show();
    ui->leCan2BtDiv8->show();
    ui->lbCan2BtDiv8->show();

    ui->rbCan1StdRatePdv->setEnabled(true);
//    ui->rbCan2StdRatePdv->setEnabled(true);
    ui->rbCan1FDRatePdv->setEnabled(true);
//    ui->rbCan2FDRatePdv->setEnabled(true);
    ui->rbCan1StdRateCtv->setEnabled(true);
//    ui->rbCan2StdRateCtv->setEnabled(true);
    ui->rbCan1FDRateCtv->setEnabled(true);
//    ui->rbCan2FDRateCtv->setEnabled(true);


    ui->gbTrafficControlCAN1->show();
    ui->gbTrafficControlCAN2->show();


//    if (AppGlobals::instance().isInfineonDevice()) {
//        ui->leCan1BtDiv8->show();
//        ui->lbCan1BtDiv8->show();
//        ui->leCan2BtDiv8->show();
//        ui->lbCan2BtDiv8->show();
//    } else {
//        ui->leCan1BtDiv8->hide();
//        ui->lbCan1BtDiv8->hide();
//        ui->leCan2BtDiv8->hide();
//        ui->lbCan2BtDiv8->hide();
//    }

//    if (!AppGlobals::instance().isBTCmdSupport()) {
////        ui->rbCan1StdRatePdv->setDisabled(true);
//        ui->rbCan2StdRatePdv->setDisabled(true);
////        ui->rbCan1FDRatePdv->setDisabled(true);
//        ui->rbCan2FDRatePdv->setDisabled(true);
////        ui->rbCan1StdRateCtv->setDisabled(true);
//        ui->rbCan2StdRateCtv->setDisabled(true);
////        ui->rbCan1FDRateCtv->setDisabled(true);
//        ui->rbCan2FDRateCtv->setDisabled(true);
//    } else {
////        ui->rbCan1StdRatePdv->setEnabled(true);
//        ui->rbCan2StdRatePdv->setEnabled(true);
////        ui->rbCan1FDRatePdv->setEnabled(true);
//        ui->rbCan2FDRatePdv->setEnabled(true);
////        ui->rbCan1StdRateCtv->setEnabled(true);
//        ui->rbCan2StdRateCtv->setEnabled(true);
////        ui->rbCan1FDRateCtv->setEnabled(true);
//        ui->rbCan2FDRateCtv->setEnabled(true);
//    }

//    if (!AppGlobals::instance().isDeviceType(AppGlobals::eDeviceWizbus_1) \
//            && !AppGlobals::instance().isDeviceType(AppGlobals::eDeviceWizbus_2)) {
////        ui->gbTrafficControlCAN1->hide();
////        ui->gbTrafficControlCAN2->hide();
//        ui->gbTrafficControlCAN1->show();
//        ui->gbTrafficControlCAN2->show();
//    } else {
//        ui->gbTrafficControlCAN1->show();
//        ui->gbTrafficControlCAN2->show();
//    }
//    if (!AppGlobals::instance().isFDSupport()) {
////        ui->gpFdEnable1->hide();              changed by ly 23.8.7
////        ui->gpFdEnable2->hide();
//        ui->gpFdEnable1->show();
//        ui->gpFdEnable2->show();

//        ui->canFreq1->clear();
//        ui->canFreq2->clear();
//        QVector<QPair<QString, int>> brVec;
//        brVec = XCmdFrame::getStdBaudrateList();
//        for (auto pair : brVec) {
//            ui->canFreq1->insertItem(ui->canFreq1->count(), pair.first, pair.second);
//            ui->canFreq2->insertItem(ui->canFreq2->count(), pair.first, pair.second);
//        }

//    } else {
        ui->gpFdEnable1->show();
        ui->gpFdEnable2->show();

        QVector<QPair<QString, int>> brVec;
        ui->canFreq1->clear();
        ui->canFreq2->clear();
        brVec = XCmdFrame::getFdArbiBaudrateList();
        QStringList stringList;
        stringList << "1000000" << "800000" << "500000"<< "400000" << "250000"<< "200000" << "160000"<< "125000" << "100000";
        ui->cbCan1BtRate->addItems(stringList);
        for (auto pair : brVec) {
            ui->canFreq1->insertItem(ui->canFreq1->count(), pair.first, pair.second);
            ui->canFreq2->insertItem(ui->canFreq2->count(), pair.first, pair.second);
//            ui->cbCan1BtRate->insertItem(ui->cbCan1BtRate->count(), QString::number(pair.second), pair.second);
//            ui->cbCan1BtRate->setModel(new QStandardItemModel());

            ui->cbCan2BtRate->insertItem(ui->cbCan2BtRate->count(), QString::number(pair.second), pair.second);
        }

        ui->fdDataFreq1->clear();
        ui->fdDataFreq2->clear();
        brVec = XCmdFrame::getFdDataBaudrateList();
        QStringList stringList1;
        stringList1 <<"5000000" << "4000000" << "2500000"<< "2000000"<< "1250000"<<"1000000" << "800000" << "500000"<< "400000" << "250000"<< "200000" << "160000"<< "125000" << "100000";
        ui->cbCan1FDBtRate->addItems(stringList1);
        for (auto pair : brVec) {
            ui->fdDataFreq1->insertItem(ui->fdDataFreq1->count(), pair.first, pair.second);
            ui->fdDataFreq2->insertItem(ui->fdDataFreq1->count(), pair.first, pair.second);

//            ui->cbCan1FDBtRate->insertItem(ui->cbCan1FDBtRate->count(), QString::number(pair.second), pair.second);
            ui->cbCan2FDBtRate->insertItem(ui->cbCan2FDBtRate->count(), QString::number(pair.second), pair.second);
        }
        ui->canFreq1->setCurrentIndex(0);
        ui->fdDataFreq1->setCurrentIndex(0);
        ui->cbCan1BtRate->setCurrentIndex(0);
        ui->cbCan2FDBtRate->setCurrentIndex(0);
//    }

//    ui->gpEthIPSettings->setEnabled(AppGlobals::instance().isEthernetCmdSupport());
    ui->gpEthIPSettings->setEnabled(true);
    ui->linVersion1->setCurrentIndex(1);

	presentDataInitialize();
	this->show();

}

void DeviceConfig::querySSTReportConfig(int busIndex)
{
    QByteArray raw = XCmdFrame::buildLinCmdGetSSTAll(busIndex);
    m_isReportConfigDone[busIndex] = false;
//	pro->sendMsgRaw(raw);
}


/// @date: 2023.09.18 change by ly
/// @brief:update available device name
void DeviceConfig::on_availableDeviceChanged()
{
    QString curDevName = ui->availableDevice->currentText();

    wbGetLibVersion(softversion,length);
    unsigned short len = 1024;
    char firmwareVersion[1024]= {'\0'};
    wbGetDevFirmware((wb_int8_t *)curDevName.toUtf8().constData(),(wb_int8_t *)firmwareVersion,len);

    QByteArray curversion = QByteArray::fromRawData((char*)softversion, length);
//    for(int i=0;i<length;i++)
//    {
//        qq.append(sofetversion[i]);
//    }
//    QString res1=QString::fromUtf8(firmwareVersion);
    QByteArray res1 = QByteArray::fromRawData((char*)firmwareVersion, len);

    ui->lblSoftwareVersion->setText(QString::fromUtf8(res1));
    ui->lblDeviceName->setText(curDevName);
    ui->lblSerialNumber->setText(curversion);

    wbSetDevRawDataCallBackObj((const wb_int8_t *)curDevName.toUtf8().constData(),std::bind(&DeviceConfig::handleCmdResponse5,this,std::placeholders::_1,std::placeholders::_2));
    emit sendCurname(curDevName);
}


void DeviceConfig::deviceinfo()  //修改
{
    int a = wbGetDevNames(chnNameList,length);
//    wbGetAvaliableChns((wb_int8_t *)chnName,length);
    if (a != 0)
    {
        return;
    }
    QByteArray m_nameList(chnNameList);
//    for(int i=0;i<strlen((char*)chnNameList);i++)
//    {
//        qq.append(chnNameList[i]);
//    }
    QString res=QString::fromUtf8(m_nameList);
    m_devname = QString(res).split(",");
    ui->availableDevice->clear();

    for (int i =0;i<m_devname.size();++i)
    {
        if (m_devname[i] == NULL)
        {
            return;
        }
        ui->availableDevice->addItem(m_devname[i]);
    }
    QString curname = QString(chnNameList[0]); //重复操作
    wbSetDevRawDataCallBackObj((const wb_int8_t *)curname.toLatin1().data(),std::bind(&DeviceConfig::handleCmdResponse5,this,std::placeholders::_1,std::placeholders::_2));
}

void DeviceConfig::queryDeviceConfig()
{
    ConnObject &conobject= AppSingleton<ConnObject>::instance();


    /// @date: 2023.09.20 change by ly
    /// @brief:wizbus4 function changed

    if(curindex == 0)
    {
        int a = wbGetDevNames((wb_int8_t *)chnNameList,length);
        if (a != 0)
        {
            return;
        }
        m_devname = QString(chnNameList).split(",",Qt::SkipEmptyParts);
        ui->availableDevice->clear();

        for (int i =0;i<m_devname.size();++i)
        {
            ui->availableDevice->addItem(m_devname[i]);
        }
    QString curname = QString(chnNameList[0]);
    wbSetDevRawDataCallBackObj((const wb_int8_t *)curname.toLatin1().data(),std::bind(&DeviceConfig::handleCmdResponse5,this,std::placeholders::_1,std::placeholders::_2));
    }

    if(curindex == 1)
    {
        wb_uint32_t m_ip;
        wb_uint32_t m_mask;
        wb_uint32_t m_gatework;
        QString curDevName = ui->availableDevice->currentText();
        if (curDevName == "")
        {
            return;
        }

        wbGetIpSettings((char *)curDevName.toUtf8().constData(),&m_ip,&m_mask,&m_gatework);

        ui->le_ipSeg3->setText(QString::number((m_ip & 0xff000000) >> 24));
        ui->le_ipSeg2->setText(QString::number((m_ip & 0x00ff0000) >> 16));
        ui->le_ipSeg1->setText(QString::number((m_ip & 0x0000ff00) >> 8));
        ui->le_ipSeg0->setText(QString::number((m_ip & 0x000000ff)));

        ui->le_subMaskSeg3->setText(QString::number((m_mask & 0xff000000) >> 24));
        ui->le_subMaskSeg2->setText(QString::number((m_mask & 0x00ff0000) >> 16));
        ui->le_subMaskSeg1->setText(QString::number((m_mask & 0x0000ff00) >> 8));
        ui->le_subMaskSeg0->setText(QString::number((m_mask & 0x000000ff)));

        ui->le_defGateSeg3->setText(QString::number((m_gatework & 0xff000000) >> 24));
        ui->le_defGateSeg2->setText(QString::number((m_gatework & 0x00ff0000) >> 16));
        ui->le_defGateSeg1->setText(QString::number((m_gatework & 0x0000ff00) >> 8));
        ui->le_defGateSeg0->setText(QString::number((m_gatework & 0x000000ff)));

        unsigned short m_port;
        wbGetUdpPort((const wb_int8_t *)curDevName.toUtf8().constData(),&m_port);
        ui->le_port->setText(QString::number(m_port));
    }


    /*QRadioButton *radioTModeNormal    = ui->radioTModeNormal1;   // ((idx == 1) ? ui->radioTModeNormal1 : ui->radioTModeNormal2);
    QRadioButton *radioTModeStandby   = ui->radioTModeStandby1;  //((idx == 1) ? ui->radioTModeStandby1 : ui->radioTModeStandby2);
    QRadioButton *radioTModeSleep     = ui->radioTModeSleep1;    //((idx == 1) ? ui->radioTModeSleep1 : ui->radioTModeSleep2);
    QRadioButton *radioTModeHighSpeed = ui->radioTModeHighSpeed1;//((idx == 1) ? ui->radioTModeHighSpeed1 : ui->radioTModeHighSpeed2);
    QRadioButton *radioTModeHighVol   = ui->radioTModeHighVol1; */ //((idx == 1) ? ui->radioTModeHighVol1 : ui->radioTModeHighVol2);
    QRadioButton *radioTurboMode      = ui->rbCan1TurBoMode;     //((idx == 1) ? ui->rbCan1TurBoMode : ui->rbCan2TurBoMode);
    QRadioButton *radioFIFOMode       = ui->rbCan1FIFOMode;      //((idx == 1) ? ui->rbCan1FIFOMode : ui->rbCan2FIFOMode);
    QComboBox *canSpeed               = ui->canFreq1;            //((idx == 1) ? ui->canFreq1 : ui->canFreq2);
//    QCheckBox *canEnable              = ui->cbCAN1Enable;        //((idx == 1) ? ui->cbCAN1Enable : ui->cbCAN2Enable);
    QGroupBox *fdEnable               = ui->gpFdEnable1;         //((idx == 1) ? ui->gpFdEnable1 : ui->gpFdEnable2);
    QCheckBox *fdBrsEnable            = ui->fdBrsEnable1;        //((idx == 1) ? ui->fdBrsEnable1 : ui->fdBrsEnable2);
    QComboBox *fdDataSpeed            = ui->fdDataFreq1;         //((idx == 1) ? ui->fdDataFreq1 : ui->fdDataFreq2);
    QRadioButton *wgStdRateCtv        = ui->rbCan1StdRateCtv;    //((idx == 1) ? ui->rbCan1StdRateCtv : ui->rbCan2StdRateCtv);
    QRadioButton *wgStdRatePdv        = ui->rbCan1StdRatePdv;    //((idx == 1) ? ui->rbCan1StdRatePdv : ui->rbCan2StdRatePdv);
    QRadioButton *wgFDRateCtv         = ui->rbCan1FDRateCtv;     //((idx == 1) ? ui->rbCan1FDRateCtv : ui->rbCan2FDRateCtv);
    QRadioButton *wgFDRatePdv         = ui->rbCan1FDRatePdv;     //((idx == 1) ? ui->rbCan1FDRatePdv : ui->rbCan2FDRatePdv);
    QComboBox *wgBtRate               = ui->cbCan1BtRate;        //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;         //((idx == 1) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs                = ui->leCan1BtPrs;         //((idx == 1) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1                = ui->leCan1BtPs1;         //((idx == 1) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2                = ui->leCan1BtPs2;         //((idx == 1) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw                = ui->leCan1BtSjw;         //((idx == 1) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp                = ui->leCan1BtBrp;         //((idx == 1) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8               = ui->leCan1BtDiv8;        //((idx == 1) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    QComboBox *wgFDBtRate             = ui->cbCan1FDBtRate;      //((idx == 1) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt              = ui->leCan1FDBtSpt;       //((idx == 1) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs              = ui->leCan1FDBtPrs;       //((idx == 1) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1              = ui->leCan1FDBtPs1;       //((idx == 1) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2              = ui->leCan1FDBtPs2;       //((idx == 1) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw              = ui->leCan1FDBtSjw;       //((idx == 1) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp              = ui->leCan1FDBtBrp;       //((idx == 1) ? ui->leCan1FDBtBrp : ui->leCan2FDBtBrp);
    QCheckBox *tresistance            = ui->terminalresistance;
//直接使用 勿拷贝

    if (curindex == 3)
    {
        ui->fdDataFreq1->setCurrentIndex(m_canFDSpeedIndex);//重复操作
        ui->canFreq1->setCurrentIndex(m_canSpeedIndex);

        if (curchn == "CAN Settings"|| curchn == "CAN设置")//can位置默认显示can1
        {
            return;
        }
        QString m_chnname = conobject.getRealName(curchn);//同步修改
        if (m_chnname.isEmpty())
        {
            return;
        }
        //获取可变波特率 brs
        unsigned char fdenable[1];
        unsigned char brsenable[1];
        wbGetCanfdOption((const wb_int8_t *)m_chnname.toLatin1().data(),
                        fdenable,
                        brsenable);
        fdEnable->setChecked(fdenable[0]);
        fdBrsEnable->setChecked(brsenable[0]);

        /// @date: 2023.08.30 change by ly
        /// @brief:
        /// 该接口用于外部使用，只获取波特率，内部操作需要获取所有参数
        ///
        //使用CANFD功能时，采用 brs时，设定数据段波特率 CanBaudrate 中定义的值
//        unsigned long long canfdbtrate = 0;
//        wbGetCanDataBaudrate((const wb_int8_t *)m_chnname.toLatin1().data(),&canfdbtrate);
//        QString mm = QString::number(canfdbtrate,10);
//        wgFDBtRate->setCurrentText(QString::number(canfdbtrate,10));

        unsigned char transMode[1];
        wbGetCanTxQueueType((const wb_int8_t *)m_chnname.toLatin1().data(),transMode);
        if (transMode[0])
        {
            ui->rbCan1FIFOMode->setChecked(true);

        }
        else
        {
            ui->rbCan1TurBoMode->setChecked(true);
        }


        //终端电阻
        unsigned char terminalres[1];
        wbGetCanResistorState((const wb_int8_t *)m_chnname.toLatin1().data(),terminalres);
        tresistance->setChecked(terminalres[0]);

        //获取当前采样点配置
//        unsigned long long canrate = 0;
//        float smpoint[1];
        unsigned char preandcus = 0;
//        unsigned char seg[1];
//        unsigned char seg1[1];
//        unsigned char seg2[1];
//        unsigned char brp[1];
//        unsigned char sjw[1];
//        unsigned char isdata = '\0';

//        wbGetCanSamplePoint((const wb_int8_t *)m_chnname.toLatin1().data(),
//                                &canrate,
//                                smpoint,
//                                preandcus,
//                                seg,
//                                seg1,
//                                seg2,
//                                brp,
//                                sjw);
        SamplePoint_T m_samplepoint[1] = {};
//        typedef struct SamplePoint{
//            wb_uint64_t baudrate;
//            float sample;
//            wb_uint8_t pro_seg;
//            wb_uint8_t phase_seg1;
//            wb_uint8_t phase_seg2;
//            wb_uint8_t preDivider;
//            wb_uint8_t rJumpwidth;
//        }SamplePoint_T;

        wbGetCanSamplePoint(m_chnname.toLatin1().data(),
                                  &preandcus,
                                  m_samplepoint,
                                  0
                                );

        if (preandcus)
        {
            wgStdRateCtv->setChecked(true);
        }
        else
        {
            wgStdRatePdv->setChecked(true);
        }

        wgBtRate->setCurrentText(QString::number(m_samplepoint->baudrate,10));
        wgBtSpt->setCurrentText(QString::number(m_samplepoint->sample,'f',1));
        wgBtPrs->setText(QString::number(m_samplepoint->pro_seg,10));
        wgBtPs1->setText(QString::number(m_samplepoint->phase_seg1,10));
        wgBtPs2->setText(QString::number(m_samplepoint->phase_seg2,10));
        wgBtSjw->setText(QString::number(m_samplepoint->rJumpwidth,10));
        wgBtBrp->setText(QString::number(m_samplepoint->preDivider,10));

        //数据段波特率采样点
//        unsigned long long fdcanrate = 0;  //重复使用上面的变量名
//        float fdsmpoint[1];
        unsigned char fdpreandcus = 0;
//        unsigned char fdseg[1];
//        unsigned char fdseg1[1];
//        unsigned char fdseg2[1];
//        unsigned char fdbrp[1];
//        unsigned char fdsjw[1];
//        wbGetCanDataSamplePoint((const wb_int8_t *)m_chnname.toLatin1().data(),
//                                    &fdcanrate,
//                                    fdsmpoint,
//                                    fdpreandcus,
//                                    fdseg,
//                                    fdseg1,
//                                    fdseg2,
//                                    fdbrp,
//                                    fdsjw);
        SamplePoint_T m_samplepoint1[1] = {};

        wbGetCanSamplePoint(m_chnname.toLatin1().data(),
                                  &fdpreandcus,
                                  m_samplepoint1,
                                  1
                                );
        if (fdpreandcus)
        {
            wgFDRateCtv->setChecked(true);
        }
        else
        {
            wgFDRatePdv->setChecked(true);
        }

        wgFDBtRate->setCurrentText(QString::number(m_samplepoint1->baudrate,10));
        wgFDBtSpt->setCurrentText(QString::number(m_samplepoint1->sample,'f',1));
        wgFDBtPrs->setText(QString::number(m_samplepoint1->pro_seg,10));
        wgFDBtPs1->setText(QString::number(m_samplepoint1->phase_seg1,10));
        wgFDBtPs2->setText(QString::number(m_samplepoint1->phase_seg2,10));
        wgFDBtSjw->setText(QString::number(m_samplepoint1->rJumpwidth,10));
        wgFDBtBrp->setText(QString::number(m_samplepoint1->preDivider,10));


//        wgFDRatePdv->setChecked(fdpreandcus[0]);
//        wgFDBtRate->setCurrentText(QString::number(fdcanrate,10));
//        wgFDBtSpt->setText(QString::number(fdsmpoint[0],'f',1));
//        wgFDBtPrs->setText(QString::number(fdseg[0],16));
//        wgFDBtPs1->setText(QString::number(fdseg1[0],16));
//        wgFDBtPs2->setText(QString::number(fdseg2[0],16));
//        wgFDBtSjw->setText(QString::number(fdsjw[0],16));
//        wgFDBtBrp->setText(QString::number(fdbrp[0],16));
    }

    if (curindex == 4)
    {

        resetSSTTable(0);
        QString m_chnname1 = conobject.getRealName(curchn);//名称修改
        if (m_chnname1 == "")
        {
            return;
        }

        if (curchn == "LIN Settings" ||curchn ==  "LIN设置")
        {
            return;
        }
        //获取lin波特率
        unsigned short linrate;
        wbGetLinBaudrate((wb_int8_t *)m_chnname1.toLatin1().data(),&linrate);
        ui->linSpeed1->setText(QString("%1").arg(linrate));

        //获取lin版本
        unsigned char linver;
        wbGetLinVersion((const wb_int8_t *)m_chnname1.toLatin1().constData(),&linver);
        ui->linVersion1->setCurrentIndex(static_cast<int>(linver));

        //获取已配置的slave消息的ID
        unsigned char linid[100] = {0};
        unsigned char linidnums = 16;
        int a = wbGetSlaveIds((const wb_int8_t *)m_chnname1.toLatin1().constData(),linid,&linidnums,1);
        qInfo()<<"results"<<a;

        //根据ID获取已配置slave消息的具体参数
        unsigned char linenable =0;
        unsigned char linckm = 0;
        unsigned char lindata[100] = {0};
        unsigned char linlen = 10;
        QTableWidget *tableWidget = ui->tblLIN1SST;
        for (int i = 0;i<int(linidnums);i++)
        {
            linlen = 10;
            if (tableWidget->item(i,1) == nullptr)
            {
                addRow1(tableWidget,LIN_SST_ST::COL_COUNT);
                resetSSTTableRow(0,i);
            }
            int c = wbGetSlaveDataById((const wb_int8_t *)m_chnname1.toLatin1().data(),
                                    linid[i],
                                    &linenable,
                                    &linckm,
                                    lindata,
                                    &linlen,
                                       1);
            qInfo()<<"c "<<c;
            setTableCheckBoxStatus(i, 0, tableWidget,static_cast<bool>(linenable));//多余代码删除
            //tableWidget->item(i,0)->setCheckState()     //setText(reinterpret_cast<char *>(linenable));
            QString tempp = QString(linid[i]);
//            tableWidget->item(i,1)->setText(QString("%1").arg(linid[i]));
            tableWidget->item(i,1)->setText(QString::number(linid[i],16));
            setTableCheckBoxStatus(i, 2, tableWidget,static_cast<bool>(linckm));
//                tableWidget->item(i,2)->setText(reinterpret_cast<char *>(linckm));
//            QByteArray datar = QByteArray((const char*)lindata, linlen);         //unsigned char 类型转字符串，显示格式为16进制，通过qbytearray承接
//            for (int j=0;j<int(linlen);j++)
//            {
//                QString datares = QString::number(lindata[j],16);
//                datar.append(datares);
//            }
            QString rData = QByteArray((char *)lindata,linlen).toHex();
            tableWidget->item(i,3)->setText(rData);

        }
    }

    if (curindex == 2)
    {
        fillPeriodicMessageTable();
    }
}

void DeviceConfig::fillInterfaceInfo()
{
#ifndef F_NO_DEBUG
    qDebug() << "fill the interface infos";
#endif

    // We suppose there is enough time before fillInterfaceInfo is called
//    fillCANPageData(1, blockInterfaces["CAN 1"]);
//    fillCANPageData(2, blockInterfaces["CAN 2"]);
//    fillLINPageData(0, blockInterfaces["LIN 1"]);
//    fillLINPageData(1, blockInterfaces["LIN 2"]);

    fillISOTPPageData(0);
    fillISOTPPageData(1);

    fillEthernetSettings();

    m_isFeedBackCanEnable[0] = true;
    m_isFeedBackCanEnable[1] = true;
    m_isFeedBackLinEnable[0] = true;
    m_isFeedBackLinEnable[1] = true;
    m_isFeedBackEthernetEnable = true;

}

LIN_SST_ST *DeviceConfig::sstGetFirstNullEntry(int busIndex)
{
	for (int i = 0; i < LIN_SST_NUM; i++) {
        if (m_sysConfRead.linConf[busIndex].sst[i].id == 0)
            return &m_sysConfRead.linConf[busIndex].sst[i];
	}

	return NULL;
}

//void DeviceConfig::handleCmdResponse1(const QByteArray &raw)   //used for total packnumbers ly 2023.7.10
//{

//    myarray = QString::fromLatin1(raw.toHex(' '));
//    QString myarray1 = myarray.simplified().replace(" ", "");
//    bool ok;
//    QString myarray5 = myarray1.mid(14,2);

//    singlePackNumber = myarray5.toInt(&ok,16);

//}

//void DeviceConfig::handleCmdResponse2(const QByteArray &raw)  //used for upload ly 2023.7.10
//{

//    mRawresult = raw;
//    QString arrs = QString::fromLatin1(raw.toHex(' '));
//    QString arrs3 = arrs.replace(' ',"");
//    QString arrs4 = arrs3.mid(2,4);

//    if(mRawTitle1 == arrs4)
//    {
//        qInfo()<<"res:"<<arrs4;
//        qInfo()<<"title:"<<mRawTitle1;
//        mRawTitleEnd = arrs.mid(arrs4.size()-2,arrs4.size());

//        cv1.notify_all();
//    }



//}
////QEventLoop loop;

//void DeviceConfig::handleCmdResponse3(const QByteArray &raw)     //used for download ly 2023.7.10
//{

//    QString arr = QString::fromLatin1(raw.toHex(' '));
//    QString arr2 = arr.replace(' ',"");

//    QString arr1 = arr2.mid(0,6);

//    if(raw.isEmpty())
//        return;
//    if(mRawTitle == arr1)
//    {
//        mRawTitleEnd = arr.mid(arr.size()-2,arr.size());
//        qInfo()<<"res:"<<mRawTitleEnd;
//        cv.notify_all();
//    }

//    if (mRawTitleEnd == "ff")
//    {
//        cv2.notify_all();
//    }

//    QString myarr1 = myarray.simplified().replace(" ", "");

//    QString myarr2 = myarr1.mid(20,2);
//    bool ok;
//    responseResult = myarr2.toInt(&ok,16);
//    QString myarr3 = myarr1.mid(6,2);
//    downloadResponse = myarr3.toInt(&ok,16);

//}

//void DeviceConfig::handleCmdResponse4(const QByteArray &raw)
//{
//    QString mmstrr;
//    mmstrr.append(QString::fromLatin1(raw.toHex(' ')));
//    QString baHexStr = mmstrr.simplified().replace(" ", "");
//    baHexStr.append('\n');
//}

//void DeviceConfig::handleCmdResponse(const QByteArray &raw)
//{

//	if (isQueryResponseTimeout) {
//		return;
//	}

//	XCmdFrame frame(raw);

//    qDebug()<<QString::fromLatin1(raw.toHex(' '));
//#ifndef F_NO_DEBUG
//	qDebug() << QObject::tr("RX CMD[%1, %2] RAW = %3").\
//		arg(frame.isProtocolCommandFrame()).\
//		arg(frame.getCmdType()).\
//		arg(Utils::Base::formatByteArray(&raw));
//#endif

//	if (!frame.isValid() && (!frame.isCommandFrame())) {
//		return;
//	}

//	XCmdFrame::CommandType type = frame.getCmdType();
//	if (frame.isProtocolCommandFrame()) {
//		switch ((quint8)type) {
//			case XCmdFrame::CMD_CAN_SETFREQ:
//				{
//#ifndef F_NO_DEBUG
//					//qDebug() << QObject::tr("got CMD_CAN_SETFREQ");
//#endif
//					quint8 busType, busIndex;
//					quint16 data;
//					int rc = frame.parseCmdResponseGetFrequency(&busType, &busIndex, &data);
//					if (rc == -1)
//						break;
//#ifndef F_NO_DEBUG
//					//qDebug() << QObject::tr("busType = %1, busIndex = %2").arg(busType).arg(busIndex);
//#endif

//					if ((busType == PROTOCOL_ID_CAN1)||(busType == PROTOCOL_ID_CAN2)) {
//						m_sysConfRead.canConf[busIndex].freq = data;
//                        canConfReadOptions[busIndex] |= CanReadOptionFrequency;
//					}

//					break;
//				}
//			case XCmdFrame::CMD_CAN_SETTRMODE:
//				{
//					quint8 busIndex;
//					quint8 type, mode;

//					int rc = frame.parseCmdResponseGetCanTransCtrl(&busIndex, &type, &mode);
//					if (rc == -1)
//						break;

//#ifndef F_NO_DEBUG
//					//qDebug() << QObject::tr("get type = %1, mode = %2").arg(type).arg(mode);
//#endif

//					m_sysConfRead.canConf[busIndex].canType = type;
//					m_sysConfRead.canConf[busIndex].trcvMode = mode;
//					canConfReadOptions[busIndex] |= (CanReadOptionType|CanReadOptionTrcvMode);

//					break;
//				}
//            case XCmdFrame::CMD_CAN_SETFDOPT:
//            {
//                quint8 busType, busIndex;
//                quint8 enable = 0, brsEnable = 0, arbiRate = 0, dataRate = 0;

//                int rc = frame.parseCmdResponseGetCanFdOptions(&busType, &busIndex, &enable, &brsEnable, &arbiRate, &dataRate);
//                if (rc == -1)
//                    break;

//                m_sysConfRead.canConf[busIndex].fdEnable = enable;
//                m_sysConfRead.canConf[busIndex].fdBrsEnable = brsEnable;
//                m_sysConfRead.canConf[busIndex].fdArbiRate = arbiRate;
//                m_sysConfRead.canConf[busIndex].fdDataRate = dataRate;
//                canConfReadOptions[busIndex] |= (CanReadOptionFdOpt);

//                break;
//            }
//            case XCmdFrame::CMD_CAN_SETFDEN:
//            {
//                quint8 busType, busIndex = 0;
//                quint8 fdEnable = 0, brsEnable = 0;

//                int rc = frame.parseCmdResponseGetCanFdEnable(&busType, &busIndex, &fdEnable, &brsEnable);
//                if (rc == -1)
//                    break;

//                m_sysConfRead.canConf[busIndex].fdEnable = fdEnable;
//                m_sysConfRead.canConf[busIndex].fdBrsEnable = brsEnable;
//                canConfReadOptions[busIndex] |= (CanReadOptionFdOpt);

//                break;
//            }
//            case XCmdFrame::CMD_CAN_SETSTDBT:
//            {
//                quint16 brp = 0, sptInt = 0;
//                quint8 busType, busIndex = 0;
//                quint8 propSeg = 0, pseg1 = 0, pseg2 = 0, sjw = 0, btOpt1 = 0, btOpt2 = 0;
//                quint8 isRateSetByManual = 0;
//                quint32 bitrate = 0;

//                int rc = frame.parseCmdResponseGetCanBitTiming(&busType, &busIndex, &isRateSetByManual,
//                                                               &propSeg, &pseg1, &pseg2, &brp, &sjw,
//                                                               &bitrate, &sptInt,
//                                                               &btOpt1, &btOpt2);
//                if (rc == -1)
//                    break;

//                m_sysConfRead.canConf[busIndex].stdBt.propseg = propSeg;
//                m_sysConfRead.canConf[busIndex].stdBt.pseg1 = pseg1;
//                m_sysConfRead.canConf[busIndex].stdBt.pseg2 = pseg2;
//                m_sysConfRead.canConf[busIndex].stdBt.brp = brp;
//                m_sysConfRead.canConf[busIndex].stdBt.sjw = sjw;
//                m_sysConfRead.canConf[busIndex].stdBt.reserve1 = btOpt1;
//                m_sysConfRead.canConf[busIndex].stdBt.reserve2 = btOpt2;
//                m_sysConfRead.canConf[busIndex].isStdRateSetByManual = isRateSetByManual;
//                m_sysConfRead.canConf[busIndex].stdBt.bitrate = bitrate;
//                m_sysConfRead.canConf[busIndex].stdBt.sptInt = sptInt;

//                canConfReadOptions[busIndex] |= (CanReadOptionFdOpt);

//                break;
//            }
//            case XCmdFrame::CMD_CAN_SETFDBT:
//            {
//                quint16 brp = 0, sptInt = 0;
//                quint8 busType, busIndex = 0;
//                quint8 propSeg = 0, pseg1 = 0, pseg2 = 0, sjw = 0, btOpt1 = 0, btOpt2 = 0;
//                quint8 isRateSetByManual = 0;
//                quint32 bitrate = 0;

//                int rc = frame.parseCmdResponseGetCanBitTiming(&busType, &busIndex, &isRateSetByManual,
//                                                               &propSeg, &pseg1, &pseg2, &brp, &sjw,
//                                                               &bitrate, &sptInt,
//                                                               &btOpt1, &btOpt2);
//                if (rc == -1)
//                    break;

//                m_sysConfRead.canConf[busIndex].fdBt.propseg = propSeg;
//                m_sysConfRead.canConf[busIndex].fdBt.pseg1 = pseg1;
//                m_sysConfRead.canConf[busIndex].fdBt.pseg2 = pseg2;
//                m_sysConfRead.canConf[busIndex].fdBt.brp = brp;
//                m_sysConfRead.canConf[busIndex].fdBt.sjw = sjw;
//                m_sysConfRead.canConf[busIndex].fdBt.reserve1 = btOpt1;
//                m_sysConfRead.canConf[busIndex].fdBt.reserve2 = btOpt2;
//                m_sysConfRead.canConf[busIndex].isFDRateSetByManual = isRateSetByManual;
//                m_sysConfRead.canConf[busIndex].fdBt.bitrate = bitrate;
//                m_sysConfRead.canConf[busIndex].fdBt.sptInt = sptInt;

//                canConfReadOptions[busIndex] |= (CanReadOptionFdOpt);

//                break;
//            }
//			case XCmdFrame::CMD_LIN_SETVERSION:
//				{
//					quint8 version;
//                    quint8 busIndex = 0;

//                    int rc = frame.parseCmdResponseGetLinVersion(&busIndex, &version);
//					if (rc == -1)
//						break;
//#ifndef F_NO_DEBUG
//					qDebug() << QObject::tr("version: %1.%2").arg(version>>4).arg(version&0x0F);
//#endif

//                    m_sysConfRead.linConf[busIndex].ver = version;
//					Utils::Base::linVersion = version;
//					linConfReadOptions |= LinReadOptionVersion;
//					break;
//				}
//			case XCmdFrame::CMD_LIN_SETBAUDRATE:
//				{
//					quint32 baudrate;
//                    quint8 busIndex = 0;

//                    int rc = frame.parseCmdResponseGetBaudrate(&busIndex, &baudrate);
//					if (rc == -1)
//						break;
//#ifndef F_NO_DEBUG
//                    qDebug() << QObject::tr("LIN bus %1, baudrate: %2").\
//                                arg(busIndex).\
//                                arg(baudrate);
//#endif
//                    m_sysConfRead.linConf[busIndex].baudrate = baudrate;
//					linConfReadOptions |= LinReadOptionBaudrate;
//					break;
//				}
//			case XCmdFrame::CMD_LIN_SETAUTOCKSUM:
//				{
//					quint8 cksumEnable;
//                    quint8 busIndex = 0;

//                    int rc = frame.parseCmdResponseGetAutoChecksum(&busIndex, &cksumEnable);
//					if (rc == -1)
//						break;
//#ifndef F_NO_DEBUG
//					qDebug() << QObject::tr("checksum enable: %1").arg(cksumEnable);
//#endif
//                    m_sysConfRead.linConf[busIndex].autochksum = cksumEnable;
//					linConfReadOptions |= LinReadOptionAutoCksum;
//					break;
//				}
//            case XCmdFrame::CMD_CAN_SETTRAFFICMODE:
//            {
//                quint8 bus;
//                quint8 mode;
//                int rc = frame.parseCmdResponseGetCanTrafficMode(bus, mode);
//                if (rc < 0) {
//                    return;
//                }
//                m_sysConfRead.canConf[bus].trfcMode = mode;
//                break;
//            }
//			case XCmdFrame::CMD_LIN_SSTREPORTCFG:
//				{
//                int linBusIndex = frame.bus() - BUS_LIN_START;
//                if (m_isReportConfigDone[linBusIndex])
//						break;
//					quint8 number, enable, pid, chksum;
//					QByteArray data;
//                    quint8 busIndex = 0;
//                    int rc = frame.parseCmdResponseGetSSTConfig(&busIndex, &number, &enable, &pid, &data, &chksum);
//					if (rc == -1)
//						break;
//#ifndef F_NO_DEBUG
//                    qDebug() << QObject::tr("SST[%1]: %2,%3,%4,%5, data = %6").\
//                                arg(busIndex).\
//						arg(number).\
//						arg(enable).\
//						arg(Utils::Base::formatHexNum(pid)).\
//						arg(Utils::Base::formatHexNum(chksum)).\
//						arg(Utils::Base::formatByteArray(&data));
//#endif
//					if (number == 0xFF) {
//                        m_isReportConfigDone[linBusIndex] = true;
//                        fillSSTTable(busIndex);

//						linConfReadOptions |= LinReadOptionSST;
//						break;
//					}
//					if (pid == 0)
//						break;

//					LIN_SST_ST *pSSTEntry;
//                    if ((pSSTEntry = sstGetFirstNullEntry(busIndex)) == NULL)
//						break;
//					pSSTEntry->enable = enable;
//					pSSTEntry->id = (pid & 0x3F);
//					pSSTEntry->chksum = chksum;
//					pSSTEntry->data = data;

//					break;
//				}
//            case XCmdFrame::CMD_ISOTP_SETTX:
//            {
//                quint8 bus;
//                QByteArray data;
//                int rc = frame.parseCmdResponseGetISOTPConfData(bus, data);
//                if (rc < 0) {
//                    return;
//                }
//                //fit the data in the sysReadconf
//                parseRawToISOTPsysReadconfTransmit(bus, data);
//                break;
//            }
//            case XCmdFrame::CMD_ISOTP_SETRX:
//            {
//                quint8 bus;
//                QByteArray data;
//                int rc = frame.parseCmdResponseGetISOTPConfData(bus, data);
//                if (rc < 0) {
//                    return;
//                }
//				//fit the data in the sysReadconf
//                parseRawToISOTPsysReadconfReceive(bus, data);
//                break;
//            }
//            case XCmdFrame::CMD_ISOTP_SETFLWCTRL:
//            {
//                quint8 bus;
//                QByteArray data;
//                int rc = frame.parseCmdResponseGetISOTPConfData(bus, data);
//                if (rc < 0) {
//                    return;
//                }
//				//fit the data in the sysReadconf
//                parseRawToISOTPsysReadconfFlwCtrl(bus, data);
//                break;
//            }

//            case XCmdFrame::CMD_FLEXRAY_SETPARAM:
//            {
//                qDebug() << "flexray command response received:" << frame.data().toHex(' ').constData();

//                const QByteArray &data = frame.data();
//                if (data.isEmpty() ||
//                        ((data.at(0) != XCmdFrame::eFrPcCluster)
//                         && (data.at(0) != XCmdFrame::eFrPcNode))) {
//                    break;
//                }

////                if (data.at(0) == XCmdFrame::eFrPcCluster) {
////                    fr_ClusterParameters &cluster = m_sysConfRead.frConf.cluster;
////                    bool isOk = parseCmdResponseFrGetClusterAll(data, cluster);
////                    if (!isOk) {
////                        QLOG_WARNING() << "parseCmdResponseFrGetClusterAll parse error";
////                    }

////                    updateFr1ProtocolTableCluster(cluster);

////                } else {
////                    fr_NodeParameters &node = m_sysConfRead.frConf.node;
////                    bool isOk = parseCmdResponseFrGetNodeAll(data, node);
////                    if (!isOk) {
////                        QLOG_WARNING() << "parseCmdResponseFrGetNodeAll parse error";
////                    }

////                    updateFr1ProtocolTableNode(node);
////                }

//                break;
//            }
//		}
//#ifndef F_NO_DEBUG
//		//qDebug() << QObject::tr("canConfReadOptions[0] = %1").arg(canConfReadOptions[0]);
//#endif
//	} else {
//		switch ((quint8)type) {
//			case XCmdFrame::CMD_CFG_REQSWVER:
//				{
//					XCmdFrame frame(raw);
//					QString response = frame.handleCmdResponse(XCmdFrame::CMD_CFG_REQSWVER);
//					if (!response.isEmpty()) {
//#ifndef F_NO_DEBUG
//						qDebug() << QObject::tr("response = %1").arg(response);
//#endif
//						QString name, version;
////                        quint8 devType = AppGlobals::parseDeviceInfoString(response, name, version);
////                        if (devType != AppGlobals::eDeviceNone) {
////                            ui->lblDeviceName->setText(name);
////                            ui->lblSoftwareVersion->setText(version);
////                        }

//						//ui->m_pteDeviceInfo->appendPlainText(response);
//					}

//					break;
//				}
//			case XCmdFrame::CMD_CFG_REQSN:
//				{
//					XCmdFrame frame(raw);
//					QString response = frame.handleCmdResponse(XCmdFrame::CMD_CFG_REQSN);
//					if (!response.isEmpty()) {
//#ifndef F_NO_DEBUG
//						qDebug() << QObject::tr("response = %1").arg(response);
//#endif
//						ui->lblSerialNumber->setText(response);
//						//ui->m_pteDeviceInfo->appendPlainText(response);
//					}

//					break;
//				}
//			case XCmdFrame::CMD_CFG_REQSSBUS:
//				{
//					XCmdFrame frame(raw);

//					int rc = frame.parseCmdResponseSSBusProtocol(m_sysConfRead.protocols, CONF_PROTO_NUM);
//#ifndef F_NO_DEBUG
//					QString output;
//					for (int i = 0; i < CONF_PROTO_NUM; ++i) {
//						output += QString::number(m_sysConfRead.protocols[i], 16).toUpper();
//						output += " ";
//					}
//                    qDebug() << "protocols = " << output;
//#endif
////                    qInfo() << isBusProtocolIdxEnable(BUS_ISOTP1) << __LINE__;
////                    qInfo() << isBusProtocolIdxEnable(BUS_ISOTP2);
//                    if (isBusProtocolIdxEnable(BUS_ISOTP1)) {
//                        queryIsotpSettings(0);
//                    }

//                    if (isBusProtocolIdxEnable(BUS_ISOTP2)) {
//                        queryIsotpSettings(1);
//                    }
////                    AppGlobals::instance().setSSBusProtocol(frame.data());
//					break;
//				}
//            case XCmdFrame::CMD_CFG_FILTER:
//                {
//                    quint8 index = 0;
//                    bool enable = false;
//                    quint8 bus = 0;
//                    QByteArray data = QByteArray();

//                    if (frame.cmdId() == PROTOCOL_FILTER_MODE) {
//                        m_sysConfRead.filterMode = (FILTER_MODE)frame.parseCmdResponseFilterMode();
//                        updateFilterMode(m_sysConfRead.filterMode);
//                        return;
//                    }

//                    int rc = frame.parseCmdResponseFilterMessage(index, data);
//                    if (rc == -1) {
//                        break;
//                    }

//                    enable = data.at(1) ? 1 : 0;
//                    quint8 busnum = data.at(3);
//                    switch (busnum) {
//                    case PROTOCOL_ID_CAN1:
//                        bus = BUS_CAN1;
//                        break;
//                    case PROTOCOL_ID_CAN2:
//                        bus = BUS_CAN2;
//                        break;
//                    case PROTOCOL_ID_LIN1:
//                        bus = BUS_LIN1;
//                        break;
//                    case PROTOCOL_ID_LIN2:
//                        bus = BUS_LIN2;
//                        break;
//                    case PROTOCOL_ID_FLEXRAY:
//                        bus = BUS_FLEXRAY1;
//                        break;
//                    case PROTOCOL_ID_ALL:
//                        bus = BUS_ALL;
//                        break;
//                    default:
//                        qDebug() << "err bus id recieve";
//                        break;
//                    }

//                    m_sysConfRead.filterConf[index].enable = enable;
//                    m_sysConfRead.filterConf[index].bus = bus;
//                    m_sysConfRead.filterConf[index].data = data.right(data.size() - 4);
//                    updateFilterMessageTable(index);
//                    break;
//                }
//			case XCmdFrame::CMD_CFG_PMSG:
//				{
//					int index;
//					quint8 enable, header;
//					quint16 period, delay;
//					QByteArray data;
//					int rc = frame.parseCmdResponsePeriodicMessage(&index,
//							&enable, &period, &delay, &header, &data);
//					if (rc == -1)
//						break;

//					m_sysConfRead.periodConf[index].enable = enable;
//					m_sysConfRead.periodConf[index].period = period;
//					//m_sysConfRead.periodConf[index].delay = delay;
//                    int busIndex = XCmdFrame::getBusTypeByProtocolId(header);
//                    bool isFDEnable = false;
//                    if (IS_BUS_CAN(busIndex) && (header & PROTOCOL_ID_BIT_FD)) {
//                        isFDEnable = true;
//                    }
//                    m_sysConfRead.periodConf[index].bus = busIndex;
//                    m_sysConfRead.periodConf[index].isFD = isFDEnable;

//					m_sysConfRead.periodConf[index].data = data;

//#ifndef F_NO_DEBUG
//					//qDebug() << QObject::tr("call updatePeriodicMessageTable");
//#endif

//					updatePeriodicMessageTable(index);
//					break;
//				}
//			case XCmdFrame::CMD_CFG_PMSG_DELAY:
//				{
//					int index;
//					quint16 delay;

//					int rc = frame.parseCmdResponsePeriodicMessageDelay(&index, &delay);
//#ifndef F_NO_DEBUG
//					//qDebug() << QObject::tr("CMD_CFG_PMSG_DELAY rc = %1, delay = %2").arg(rc).arg(delay);
//#endif
//					if (rc == -1)
//						break;

//					m_sysConfRead.periodConf[index].delay = delay;
//					updatePeriodicMessageTableDelay(index);
//					break;
//                }

//            case XCmdFrame::CMD_ETHERNET_IP:
//                {
//                    quint32 ip = 0, subMask = 0, gateWay = 0;
//                    quint8 dhcp = 0;

//                    frame.parseCmdResponseGetIpSetting(ip, subMask, gateWay, dhcp);
////#ifndef F_NO_DEBUG
////                    QLOG_DEBUG() << "IP: data received" << frame.data() <<QString::number(m_sysConfRead.ethConf.ip, 16);
////#endif

//                    if (ip == 0 || subMask == 0 || gateWay == 0 ) {
//                        return;
//                    }
//                    ethConfReadOptions |= EthernetReadOptionIp;
//                    ethConfReadOptions |= EthernetReadOptionSubMask;
//                    ethConfReadOptions |= EthernetReadOptionGateWay;

//                    m_sysConfRead.ethConf.ip = ip;
//                    m_sysConfRead.ethConf.subMask = subMask;
//                    m_sysConfRead.ethConf.gateWay = gateWay;
//                    m_sysConfRead.ethConf.dhcp = static_cast<DHCP_STATE>(dhcp);

//                    break;
//                }
//            case XCmdFrame::CMD_ETHERNET_PORT:
//                {
//                    quint16 port = 0;
//                    frame.parseCmdResponseGetIpPortSetting(port);
////#ifndef F_NO_DEBUG
////                    qdebug() << "port: data received" <<  m_sysConfRead.ethConf.port;
////#endif
//                    if (port == 0) {
//                        return; //error port value
//                    }

//                    ethConfReadOptions |= EthernetReadOptionPort;
//                    m_sysConfRead.ethConf.port = port;
//                    break;
//                }
//            default:
//                break;



//		}
//	}
//}

void DeviceConfig::updateFilterMode(FILTER_MODE mode)
{
    switch (mode) {
    case DISABLED:
        ui->rb_filterDisable->setChecked(true);
        break;
    case BLACKLIST:
        ui->rb_filterBlackList->setChecked(true);
        break;
    case WHITELIST:
        ui->rb_filterWhiteList->setChecked(true);
        break;
    default:
        break;
    }
}

void DeviceConfig::queryIsotpSettings(int chn)
{
//    QByteArray raw;
//    raw = XCmdFrame::buildISOTPGetTransmitSetting(chn);
//    pro->sendMsgRaw(raw);

//    raw = XCmdFrame::buildISOTPGetReceiveSetting(chn);
//    pro->sendMsgRaw(raw);

//    raw = XCmdFrame::buildISOTPGetFlwCtrlSetting(chn);
//    pro->sendMsgRaw(raw);
}

void DeviceConfig::parseRawToISOTPsysReadconfReceive(quint8 bus, QByteArray &data)
{
    int idx = 0;
    if (bus == BUS_CAN2) {
        idx = 1;
    }
	
    if (data.size() < 5) {
        return;
    }

    //#1.parse XX
    //#2.parse id
    //#3.parse extendid
    quint8 XX = 0;
    quint32 id = 0;
    quint8 extId = 0;
    quint16 tmp_id;
    quint32 idMask = 0;
    quint16 tmp_idMask = 0;
    quint8 extId_Mask = 0;

    //XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    QDataStream strm(data);
    strm >> XX;

    switch (data.size() - 1) {
    case 4:
        //ID1 ID2 ID1m ID2m
        strm >> tmp_id;
        strm >> tmp_idMask;
        idMask = tmp_idMask;
        id = tmp_id;
        break;
    case 6:
        //ID1 ID2 XD ID1m ID2m XDm
        strm >> tmp_id >> extId >> tmp_idMask >> extId_Mask ;
        id = tmp_id;
        idMask = tmp_idMask;
        break;
    case 8:
        //ID1 ID2 ID3 ID4 ID1m ID2m ID3m ID4m
        strm  >> id >> idMask;
        break;
    case 10:
        //ID1 ID2 ID3 ID4 xd ID1m ID2m ID3m ID4m xdm
        strm >> id >> extId >> idMask >> extId_Mask;
        break;
    default:
        return;
    }

    if (IS_EXTENDED(id)) {
        CLEAR_BIT(id, 31);
    }

    m_sysConfRead.isotpConf[idx].RxRevID = id;
    m_sysConfRead.isotpConf[idx].RxRevExtendedID = extId;
    m_sysConfRead.isotpConf[idx].RxRevExtendedIDIncluded = XX & (0x01 << 2);
    m_sysConfRead.isotpConf[idx].RxRevIDMask = idMask;
    m_sysConfRead.isotpConf[idx].RxRevExtendedIDMask = extId_Mask;
    m_sysConfRead.isotpConf[idx].RxRevExtendedIDMaskIncluded = XX & (0x01 << 2);
    m_sysConfRead.isotpConf[idx].RxRevSendFlwCtrlFrmFF = true;
    m_sysConfRead.isotpConf[idx].RxRevDisOnlyISOTPFrame = XX & 0x01;
}

void DeviceConfig::parseRawToISOTPsysReadconfFlwCtrl(quint8 bus, QByteArray &data)
{
    int idx = 0;
    if (bus == BUS_CAN2) {
        idx = 1;
    }
    if (data.size() < 5) {
        return;
    }

    quint8 XX;
    quint8 YY;
    quint8 ZZ;    
    quint32 id = 0;
    quint8 extId = 0;
    quint16 tmp_id;
    quint32 idMask = 0;
    quint16 tmp_idMask = 0;
    quint8 extId_Mask = 0;

    //#1.parse XX YY ZZ
    //#2.parse id
    //#3.parse extendid

    //XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    QDataStream strm(data);
    strm >> XX >> YY >> ZZ;

    switch (data.size() - 3) {
    case 2:
        //ID1 ID2
        strm >> tmp_id;
        id = tmp_id;
        break;
    case 3:
        //ID1 ID2 xd
        strm >> tmp_id >> extId;
        id = tmp_id;
        m_sysConfRead.isotpConf[idx].RxFlwCtrlExtendedIdIncluded = true;
        break;
    case 4:
        //ID1 ID2 ID3 ID4
        strm >> id;
        break;
    case 5:
        //ID1 ID2 ID3 ID4 xd
        strm >> id >> extId;
        m_sysConfRead.isotpConf[idx].RxFlwCtrlExtendedIdIncluded = true;
        break;
    default:
        return;
    }

    if (IS_EXTENDED(id)) {
        CLEAR_BIT(id, 31);
    }

    m_sysConfRead.isotpConf[idx].RxFlwCtrlCanId = id;
    m_sysConfRead.isotpConf[idx].RxFlwCtrlExtendedId = extId;
    m_sysConfRead.isotpConf[idx].RxFlwCtrlPadWith00 = XX & 0x01;
    m_sysConfRead.isotpConf[idx].RxFlwCtrlFlowStatus = XX & (0x01 << 2);
    m_sysConfRead.isotpConf[idx].RxFlwCtrlBlockSize = YY;
    m_sysConfRead.isotpConf[idx].RxFlwCtrlSTmin = ZZ;
}

void DeviceConfig::parseRawToISOTPsysReadconfTransmit(quint8 bus, QByteArray &data)
{
    int idx = 0;
    if (bus == BUS_CAN2) {
        idx = 1;
    }
    if (data.size() < 4) {
        return;
    }
	
    quint8 XX;
    quint8 YY;

    QDataStream strm(data);
    strm >> XX >> YY;
    //#1.parse XX
    //#2.parse YY
    //#3.parse id
    //#4.parse extendid

    quint32 id = 0;
    quint8 extId = 0;
    quint16 tmp_id;
    switch (data.size() - 2) {
    case 2:
        strm >> tmp_id;
        id = tmp_id;
        break;
    case 3:
        strm >> tmp_id;
        strm >> extId;
        id = tmp_id;
        break;
    case 4:
        strm >> id;
        break;
    case 5:
        strm >> id;
        strm >> extId;
        break;
    default:
        return;
    }

    m_sysConfRead.isotpConf[idx].TxPadWith00 = XX & 0x01;
    m_sysConfRead.isotpConf[idx].TxOverridSTmin = XX & (0x01<<1);
    m_sysConfRead.isotpConf[idx].TxIncludeExtendedID = XX & (0x01 << 2);
    m_sysConfRead.isotpConf[idx].TxDisISOTPFrameOnly = XX & (0x01 << 3);
    m_sysConfRead.isotpConf[idx].TxStminValue = YY;

    if (IS_EXTENDED(id)) {
        CLEAR_BIT(id, 31);
    }

    m_sysConfRead.isotpConf[idx].TxRevFlowCtrlCanId = id;
    m_sysConfRead.isotpConf[idx].TxRevFlowCtrlExtendedID = extId;

#ifndef F_NO_DEBUG
qDebug() << "m_sysConfRead.isotpConf[idx].TxPadWith00"<<m_sysConfRead.isotpConf[idx].TxPadWith00 << "\n"
        << "m_sysConfRead.isotpConf[idx].TxOverridSTmin"<<m_sysConfRead.isotpConf[idx].TxOverridSTmin << "\n"
        << "m_sysConfRead.isotpConf[idx].TxIncludeExtendedID"<<m_sysConfRead.isotpConf[idx].TxIncludeExtendedID << "\n"
        << "m_sysConfRead.isotpConf[idx].TxDisISOTPFrameOnly"<<m_sysConfRead.isotpConf[idx].TxDisISOTPFrameOnly << "\n"
        << "m_sysConfRead.isotpConf[idx].TxStminValue"<<m_sysConfRead.isotpConf[idx].TxStminValue << "\n"
        << "m_sysConfRead.isotpConf[idx].TxRevFlowCtrlCanId"<<m_sysConfRead.isotpConf[idx].TxRevFlowCtrlCanId << "\n"
        << "m_sysConfRead.isotpConf[idx].TxRevFlowCtrlExtendedID"<<m_sysConfRead.isotpConf[idx].TxRevFlowCtrlExtendedID << "\n";
#endif
}

bool DeviceConfig::isBusProtocolIdxEnable(quint8 protocolIdx)
{
	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		if (m_sysConfRead.protocols[i] == XBusFrame::getBusTypeValue(protocolIdx))
			return true;
	}
	return false;
}

bool DeviceConfig::isBusProtocolEnable(quint8 *protocols, quint8 protocol)
{
	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		if (protocols[i] == protocol)
			return true;
	}

	return false;
}

void DeviceConfig::removeBusProtocol(quint8 *protocols, quint8 protocol)
{
    for (int i = 0; i < CONF_PROTO_NUM; ++i) {
        if (protocols[i] == protocol) {
            protocols[i] = 0;
        }
    }
}

int DeviceConfig::addBusProtocol(quint8 *protocols, quint8 protocol)
{
	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		if (protocols[i] == protocol)
			return 0;
	}

	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		if (protocols[i] == 0) {
			protocols[i] = protocol;
			return 1;
		}
	}

	return -1;
}


void DeviceConfig::fillInterfaceTableWidget()
{
	QString name;

	ui->tblInfWidget->resizeColumnsToContents();

	QFont font = ui->tblInfWidget->horizontalHeader()->font();
	font.setBold(true);
	ui->tblInfWidget->horizontalHeader()->setFont(font);
	ui->tblInfWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
	ui->tblInfWidget->horizontalHeader()->resizeSection(0, 200);

	for(int i = 0; i < ui->tblInfWidget->rowCount(); i++) {
		if (i < hwInterfacesList.count()) {
			name = hwInterfacesList.at(i);
			if(!interfaceIsAvail(name))
				continue;

			ui->tblInfWidget->item(i, 0)->setText(name);
		}
	}	
    setTableStyle(ui->tblInfWidget);
}

void DeviceConfig::initFilterTable()
{
    QStringList tblHeader;
    tblHeader<<"Enable"<<"Bus"<<"ID"<<"Mask";
    ui->tblFilter->setColumnCount(FILTER_CONF_ST::COL_COUNT);
    ui->tblFilter->setHorizontalHeaderLabels(tblHeader);
    ui->tblFilter->setColumnWidth(FILTER_CONF_ST::COL_ENABLE, 80);
    ui->tblFilter->setColumnWidth(FILTER_CONF_ST::COL_BUS, 80);
    ui->tblFilter->setColumnWidth(FILTER_CONF_ST::COL_ID, 80);
    ui->tblFilter->setColumnWidth(FILTER_CONF_ST::COL_MASK, 200);
    setTableStyle(ui->tblFilter);
    ui->tblFilter->verticalHeader()->setMinimumWidth(25);
}

void DeviceConfig::initPMSGTable()
{
	QStringList tblHeader;
    tblHeader<<"Enable"<<"Delay"<<"Period"<<"Frame Type"<<"BRS"<<"ID"<<"Data";
    ui->tblPeriodicMsg->horizontalHeader()->setMinimumSectionSize(20);
	ui->tblPeriodicMsg->setColumnCount(PERIOD_CONF_ST::COL_COUNT); 
	ui->tblPeriodicMsg->setHorizontalHeaderLabels(tblHeader);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_ENABLE, 60);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_DELAY, 60);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_PERIOD, 60);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_BUS, 55);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_FORMAT, 85);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_BRS, 40);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_ID, 70);
    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_DATA, 220);
    setTableStyle(ui->tblPeriodicMsg);
    QFont font;
    font.setFamily("等线");
    font.setPointSize(9);
    ui->tblPeriodicMsg->setFont(font);
    ui->tblPeriodicMsg->horizontalHeader()->setStyleSheet("font-family:等线; font:9pt;");
    ui->tblPeriodicMsg->verticalHeader()->setStyleSheet("font-family:等线; font:9pt;");

}

void DeviceConfig::addRow(QTableWidget *tableWidget, int colCount)
{
	int row = tableWidget->rowCount();
	tableWidget->insertRow(row);
    QFont font;
    font.setFamily("等线");
    font.setPointSize(8);
#define TBL_ADDITEM(r, c, n) \
	QTableWidgetItem *item##n = new QTableWidgetItem;\
    item##n->setTextAlignment(Qt::AlignCenter);\
    item##n->setFont(font);\
	tableWidget->setItem(r, c, item##n);

	for (int col = 0; col < colCount; col++) {
		TBL_ADDITEM(row, col, col);
        if (col == 6)
        {
            tableWidget->item(row,col)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        }
		//tableWidget->item(row, col)->setBackground(QColor(227,235,242));
	}

	tableWidget->setCurrentItem(tableWidget->item(0, 0));
}

void DeviceConfig::addRow1(QTableWidget *tableWidget, int colCount)
{
    int row = tableWidget->rowCount();
    tableWidget->insertRow(row);
    QFont font;
    font.setFamily("等线");
    font.setPointSize(8);
#define TBL_ADDITEM(r, c, n) \
    QTableWidgetItem *item##n = new QTableWidgetItem;\
    item##n->setTextAlignment(Qt::AlignCenter);\
    item##n->setFont(font);\
    tableWidget->setItem(r, c, item##n);

    for (int col = 0; col < colCount; col++) {
        TBL_ADDITEM(row, col, col);
        if (col == 3)
        {
            tableWidget->item(row,col)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        }
        //tableWidget->item(row, col)->setBackground(QColor(227,235,242));
    }

    tableWidget->setCurrentItem(tableWidget->item(0, 0));
}


void DeviceConfig::resetFilterTblRow(int row)
{
    if (row > ui->tblFilter->rowCount()) {
        return;
    }

    setTableCheckBoxStatus(row, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter, false);
    ui->tblFilter->item(row, FILTER_CONF_ST::COL_ID)->setText("0");

    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblFilter->cellWidget(row, FILTER_CONF_ST::COL_BUS));
    combox->setCurrentIndex(0);

    ui->tblFilter->item(row, FILTER_CONF_ST::COL_MASK)->setText("");
}

void DeviceConfig::resetFilterTable()
{
    ui->tblFilter->setRowCount(0);
    ui->tblFilter->clearContents();
}


void DeviceConfig::resetPMSGTblRow(int row)
{
	if (row >= ui->tblPeriodicMsg->rowCount()) //{
		return;
    setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, false);
	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->setText("0");
//    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_BUS));
//	combox->setCurrentIndex(0);
    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_FORMAT));
    combox->setCurrentIndex(0); 
    setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg, false);
//    ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_BRS)->setFlags(ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_BRS)->flags() & ~Qt::ItemIsEditable);
	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText("");
	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->setText("");
	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->setText("0");
}

void DeviceConfig::resetPeriodicMessageTable()
{
	ui->tblPeriodicMsg->setRowCount(0);
	ui->tblPeriodicMsg->clearContents(); 
}

void DeviceConfig::updateFilterMessageTable(int row)
{
    FILTER_CONF_ST &conf = m_sysConfRead.filterConf[row];
    createTableCheckBox(row, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter, conf.enable);

    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblFilter->cellWidget(row, FILTER_CONF_ST::COL_BUS));
    combox->setCurrentIndex(conf.bus);

    XBusFrame frame(conf.bus, false, false, false, false, conf.data);
    if (frame.isValid()) {
        ui->tblFilter->item(row, FILTER_CONF_ST::COL_ID)->setText(Utils::Base::formatHexNum(frame.id()));
        ui->tblFilter->item(row, FILTER_CONF_ST::COL_MASK)->setText(Utils::Base::formatByteArray(&frame.payload().remove(0, 1)));
    }

    timer.stop();
    timer.start(2000);
}

void DeviceConfig::updatePeriodicMessageTable(int row)
{
	PERIOD_CONF_ST &conf = m_sysConfRead.periodConf[row];
    createTableCheckBox(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, conf.enable);
	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->setText(QString::number(conf.period));
//    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_BUS));
//    combox->setCurrentIndex(conf.bus);
    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_FORMAT));
    combox->setCurrentIndex(conf.isFD ? 1 : 0);
    XBusFrame frame(conf.bus, false, false, false, false, conf.data);
	if (frame.isValid()) { // at least pid included
		ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText(Utils::Base::formatHexNum(frame.id()));
		ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->setText(Utils::Base::formatByteArray(&frame.payload()));
	}

	timer.stop();
	timer.start(2000);
}

void DeviceConfig::updatePeriodicMessageTableDelay(int row)
{
	PERIOD_CONF_ST &conf = m_sysConfRead.periodConf[row];

	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->setText(QString::number(conf.delay));
}

void DeviceConfig::fillFilterMessageTable()
{
    for (int row = 0; row < FILTER_MSG_NUM; row++) {
        addRow(ui->tblFilter, FILTER_CONF_ST::COL_COUNT);
        FILTER_CONF_ST &conf = m_sysConfRead.filterConf[row];
        createTableCheckBox(row, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter, conf.enable);
        QComboBox *combox = new QComboBox();
        QStringList l = XCmdFrame::getPhyBusTypeDescriptions();
        foreach (QString bus, l) {
            combox->addItem(bus);
        }

        combox->setStyleSheet("background-color: white");
        combox->setCurrentIndex(conf.bus);
        ui->tblFilter->setCellWidget(row, FILTER_CONF_ST::COL_BUS, (QWidget *)combox);

        XBusFrame frame(conf.bus, false, false, false, false, conf.data);
        if (frame.isValid()) { // at least pid included
            ui->tblFilter->item(row, FILTER_CONF_ST::COL_ID)->setText(Utils::Base::formatHexNum(frame.id()));
            qDebug() << "filter received:" << frame.payload();
            ui->tblFilter->item(row, FILTER_CONF_ST::COL_MASK)->setText(Utils::Base::formatByteArray(&frame.payload()));
        }
    }
}

//读取下位机数据显示
void DeviceConfig::fillPeriodicMessageTable()
{
    /// @date: 2023.10.24 change by ly
    /// @brief:wizbus4 changed
    QString curDevName = ui->availableDevice->currentText();
    QString m_curVirtulChannel =  ui->curchannel->currentText();
    ConnObject &con = AppSingleton<ConnObject>::instance();
    QString m_curChannel = con.getRealName(m_curVirtulChannel);


    PROTOCOL_T m_curProtocal = PROTOCOL_T::BusCAN;
    RxDataMessage m_rxData ={0};
    m_rxData.m_Id.canId = NULL;
////    m_rxData.data = {""};
//    m_rxData.dataLeng = 0;
//    m_rxData.data = NULL;
////    memcpy(m_rxData.data,"\0",m_rxData.dataLeng);
//    m_rxData.m_Id.canId = NULL;
//    m_rxData.option.CanOption.option = 0;  //brs

    unsigned char m_enable = 0;
    unsigned short m_cycle = 0;
    unsigned short m_delay = 0;
    unsigned char m_brs  = 0;

    for (int row = 0; row < PERIOD_MSG_NUM; row++)
    {
        int m_result = wbGetCycleMsgInHw((const wb_int8_t *)m_curChannel.toUtf8().constData(),
                                row,
//                                &m_curProtocal,
//                                &m_curchannel,
                                &m_enable,
                                &m_cycle,
                                &m_delay,
                                &m_rxData
                                );
        if (m_result != 0)
        {
            m_rxData ={0};
            m_rxData.m_Id.canId = NULL;
            m_enable = 0;
            m_cycle = 0;
            m_delay = 0;
            m_brs  = 0;
        }

        if (ui->tblPeriodicMsg->rowCount() <16)
        {
            addRow(ui->tblPeriodicMsg, PERIOD_CONF_ST::COL_COUNT);
        }

//        ui->curchannel->setCurrentText(m_curChannel);
//        ui->tblPeriodicMsg->setRowHeight(row,60);
		PERIOD_CONF_ST &conf = m_sysConfRead.periodConf[row];
//        createTableCheckBox(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, conf.enable);
//		ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->setText(QString::number(conf.period));
//		ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->setText(QString::number(conf.delay));
        createTableCheckBox(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, m_enable);
        ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->setText(QString::number(m_cycle));
        ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->setText(QString::number(m_delay));
        QComboBox *combox1 = new QComboBox();//内存泄露 移到16行内部
//        QStringList l = XCmdFrame::getPhyBusTypeDescriptions();
        QStringList ll = {"CAN","ISO15765","LIN","FLEXRAY","ETHERNET","GLOBAL","UNKNOWN"};
        foreach (QString bus, ll)
        {
            /// @date: 2023.01.28 change by mahg
            /// @brief:周期消息中取消flexray和all选项
            QString str=bus.toLower();
            if(str.contains("can")||str.contains("lin"))
                combox1->addItem(bus);
        }
        QFont font;
        font.setFamily("等线");
        font.setPointSize(8);
        combox1->setFont(font);
//        combox1->view()->setFont(font);
////		combox->setStyleSheet("background-color: white");  //导致非扁平化
//        combox1->setCurrentIndex(conf.bus);
//        ui->tblPeriodicMsg->setCellWidget(row, PERIOD_CONF_ST::COL_BUS, (QWidget *)combox1);

        QComboBox *combox = new QComboBox();//内存泄露
        QStringList l = XBusFrame::getFormatStrings(conf.bus);

        foreach (const QString s, l) {
            combox->addItem(s);
        }

        combox->setFont(font);
//        combox->setStyleSheet("background-color: white;font-family:等线；font:6pt");
        combox->view()->setFont(font);
        int m_type = (m_rxData.option.CanOption.option & 0x80)>>7;
        combox->setCurrentIndex(m_type);
        ui->tblPeriodicMsg->setCellWidget(row, PERIOD_CONF_ST::COL_FORMAT, (QWidget *)combox);

//        if (!AppGlobals::instance().isFDSupport()) {
//            combox->setDisabled(true);
//        }

        m_brs = (m_rxData.option.CanOption.option & 0x40)>>6;
        if (combox->currentIndex() == 1)
        {
            createTableCheckBox(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg, m_brs);
            qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(row,4)->children().at(0))->setEnabled(true);
        }
        else
        {
            createTableCheckBox(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg, false);
            qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(row,4)->children().at(0))->setEnabled(false);
        }

        connect(combox, QOverload<int>::of(&QComboBox::currentIndexChanged),//只执行一次
                        this, &DeviceConfig::onComboBoxIndexChanged);
        bool o = true;
        if (m_curChannel.mid(0,3) == "CAN")
        {
//            if (m_rxData.m_Id.canId == 0)
//            {
//                ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText("");
//            }
//            else
//            {
            ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText(QString::number(m_rxData.m_Id.canId,16));
//            }
        }
        if (m_curChannel.mid(0,3) == "LIN")
        {
            ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText(QString::number(m_rxData.m_Id.linId.linId,16));
        }

        int m_len = m_rxData.dataLeng;
        QString m_data = QByteArray((char *)m_rxData.data,m_len).toHex();


        ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->setText(m_data);
//        XBusFrame frame(conf.bus, false, false, false, false, conf.data);
//		if (frame.isValid()) { // at least pid included
//			ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText(Utils::Base::formatHexNum(frame.id()));
//			ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->setText(Utils::Base::formatByteArray(&frame.payload()));
//		}

	}

}

void DeviceConfig::feedBackFilterMessageTable()
{
    QByteArray raw = QByteArray();

    if (ui->rb_filterDisable->isChecked()) {
        m_sysConfWrite.filterMode = DISABLED;
    } else if (ui->rb_filterWhiteList->isChecked()) {
        m_sysConfWrite.filterMode = WHITELIST;
    } else if (ui->rb_filterBlackList->isChecked()) {
        m_sysConfWrite.filterMode = BLACKLIST;
    }

    if (m_sysConfWrite.filterMode != m_sysConfRead.filterMode) {
        QByteArray raw = XCmdFrame::buildCanCmdSetFilterMode(m_sysConfWrite.filterMode);
        if (!raw.isEmpty()) {
//            pro->sendMsgRaw(raw);
        }
    }

    for (int row = 0; row < FILTER_MSG_NUM; row++) {
        FILTER_CONF_ST &confRead = m_sysConfRead.filterConf[row];

        FILTER_CONF_ST &confWrite = m_sysConfWrite.filterConf[row];//将要写入的数据
        confWrite.enable = getTableCheckBoxStatus(row, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter);

        QComboBox *cb = qobject_cast<QComboBox *>(ui->tblFilter->cellWidget(row, FILTER_CONF_ST::COL_BUS));
        confWrite.bus = cb->currentIndex();

        confWrite.data.clear();
        QString idStr = ui->tblFilter->item(row, FILTER_CONF_ST::COL_ID)->text();
        //qDebug() << "id:" << idStr;
        if (!idStr.isEmpty()) {
            quint32 id = Utils::Base::parseHexStringToNum(idStr);
            confWrite.data.append(XBusFrame::buildIdArray(id, confWrite.bus));
        }
        char busMask = 0xf8;
        confWrite.data.append(busMask);

        QString dataStr = ui->tblFilter->item(row, FILTER_CONF_ST::COL_MASK)->text();
        confWrite.data.append(Utils::Base::hexString2ByteArray(dataStr));

#ifndef F_NO_DEBUG
        qDebug() << QObject::tr("FILTER: enable = %1, bus = %2, data = %3").\
            arg(confWrite.enable).\
            arg(confWrite.bus).\
            arg(confWrite.data.toHex().constData());
#endif

        raw.clear();

        if (!confWrite.data.isEmpty() && idStr != "0" && idStr != "") {
            if ((confRead.enable != confWrite.enable) || (confRead.bus != confWrite.bus) || (confRead.data != confWrite.data)) {

                raw = XCmdFrame::buildCfgCmdSetFilterMessage(row, confWrite.enable, confWrite.bus, confWrite.data);
//                pro->sendMsgRaw(raw);

            }
        } else {
            if (confRead.data.isEmpty()) {
#ifndef F_NO_DEBUG
                qDebug() << QObject::tr("row %1 to be deleted, call cmd sender to update").arg(row);
#endif
                raw = XCmdFrame::buildCfgCmdFilterMessageDelete(row);
//                pro->sendMsgRaw(raw);
            }

        }
    }
}

//写入下位机
void DeviceConfig::feedbackPeriodicMessageTable()
{
    QString curDevName = ui->availableDevice->currentText();

    QString m_curVirtulChannel =  ui->curchannel->currentText();
    ConnObject &con = AppSingleton<ConnObject>::instance();
    QString m_curChannel = con.getRealName(m_curVirtulChannel);

    TxDataMessage m_message;
    PROTOCOL_T m_protocol;
    unsigned char m_bool;
    unsigned short m_cycle;
    unsigned short m_delay = 0;
    unsigned char m_brs;


	QByteArray raw = QByteArray();

    for (int row = 0; row < PERIOD_MSG_NUM; row++)
    {
        PERIOD_CONF_ST &confRead = m_sysConfRead.periodConf[row];// 多余部分删除
		PERIOD_CONF_ST &confWrite = m_sysConfWrite.periodConf[row];

//        confWrite.enable = getTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg)?1:0;
        m_bool = getTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg)?1:0;
//		confWrite.enable = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ENABLE)->checkState()?1:0;
//		confWrite.period = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->text().toInt();
        m_cycle = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->text().toInt();
//		confWrite.delay = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->text().toInt();
        m_delay = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->text().toInt();

//        QComboBox *cb = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_BUS));
//        confWrite.bus = cb->currentIndex();
//        if (cb->currentIndex() == 0)
//        {
//            m_protocol = Protocol_T::CAN;
//        }
//        if (cb->currentIndex() == 1)
//        {
//            m_protocol = Protocol_T::LIN;
//        }
        QComboBox *cb1 = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_FORMAT));
        confWrite.isFD = cb1->currentIndex() ? true : false;

//        if (cb->currentIndex() == 0)
//        {
//            m_message.option.CanOption.option = 0;
//        }

        m_brs = getTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg)?1:0;

        if (cb1->currentIndex() == 1 && m_brs)  //can默认不带brs   改三目运算
        {
            m_message.option.CanOption.option = 0xC0;
        }
        else if (cb1->currentIndex() ==0  && m_brs)
        {
             m_message.option.CanOption.option = 0x40;
        }
        else if (cb1->currentIndex() == 1 && !m_brs)
        {
            m_message.option.CanOption.option = 0x80;
        }
        else
        {
            m_message.option.CanOption.option = 0;
        }

		confWrite.data.clear();
		QString idStr = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text();
        bool o =true;
        if (m_curChannel.mid(0,3) == "CAN")
        {
            m_message.m_Id.canId = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text().mid(2,-1).toUInt(&o,16);
        }
        if (m_curChannel.mid(0,3) == "LIN")
        {
            m_message.m_Id.linId.linId = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text().mid(2,-1).toUInt(&o,16);
        }

        if (!idStr.isEmpty()) {  //删除
			quint32 id = Utils::Base::parseHexStringToNum(idStr);
            confWrite.data.append(XBusFrame::buildIdArray(id, confWrite.bus));
		}

        QString da = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text().replace(" ","");
        QByteArray dataStr = QByteArray::fromHex(da.toLatin1());
        m_message.data = (unsigned char*)(dataStr.data());
        QString m_data = QString((char *)m_message.data);// 重复

        m_message.dataLen = dataStr.size();
//		confWrite.data.append(Utils::Base::hexString2ByteArray(dataStr));
        if(cb1->currentIndex() == 0 && m_data.size()>8)
        {
            if (isChinese)
            {
               AppMessageBox::warning(this,"长度错误","输入长度超过8字节",{"确定"});
            }
            else
            {
               AppMessageBox::warning(this,"Lenght Error","The data lenght is not valid while exceeding 8 bytes.");
            }
            continue;
        }
        if(cb1->currentIndex() == 1 )
        {
            int m_dataLen = m_data.size();
            QVector<int> a = {0,1,2,3,4,5,6,7,8,12,16,24,32,48,64};

            if (!a.contains(m_dataLen))
            {
                if (isChinese)
                {
                   AppMessageBox::warning(this,"长度错误","输入长度不符合CAN FD标准。",{"确定"});
                }
                else
                {
                   AppMessageBox::warning(this,"Lenght Error","The data lenght is not valid while using CAN FD.");
                }
                continue;
            }
        }

//        if (ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text().isEmpty()
//                || ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text().isEmpty()
//                || ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text().toInt() == 0
//                || ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text().toInt() == 0)
//        if (idStr.isEmpty()
//                || m_data.isEmpty()
//                || idStr == "0"
//                || m_data == "0")
//        {
//            wbRemoveCycleMessage(curDevName.toUtf8().constData(),row);
//            continue;
//        }



        //设定周期性消息
        wbSetCycleMsgInHw(m_curChannel.toUtf8().constData(),

//                                m_protocol, //协议
//                                m_curChannel,//消息发送通道
                                row,  //index
                                m_cycle,//消息周期，ms，flexray消息此参数无用
                                m_delay,//消息延迟，ms，flexray消息此参数无用
                                &m_message//消息内容
                             );

        //使能周期性消息
        wbEnableCycleMsgInHw(m_curChannel.toUtf8().constData(),
                            row,
                            m_bool
                            );

//删除

		raw.clear();

        if (!confWrite.data.isEmpty() && idStr != "0" && idStr != "")
        {
			// update delay time
            if (confRead.delay != confWrite.delay)
            {
				raw = XCmdFrame::buildCfgCmdSetPeriodicMessageDelay(row, confWrite.delay);
//				pro->sendMsgRaw(raw);
			}

			if ((confRead.period != confWrite.period)
					//|| (confRead.delay != confWrite.delay)
                    || (confRead.bus != confWrite.bus)
                    || (confRead.isFD != confWrite.isFD)
                    || (confRead.data != confWrite.data))
            {
				raw = XCmdFrame::buildCfgCmdSetPeriodicMessage(row, confWrite.enable, confWrite.period, 
                        confWrite.delay, confWrite.bus, confWrite.data, confWrite.isFD);
//				pro->sendMsgRaw(raw);

				/*
				   if (!confWrite.enable) {
				   raw = XCmdFrame::buildCfgCmdPeriodicMessageEnable(row, !confWrite.enable);
				   pro->sendMsgRaw(raw);
				   }
				   */
            }
            else if (confRead.enable != confWrite.enable)
            {
				raw = XCmdFrame::buildCfgCmdPeriodicMessageEnable(row, confWrite.enable);
//				pro->sendMsgRaw(raw);
			}
        }
        else
        {
            if (!confRead.data.isEmpty())
            {
				raw = XCmdFrame::buildCfgCmdPeriodicMessageDelete(row);
//				pro->sendMsgRaw(raw);
			}

		}	

		//if (!raw.isEmpty()) pro->sendMsgRaw(raw);
	}
}

void DeviceConfig::initSSTTable(int busIndex)
{
    QTableWidget *tableWidget = ui->tblLIN1SST;// busIndex?ui->tblLIN2SST:ui->tblLIN1SST;

	QStringList tblHeader;
    tblHeader<<"Enable"<<"ID"<<"Checksum"<<"Data";
    tableWidget->setColumnCount(LIN_SST_ST::COL_COUNT);
    tableWidget->setHorizontalHeaderLabels(tblHeader);
    tableWidget->setColumnCount(4);
    tableWidget->setRowCount(16);
    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_ENABLE, 80);
    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_ID, 50);
    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_CKSUM, 90);
    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_DATA, 220);
    setTableStyle(tableWidget);
    for (int i =0;i<16;i++)
    {
        addRow1(tableWidget,LIN_SST_ST::COL_COUNT);
    }

}

void DeviceConfig::resetSSTTableRow(int busIndex, int row)
{
    QTableWidget *tableWidget = ui->tblLIN1SST;// busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
//    tableWidget->setRowCount(0);
    createTableCheckBox(row,LIN_SST_ST::COL_ENABLE, tableWidget, false);
//    tableWidget->setItem(row,1,new QTableWidgetItem(tr("%1").arg("")));
//    tableWidget->item(row, LIN_SST_ST::COL_ENABLE)->setCheckState(Qt::Unchecked);
    tableWidget->item(row, LIN_SST_ST::COL_ID)->setText("");
    createTableCheckBox(row, LIN_SST_ST::COL_CKSUM, tableWidget, ui->ckAutoCksum->isChecked());
//    tableWidget->item(row, LIN_SST_ST::COL_PID)->setText("");
//    tableWidget->setItem(row,3,new QTableWidgetItem(tr("%1").arg("")));
    tableWidget->item(row, LIN_SST_ST::COL_DATA)->setText("");
}

void DeviceConfig::resetSSTTable(int busIndex)
{
    QTableWidget *tableWidget =ui->tblLIN1SST;// busIndex?ui->tblLIN2SST:ui->tblLIN1SST;

    tableWidget->setRowCount(0);
    tableWidget->clearContents();
}

void DeviceConfig::updateSSTTable(int busIndex, int row)
{
    QTableWidget *tableWidget = busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
    if ((row >= tableWidget->rowCount())
			|| (row >= LIN_SST_NUM))
		return;
    LIN_SST_ST &conf = m_sysConfRead.linConf[busIndex].sst[row];
    setTableCheckBoxStatus(row, LIN_SST_ST::COL_ENABLE, tableWidget, conf.enable);
//    tableWidget->item(row, LIN_SST_ST::COL_ENABLE)->setCheckState(conf.enable?Qt::Checked:Qt::Unchecked);
    tableWidget->item(row, LIN_SST_ST::COL_ID)->setText(Utils::Base::formatHexNum(conf.id));
	//quint8 pid = XBusFrame::linCalculateIdParity(conf.id);
    //tableWidget->item(row, LIN_SST_ST::COL_PID)->setText(Utils::Base::formatHexNum(pid));
    tableWidget->item(row, LIN_SST_ST::COL_CKSUM)->setText(Utils::Base::formatHexNum(conf.chksum));
    tableWidget->item(row, LIN_SST_ST::COL_DATA)->setText(Utils::Base::formatByteArray(&conf.data));

}


void DeviceConfig::fillSSTTable(int busIndex)
{
    QTableWidget *tableWidget = busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
	for (int row = 0; row < LIN_SST_NUM; row++) {
        LIN_SST_ST &conf = m_sysConfRead.linConf[busIndex].sst[row];
		if (conf.id == 0) {
			break;
		}
        addRow1(tableWidget, LIN_SST_ST::COL_COUNT);
        resetSSTTableRow(busIndex,row);
//        QTableWidgetItem *item = tableWidget->item(row, LIN_SST_ST::COL_PID);
//		item->setFlags(item->flags() ^ Qt::ItemIsEditable);
//		item->setData(Qt::BackgroundRole, QBrush(Qt::lightGray));
        updateSSTTable(busIndex, row);
	}
}

/*
   static LIN_SST_ST *getSSTEntry(quint8 id, LIN_SST_ST *sstArray)
   {
   for (int i = 0; i < LIN_SST_NUM; i++) {
   if (sstArray[i].id == id)
   return &sstArray[i];
   }

   return NULL;
   }
   */

void DeviceConfig::feedbackSSTTable(int busIndex)
{
	QString s;
	QByteArray raw;
    QTableWidget *tableWidget = busIndex?ui->tblLIN2SST:ui->tblLIN1SST;

    for (int row = 0; row < tableWidget->rowCount(); row++) {
        LIN_SST_ST &confWrite = m_sysConfWrite.linConf[busIndex].sst[row];

        confWrite.enable = getTableCheckBoxStatus(row, LIN_SST_ST::COL_ENABLE, tableWidget)?1:0;
        s = tableWidget->item(row, LIN_SST_ST::COL_ID)->text();
		if (!s.isEmpty()) {
			confWrite.id = Utils::Base::parseHexStringToNum(s);
		}
		/*
		   s = ui->tblSST->item(row, LIN_SST_ST::COL_CKSUM)->text();
		   if (!s.isEmpty()) {
		   confWrite.chksum = Utils::Base::parseHexStringToNum(s);
		   }
		   */
        s = tableWidget->item(row, LIN_SST_ST::COL_DATA)->text();
		confWrite.data = Utils::Base::hexString2ByteArray(s);
	}

	// in order to make the present order right, we can first delete all, then add from the table
    raw = XCmdFrame::buildLinCmdSSTDeleteAll(busIndex);
//	pro->sendMsgRaw(raw);

	for (int i = 0; i < LIN_SST_NUM; i++) {
        LIN_SST_ST &confWrite = m_sysConfWrite.linConf[busIndex].sst[i];

		if (confWrite.id == 0)
			continue;

        raw = XCmdFrame::buildLinCmdSSTAddModify(busIndex, confWrite.id, confWrite.data);
//		pro->sendMsgRaw(raw);
		if (!confWrite.enable) { // default is enable
            raw = XCmdFrame::buildLinCmdSSTEnable(busIndex, confWrite.id, confWrite.enable);
//			pro->sendMsgRaw(raw);
		}
	}
}

void DeviceConfig::getHwAvailableInterface()
{
    hwInterfacesList << pageLabel[WGTIDX_CAN1] <<
//                        pageLabel[WGTIDX_CAN2] <<
                        pageLabel[WGTIDX_LIN1];// <<
//                        pageLabel[WGTIDX_LIN2] <<
//#ifdef FLEXRAY_SUPPORT
//                        pageLabel[WGTIDX_FLEXRAY];// <<
//#endif
//                        pageLabel[WGTIDX_ISO15765_2] <<
//                        pageLabel[WGTIDX_OVER_CAN1] <<
//                        pageLabel[WGTIDX_OVER_CAN2];
}

bool DeviceConfig::interfaceIsAvail(QString inf)
{	
    qDebug() << "hwInterfacesList" << hwInterfacesList;
	return (hwInterfacesList.contains(inf));
}

void DeviceConfig::onUpdateChnList(int nums)
{
    //ui->treeWidget->setCurrentIndex(QModelIndex());
    //ui->stackedWidget->setCurrentIndex(0);

//    QTreeWidgetItem *canItem = ui->treeWidget->topLevelItem(3);

    totalChannel.insert("LIN",nums);

    QTreeWidgetItem *linItem = ui->treeWidget->topLevelItem(4);
    delAllChildeItem(linItem);
    QFont font;
    font.setFamily("等线");
    font.setPointSize(8);
    ui->curchannel->setFont(font);
    ui->curchannel->clear();
    if (totalChannel.contains("CAN"))
    {
        for (int i = 0;i<totalChannel.value("CAN");i++)
        {
            ui->curchannel->addItem(QString("CAN-%1").arg(i+1));
        }
    }
    if (totalChannel.contains("LIN"))
    {
        for (int i = 0;i<totalChannel.value("LIN");i++)
        {
            ui->curchannel->addItem(QString("LIN-%1").arg(i+1));
        }
    }
    for(int i =0;i<nums;++i)
    {
        addChannel(i);
//        ui->curchannel->addItem(QString("LIN-%1").arg(i+1));

        linItem->child(i)->setFont(0,font);
    }
    ui->treeWidget->expandAll();

}

void DeviceConfig::delAllChildeItem(QTreeWidgetItem *item)
{
    while(item->child(0))
    {
        QTreeWidgetItem *tmp = item->child(0);
        item->removeChild(tmp);
        delete tmp;
    }
}
void DeviceConfig::addChannel(int nums)
{
//    if(chn.type<=Channel::CHANNEL_BEGIN || chn.type>=Channel::CHANNEL_END) return;

    QTreeWidgetItem *pItem = ui->treeWidget->topLevelItem(4);
    QTreeWidgetItem *sItem = new QTreeWidgetItem;
    sItem->setText(0,QString("LIN-%1").arg(nums+1));
    pItem->addChild(sItem);
    ui->treeWidget->expandAll();
}

void DeviceConfig::onUpdatecanChnList(int nums)
{
    //ui->treeWidget->setCurrentIndex(QModelIndex());
    //ui->stackedWidget->setCurrentIndex(0);
    totalChannel.insert("CAN",nums);
    QTreeWidgetItem *canItem = ui->treeWidget->topLevelItem(3);
    delcanChildeItem(canItem);
    QFont font;
    font.setFamily("等线");
    font.setPointSize(8);
    ui->curchannel->setFont(font);
    ui->curchannel->clear();
    if (totalChannel.contains("CAN"))
    {
        for (int i = 0;i<totalChannel.value("CAN");i++)
        {
            ui->curchannel->addItem(QString("CAN-%1").arg(i+1));
        }
    }
    if (totalChannel.contains("LIN"))
    {
        for (int i = 0;i<totalChannel.value("LIN");i++)
        {
            ui->curchannel->addItem(QString("LIN-%1").arg(i+1));
        }
    }

    for(int i =0;i<nums;++i)
    {
        addcanChannel(i);

        canItem->child(i)->setFont(0,font);
    }
    ui->treeWidget->expandAll();
}

void DeviceConfig::delcanChildeItem(QTreeWidgetItem *item)
{
    while(item->child(0))
    {
        QTreeWidgetItem *tmp = item->child(0);
        item->removeChild(tmp);
        delete tmp;
    }
}

void DeviceConfig::addcanChannel(int nums)
{
//    if(chn.type<=Channel::CHANNEL_BEGIN || chn.type>=Channel::CHANNEL_END) return;
    QTreeWidgetItem *pItem = ui->treeWidget->topLevelItem(3);
    QTreeWidgetItem *sItem = new QTreeWidgetItem;
    sItem->setText(0,QString("CAN-%1").arg(nums+1));
    pItem->addChild(sItem);
    ui->treeWidget->expandAll();
}

void DeviceConfig::newInterface(QString name, QString en)
{
    QTreeWidgetItem *inf = NULL, *interfaces = ui->treeWidget->topLevelItem(WGTIDX_CAN1);

	if (en.isEmpty() || (en != QStringLiteral("1"))) {
		return;
	}

	new QTreeWidgetItem(interfaces);
	inf = interfaces->child(interfaces->childCount() - 1);
	inf->setText(0, name);
#if 0
	inf->setFlags(inf->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable);

	if(en == QString("1"))
		inf->setCheckState(0, Qt::Checked);
	else
		inf->setCheckState(0, Qt::Unchecked);
#endif
	if(interfaceIsAvail(name) == false)
		inf->setFlags(
				inf->flags() 
				& (~Qt::ItemIsEnabled) 
				& (~Qt::ItemIsSelectable) 
				& (~Qt::ItemIsUserCheckable)
			     );
}

void DeviceConfig::fillInterfacesTree()
{
    QStringList infSettingList;

//    blockInterfaces.getChildName(infSettingList);

    foreach (const QString &inf, hwInterfacesList) {
        QString isEnable = "0";
        if (infSettingList.contains(inf)) {
//            isEnable = blockInterfaces[inf].data();
        }
        newInterface(inf, isEnable);
    }

	ui->treeWidget->expandAll();
	ui->treeWidget->setCurrentItem(ui->treeWidget->topLevelItem(0));
}

void DeviceConfig::fillInterfacesData()
{
	QStringList inf;

//	blockInterfaces.getChildName(inf);
	for(int i = 0; i < inf.size(); i++) {
		QString &name = inf[i];
//		if(name == pageLabel[WGTIDX_CAN1])
//			fillCANPageData(1, blockInterfaces[name]);
//		else if(name == pageLabel[WGTIDX_CAN2])
//			fillCANPageData(2, blockInterfaces[name]);
//		else if(name == pageLabel[WGTIDX_LIN1])
//            fillLINPageData(0, blockInterfaces[name]);
//        else if(name == pageLabel[WGTIDX_LIN2])
//            fillLINPageData(1, blockInterfaces[name]);
//        else if(name == pageLabel[WGTIDX_FLEXRAY]) {
//            //fillLINPageData(2, blockInterfaces[name]);
//        }
	}
}

void DeviceConfig::fillISOTPPageData(int chn)
{
    //1. get all the pointers to the ui widgets
    //2. set which isotp channel is enabled
    //3. set the transmit part
    //4. set the receive part

    QCheckBox *isotp = (chn == 0) ? ui->cb_Isotp1 : ui->cb_Isotp2;

    quint8 protocolIdx = (chn == 0) ? BUS_ISOTP1 : BUS_ISOTP2;

    isotp->setChecked(isBusProtocolIdxEnable(protocolIdx));

//TX
    //#1
    QCheckBox *cb_PadWith0x00_Tx = (chn == 0) ? ui->cb_PadWith0x00_Tx1 : ui->cb_PadWith0x00_Tx2;
    //#2
    QCheckBox *cb_IncludeExtendedId_Tx = (chn == 0) ? ui->cb_IncludeExtendedId_Tx1 :  ui->cb_IncludeExtendedId_Tx2;
    //#3
    QCheckBox *cb_OverideSTmin_Tx = (chn == 0) ? ui->cb_OverideSTmin_Tx1 : ui->cb_OverideSTmin_Tx2;
    //#4
    QLineEdit *le_STmin_Tx = (chn == 0) ? ui->le_STmin_Tx1 : ui->le_STmin_Tx2;
    //#5
    QLineEdit *le_ReceiverFlwCtrID_Tx = (chn == 0) ? ui->le_ReceiverFlwCtrID_Tx1 : ui->le_ReceiverFlwCtrID_Tx2;

    //#6
    QLineEdit *le_RevFlwCtrlExtendedId_Tx = (chn == 0) ? ui->le_RevFlwCtrlExtendedId_Tx1 : ui->le_RevFlwCtrlExtendedId_Tx2;
    //#7
    QRadioButton *rb_OnlyISOTPMsgDisplay_Tx = (chn == 0) ? ui->rb_OnlyISOTPMsgDisplay_Tx1 : ui->rb_OnlyISOTPMsgDisplay_Tx2;

//RX
    //#1
    QLineEdit *le_ReceiveID_Rx = (chn == 0) ? ui->le_ReceiveID_Rx1 : ui->le_ReceiveID_Rx2;

    //#2
    QCheckBox *cb_ReceiveExtendID_Rx = (chn == 0) ? ui->cb_ReceiveExtendID_Rx1 : ui->cb_ReceiveExtendID_Rx2;
    QLineEdit *le_ReceiveExtendID_Rx = (chn == 0) ? ui->le_ReceiveExtendID_Rx1 : ui->le_ReceiveExtendID_Rx2;
    //#3
    QLineEdit *le_ReceiveIDMask_Rx = (chn == 0) ? ui->le_ReceiveIDMask_Rx1 : ui->le_ReceiveIDMask_Rx2;

    //#4
    QLineEdit *le_ReceiveExtendedIDMask_Rx = (chn == 0) ? ui->le_ReceiveExtendedIDMask_Rx1 : ui->le_ReceiveExtendedIDMask_Rx2;
    //#5
    m_sysConfWrite.isotpConf[chn].RxRevSendFlwCtrlFrmFF = true;
    //#6
    QRadioButton *rb_OnlyISOTPMsgDisplay_Rx = (chn == 0) ? ui->rb_OnlyISOTPMsgDisplay_Rx1 : ui->rb_OnlyISOTPMsgDisplay_Rx2;
    //#7
    QLineEdit *le_FlowControlID_Rx = (chn == 0) ? ui->le_FlowControlID_Rx1 : ui->le_FlowControlID_Rx2;
    //#8
    QCheckBox *cb_FlwCtrlExtendedId_Rx = (chn == 0) ? ui->cb_FlwCtrlExtendedId_Rx1 : ui->cb_FlwCtrlExtendedId_Rx2;
    QLineEdit *le_FlowCtrlExtendedId_Rx = (chn == 0) ? ui->le_FlowCtrlExtendedId_Rx1 : ui->le_FlowCtrlExtendedId_Rx2;
    //#9
    QCheckBox *cb_FlowControlPadWith0x00_Rx = (chn == 0) ? ui->cb_FlowControlPadWith0x00_Rx1 : ui->cb_FlowControlPadWith0x00_Rx2;

    //#10
    QRadioButton *rb_WaitToSendCF_Rx = (chn == 0) ? ui->rb_WaitToSendCF_Rx1 : ui->rb_WaitToSendCF_Rx2;

    //#11
    QLineEdit *le_BlockSize_Rx = (chn == 0) ? ui->le_BlockSize_Rx1 : ui->le_BlockSize_Rx2;

    //#12
    QLineEdit *le_STmin_Rx = (chn == 0) ? ui->le_STmin_Rx1 : ui->le_STmin_Rx2;

//#Tx
    //scan every item in the sysReadconf struct and show the info on the interface
    cb_PadWith0x00_Tx->setChecked(m_sysConfRead.isotpConf[chn].TxPadWith00);
    cb_IncludeExtendedId_Tx->setChecked(m_sysConfRead.isotpConf[chn].TxIncludeExtendedID);
    cb_OverideSTmin_Tx->setChecked(m_sysConfRead.isotpConf[chn].TxOverridSTmin);
    le_STmin_Tx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].TxStminValue, 16).toUpper());
    le_ReceiverFlwCtrID_Tx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].TxRevFlowCtrlCanId, 16).toUpper());
    le_RevFlwCtrlExtendedId_Tx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].TxRevFlowCtrlExtendedID, 16).toUpper());
    rb_OnlyISOTPMsgDisplay_Tx->setChecked(m_sysConfRead.isotpConf[chn].TxDisISOTPFrameOnly);

#ifndef F_NO_DEBUG
    qDebug() << "m_sysConfRead.isotpConf[chn].TxPadWith00" << m_sysConfRead.isotpConf[chn].TxPadWith00;
    qDebug() << "m_sysConfRead.isotpConf[chn].TxIncludeExtendedID" << m_sysConfRead.isotpConf[chn].TxIncludeExtendedID;
    qDebug() << "m_sysConfRead.isotpConf[chn].TxOverridSTmin" << m_sysConfRead.isotpConf[chn].TxOverridSTmin;
    qDebug() << "m_sysConfRead.isotpConf[chn].TxStminValue" << m_sysConfRead.isotpConf[chn].TxStminValue;
    qDebug() << "m_sysConfRead.isotpConf[chn].TxRevFlowCtrlCanId" << m_sysConfRead.isotpConf[chn].TxRevFlowCtrlCanId;
    qDebug() << "m_sysConfRead.isotpConf[chn].TxRevFlowCtrlExtendedID" << m_sysConfRead.isotpConf[chn].TxRevFlowCtrlExtendedID;
    qDebug() << "m_sysConfRead.isotpConf[chn].TxDisISOTPFrameOnly" << m_sysConfRead.isotpConf[chn].TxDisISOTPFrameOnly;

    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlBlockSize" << m_sysConfRead.isotpConf[chn].RxFlwCtrlBlockSize;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlCanId" << m_sysConfRead.isotpConf[chn].RxFlwCtrlCanId;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlExtendedId" << m_sysConfRead.isotpConf[chn].RxFlwCtrlExtendedId;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlExtendedIdIncluded" << m_sysConfRead.isotpConf[chn].RxFlwCtrlExtendedIdIncluded;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlFlowStatus" << m_sysConfRead.isotpConf[chn].RxFlwCtrlFlowStatus;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlPadWith00" << m_sysConfRead.isotpConf[chn].RxFlwCtrlPadWith00;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlSTmin" << m_sysConfRead.isotpConf[chn].RxFlwCtrlSTmin;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxFlwCtrlSTmin" << m_sysConfRead.isotpConf[chn].RxRevDisOnlyISOTPFrame;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxRevExtendedID" << m_sysConfRead.isotpConf[chn].RxRevExtendedID;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxRevExtendedIDIncluded" << m_sysConfRead.isotpConf[chn].RxRevExtendedIDIncluded;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxRevID" << m_sysConfRead.isotpConf[chn].RxRevID;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxRevIDMask" << m_sysConfRead.isotpConf[chn].RxRevIDMask;
    qDebug() << "m_sysConfRead.isotpConf[chn].RxRevSendFlwCtrlFrmFF" << m_sysConfRead.isotpConf[chn].RxRevSendFlwCtrlFrmFF;
#endif
//#Rx
    le_ReceiveID_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxRevID, 16).toUpper());
    le_ReceiveIDMask_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxRevIDMask, 16).toUpper());
    cb_ReceiveExtendID_Rx->setChecked(m_sysConfRead.isotpConf[chn].RxRevExtendedIDIncluded);
    if (cb_ReceiveExtendID_Rx->isChecked()) {
        le_ReceiveExtendID_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxRevExtendedID, 16).toUpper());
    }
    if (cb_ReceiveExtendID_Rx->isChecked()) {
        le_ReceiveExtendedIDMask_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxRevExtendedIDMask, 16).toUpper());
    }
    rb_OnlyISOTPMsgDisplay_Rx->setChecked(m_sysConfRead.isotpConf[chn].RxRevDisOnlyISOTPFrame);

//flw ctrl
    le_FlowControlID_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxFlwCtrlCanId, 16).toUpper());

    cb_FlwCtrlExtendedId_Rx->setChecked(m_sysConfRead.isotpConf[chn].RxFlwCtrlExtendedId != 0);

    if (cb_FlwCtrlExtendedId_Rx->isChecked()) {
        le_FlowCtrlExtendedId_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxFlwCtrlExtendedId, 16).toUpper());
    }
    cb_FlowControlPadWith0x00_Rx->setChecked(m_sysConfRead.isotpConf[chn].RxFlwCtrlPadWith00);

    le_BlockSize_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxFlwCtrlBlockSize, 16).toUpper());

    le_STmin_Rx->setText(QString("0x") + QString::number(m_sysConfRead.isotpConf[chn].RxFlwCtrlSTmin, 16).toUpper());

    rb_WaitToSendCF_Rx->setChecked(m_sysConfRead.isotpConf[chn].RxFlwCtrlFlowStatus);
}

void DeviceConfig::fillCANPageData(int idx, IniNode &l)
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
//	QRadioButton *radioTTypeHCAN = ((idx == 1) ? ui->radioTTypeHCAN1 : ui->radioTTypeHCAN2);
//	QRadioButton *radioTTypeSCAN = ((idx == 1) ? ui->radioTTypeSCAN1 : ui->radioTTypeSCAN2);
//	QRadioButton *radioTTypeFTCAN = ((idx == 1) ? ui->radioTTypeFTCAN1 : ui->radioTTypeFTCAN2);
    /*QRadioButton *radioTModeNormal    = ui->radioTModeNormal1;   // ((idx == 1) ? ui->radioTModeNormal1 : ui->radioTModeNormal2);
    QRadioButton *radioTModeStandby   = ui->radioTModeStandby1;  //((idx == 1) ? ui->radioTModeStandby1 : ui->radioTModeStandby2);
    QRadioButton *radioTModeSleep     = ui->radioTModeSleep1;    //((idx == 1) ? ui->radioTModeSleep1 : ui->radioTModeSleep2);
    QRadioButton *radioTModeHighSpeed = ui->radioTModeHighSpeed1;//((idx == 1) ? ui->radioTModeHighSpeed1 : ui->radioTModeHighSpeed2);
    QRadioButton *radioTModeHighVol   = ui->radioTModeHighVol1; */ //((idx == 1) ? ui->radioTModeHighVol1 : ui->radioTModeHighVol2);
    QRadioButton *radioTurboMode      = ui->rbCan1TurBoMode;     //((idx == 1) ? ui->rbCan1TurBoMode : ui->rbCan2TurBoMode);
    QRadioButton *radioFIFOMode       = ui->rbCan1FIFOMode;      //((idx == 1) ? ui->rbCan1FIFOMode : ui->rbCan2FIFOMode);
    QComboBox *canSpeed               = ui->canFreq1;            //((idx == 1) ? ui->canFreq1 : ui->canFreq2);
//    QCheckBox *canEnable              = ui->cbCAN1Enable;        //((idx == 1) ? ui->cbCAN1Enable : ui->cbCAN2Enable);
    QGroupBox *fdEnable               = ui->gpFdEnable1;         //((idx == 1) ? ui->gpFdEnable1 : ui->gpFdEnable2);
    QCheckBox *fdBrsEnable            = ui->fdBrsEnable1;        //((idx == 1) ? ui->fdBrsEnable1 : ui->fdBrsEnable2);
    QComboBox *fdDataSpeed            = ui->fdDataFreq1;         //((idx == 1) ? ui->fdDataFreq1 : ui->fdDataFreq2);
    QRadioButton *wgStdRateCtv        = ui->rbCan1StdRateCtv;    //((idx == 1) ? ui->rbCan1StdRateCtv : ui->rbCan2StdRateCtv);
    QRadioButton *wgStdRatePdv        = ui->rbCan1StdRatePdv;    //((idx == 1) ? ui->rbCan1StdRatePdv : ui->rbCan2StdRatePdv);
    QRadioButton *wgFDRateCtv         = ui->rbCan1FDRateCtv;     //((idx == 1) ? ui->rbCan1FDRateCtv : ui->rbCan2FDRateCtv);
    QRadioButton *wgFDRatePdv         = ui->rbCan1FDRatePdv;     //((idx == 1) ? ui->rbCan1FDRatePdv : ui->rbCan2FDRatePdv);
    QComboBox *wgBtRate               = ui->cbCan1BtRate;        //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;         //((idx == 1) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs                = ui->leCan1BtPrs;         //((idx == 1) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1                = ui->leCan1BtPs1;         //((idx == 1) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2                = ui->leCan1BtPs2;         //((idx == 1) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw                = ui->leCan1BtSjw;         //((idx == 1) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp                = ui->leCan1BtBrp;         //((idx == 1) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8               = ui->leCan1BtDiv8;        //((idx == 1) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    QComboBox *wgFDBtRate             = ui->cbCan1FDBtRate;      //((idx == 1) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt              = ui->leCan1FDBtSpt;       //((idx == 1) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs              = ui->leCan1FDBtPrs;       //((idx == 1) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1              = ui->leCan1FDBtPs1;       //((idx == 1) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2              = ui->leCan1FDBtPs2;       //((idx == 1) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw              = ui->leCan1FDBtSjw;       //((idx == 1) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp              = ui->leCan1FDBtBrp;       //((idx == 1) ? ui->leCan1FDBtBrp : ui->leCan2FDBtBrp);

	Q_ASSERT(idx > 0);

    quint8 protocolIdx = ((idx == 1) ? BUS_CAN1 : BUS_CAN2);

#ifndef F_NO_DEBUG
	qDebug() << tr("protocolIdx = %1, enable = %2").arg(protocolIdx).arg(isBusProtocolIdxEnable(protocolIdx));
#endif
	if (isBusProtocolIdxEnable(protocolIdx)) {
//		canEnable->setChecked(true);
	} else {
//		canEnable->setChecked(false);
	}

	CAN_CONF_ST &canConf = m_sysConfRead.canConf[idx-1];
    switch (static_cast<XCmdFrame::TRAFFIC_MODE>(canConf.trfcMode)) {
        case XCmdFrame::TurboMode:
            radioTurboMode->setChecked(true);
            break;
        case XCmdFrame::FIFOMode:
            radioFIFOMode->setChecked(true);
            break;
        default:
            qDebug() << "Traffic Mode Invalid!";
            break;
    }
	QString canType, canMode, canFreq;

	if (canConf.canType == 0) {
//		radioTTypeHCAN->setChecked(true);
		resetRadios(idx, true, true, false, false, false);

//		if (canConf.trcvMode == 0)
//			radioTModeNormal->setChecked(true);
//		else if (canConf.trcvMode == 1)
//			radioTModeStandby->setChecked(true);
	}
	else if (canConf.canType == 1) {
//		radioTTypeFTCAN->setChecked(true);
		resetRadios(idx, true, false, true, false, false);

//		if (canConf.trcvMode == 1)
//			radioTModeSleep->setChecked(true);
//		else if (canConf.trcvMode == 3)
//			radioTModeNormal->setChecked(true);
	}
	else if (canConf.canType == 2) {
//		radioTTypeSCAN->setChecked(true);
		resetRadios(idx, true, false, true, true, true);

//		if (canConf.trcvMode == 0)
//			radioTModeSleep->setChecked(true);
//		else if (canConf.trcvMode == 1)
//			radioTModeHighSpeed->setChecked(true);
//		else if (canConf.trcvMode == 2)
//			radioTModeHighVol->setChecked(true);
//		else if (canConf.trcvMode == 3)
//			radioTModeNormal->setChecked(true);
	}

    if (canConf.isStdRateSetByManual) {
        wgStdRateCtv->setChecked(true);
    } else {
        wgStdRatePdv->setChecked(true);
    }

#ifdef DEBUG_TOBE_REMOVED
    qDebug() << "canConf.isStdRateSetByManual = " << canConf.isStdRateSetByManual << (idx-1);
#endif

    // read CAN classical baudrate or FD arbiration phase baudrate
//    if (AppGlobals::instance().isInfineonDevice()) { // INFINEON devices, ICITS, SAINT ...
//        //
//        // Since canConf.isStdRateSetByManual is set by bit timing command, so
//        // if it's true then the connected device must has been supportted BT
//        // commands (AppGlobals::instance().isBTCmdSupport() == true).
//        //

//        if (canConf.isStdRateSetByManual) { // customized rate
//            // read bit timing parameters from canConf

//        } else { // predefined rate
//            int baudrate, index = 0;
//            if ((baudrate = XCmdFrame::getBaudRateValueByData(canConf.freq)) != -1) {
//                index = canSpeed->findData(baudrate);
//                if (index != -1) {
//                    canSpeed->setCurrentIndex(index);
//                    if (idx == 1) {
//                        on_canFreq1_activated(index);
//                    } else {
//                        on_canFreq2_activated(index);
//                    }
//                }
//            }
//        }
//    } else { // NXP devices, WIZBUS ...
//        if (canConf.isStdRateSetByManual) { // customized rate
//            BITTIMING_CONF_ST &btp = canConf.stdBt;
//            wgBtRate->setCurrentText(QString::number(btp.bitrate));
//            wgBtSpt->setText(QString::number(static_cast<double>(btp.sptInt)/10, 'f', 1));
//            wgBtPrs->setText(QString::number(btp.propseg));
//            wgBtPs1->setText(QString::number(btp.pseg1));
//            wgBtPs2->setText(QString::number(btp.pseg2));
//            wgBtSjw->setText(QString::number(btp.sjw));
//            wgBtBrp->setText(QString::number(btp.brp));
//            wgBtDiv8->setText(QString::number(btp.reserve1));
//        } else { // predefined rate
//            canSpeed->setCurrentIndex(canConf.fdArbiRate);
//            if (idx == 1) {
//                on_canFreq1_activated(canConf.fdArbiRate);
//            } else {
//                on_canFreq2_activated(canConf.fdArbiRate);
//            }
//        }
//    }

////    if (canConf.fdEnable == 0) {
////        fdEnable->setChecked(false);
////    } else {
////        fdEnable->setChecked(true);
////    }
////    if (canConf.fdBrsEnable == 0) {
////        fdBrsEnable->setChecked(false);
////    } else {
////        fdBrsEnable->setChecked(true);
////    }

////    if (canConf.isFDRateSetByManual) {
////        wgFDRateCtv->setChecked(true);
////    } else {
////        wgFDRatePdv->setChecked(true);
////    }

//    // set CAN FD data phase baudrate, only NXP devices support FD
//    if (!AppGlobals::instance().isInfineonDevice()) {
//        if (canConf.isFDRateSetByManual) { // customized rate
//            BITTIMING_CONF_ST &btp = canConf.fdBt;
//            wgFDBtRate->setCurrentText(QString::number(btp.bitrate));
//            wgFDBtSpt->setText(QString::number(static_cast<double>(btp.sptInt)/10, 'f', 1));
//            wgFDBtPrs->setText(QString::number(btp.propseg));
//            wgFDBtPs1->setText(QString::number(btp.pseg1));
//            wgFDBtPs2->setText(QString::number(btp.pseg2));
//            wgFDBtSjw->setText(QString::number(btp.sjw));
//            wgFDBtBrp->setText(QString::number(btp.brp));
//        } else { // predefined rate
//            fdDataSpeed->setCurrentIndex(canConf.fdDataRate);
//            if (idx == 1) {
//                on_fdDataFreq1_activated(canConf.fdDataRate);
//            } else {
//                on_fdDataFreq2_activated(canConf.fdDataRate);
//            }
//        }
//    }

}

void DeviceConfig::fillLINPageData(int busIndex, IniNode &l)
{
    Q_ASSERT(busIndex >= 0);

    QComboBox *lversion = busIndex?ui->leLIN2Version:ui->linVersion1;
    QLineEdit *speed = busIndex?ui->leLIN2Speed:ui->linSpeed1;
    QCheckBox *autoCksum = busIndex?ui->ckLIN2AutoCksum:ui->ckAutoCksum;
//    QCheckBox *linEnable = busIndex?ui->cbLIN2Enable:ui->cbLIN1Enable;

    LIN_CONF_ST &conf = m_sysConfRead.linConf[busIndex];

    quint8 protocolIdx = busIndex?BUS_LIN2:BUS_LIN1;
	if (isBusProtocolIdxEnable(protocolIdx)) {
//        ui->groupBox_27->setChecked(true);
	} else {
//        groupBox_27->setChecked(false);
	}

    QString text = XCmdFrame::linVersion2String(conf.ver);
	int index = lversion->findText(text);
	lversion->setCurrentIndex(index);
    speed->setText(QString::number(conf.baudrate));
    autoCksum->setCheckState(conf.autochksum?Qt::Checked:Qt::Unchecked);
}

void DeviceConfig::fillConfig()
{
//    fillPeriodicMessageTable();
//    fillFilterMessageTable();
//    fillFR1ProtocolTable();
    //fillInterfacesData();     //temporarily blocked by ly 23.8.7
}

DeviceConfig::~DeviceConfig()
{
	delete ui;
}

void DeviceConfig::createHelper()
{

	for(int i = 0; i < pageLabel.size(); i++)
		stackWidgetHelp.insert(pageLabel[i], i);
}

void DeviceConfig::on_treeWidget_itemClicked(/*const QModelIndex &index,*/QTreeWidgetItem *item, int column)
{

    QString inf = item->text(0);

//    if (index.parent().isValid() && !interfaceIsAvail(inf)) {             //
//        return;
//    }
//    else
//    {
        if (inf == "设备信息")
        {
            ui->stackedWidget->setCurrentIndex(0);
            curindex =0;
        }
        else if (inf == "IP设置")
        {
            ui->stackedWidget->setCurrentIndex(1);
            curindex =1;
        }
//        else if (inf == "过滤")
//        {
//            ui->stackedWidget->setCurrentIndex(2);
//        }
        else if (inf == "周期性消息")
        {
            ui->stackedWidget->setCurrentIndex(2);
            curindex =2;
        }
        else if (inf == "设备管理")
        {
            ui->stackedWidget->setCurrentIndex(5);
            curindex =5;
        }
        else if (inf == "CAN设置")
        {
            ui->stackedWidget->setCurrentIndex(3);
            curindex =3;
        }
        else if (inf == "LIN设置")
        {
            ui->stackedWidget->setCurrentIndex(4);
            curindex =4;
        }
        else
        {
//            if(column!=0) return;
            const QString text = item->text(0);

            if(item->parent())
            {
                int pIndex = ui->treeWidget->indexOfTopLevelItem(item->parent());
                curindex = pIndex;
//                if(pIndex<2 || pIndex>3) return;

//                QString dbpath = "Not Configured";
//                QLabel *nameLabel = (pIndex == 2 ? ui->lblCanChnName : ui->lblLinChnName);
//                QLabel *pathLabel = (pIndex == 2 ? ui->lblCanDbName : ui->lblLinDbName);
//                Channel::CHANNEL_TYPE type = (pIndex == 2 ? Channel::CHANNEL_CAN : Channel::CHANNEL_LIN);

//                Channel chn(text,type);
//                if(m_opChnNameSet.contains(chn) || (m_dbPathMap.contains(chn) && DataBaseManager::Instance()->isLoadDatabase(chn)))
//                {
//                    dbpath = m_dbPathMap[chn];
//                }
//                nameLabel->setText(item->text(0));
//                pathLabel->setText(dbpath);
                ui->stackedWidget->setCurrentIndex(pIndex);
                curchn = text;
                if (pIndex ==3)
                {
                    ui->CANsetting->setTitle("Enable "+text);
                    ui->CANsetting->setEnabled(true);
                }
                if (pIndex == 4)
                {
                    ui->LINsetting->setTitle("Enable "+text);
                    ui->LINsetting->setEnabled(true);
                }

//                if (pIndex == 3)
//                {
//                    ui->textEdit->setText(text);
//                }
//                if(pIndex == 4)
//                {
//                    ui->textEdit_2->setText(text);
//                }
            }
            else
            {
                curindex = stackWidgetHelp[text];
                ui->stackedWidget->setCurrentIndex(stackWidgetHelp[text]);
                curchn = text;
//                ui->textEdit->setText("CAN");
//                ui->textEdit_2->setText("LIN");
            }

        }
        const QString text = item->text(0);
        if (curindex ==3 && text == "CAN Settings")
        {
            ui->CANsetting->setTitle("Enable");
            ui->CANsetting->setEnabled(false);
            return;
        }
        else if(curindex ==4 && text == "LIN Settings")
        {
            ui->LINsetting->setTitle("Enable");
            ui->LINsetting->setEnabled(false);
            return;
        }
        else
        {
            queryDeviceConfig();
        }


//            ui->stackedWidget->setCurrentIndex(stackWidgetHelp[inf]);

//    }



}

void DeviceConfig::resetRadios(int idx, bool normal, bool standby, bool sleep, bool hs, bool hv)
{
	if(idx == 1) {
//		ui->radioTModeNormal1->setEnabled(normal);
//		ui->radioTModeStandby1->setEnabled(standby);
//		ui->radioTModeSleep1->setEnabled(sleep);
//		ui->radioTModeHighSpeed1->setEnabled(hs);
//		ui->radioTModeHighVol1->setEnabled(hv);
	}
	else if(idx == 2) {
		ui->radioTModeNormal2->setEnabled(normal);
		ui->radioTModeStandby2->setEnabled(standby);
		ui->radioTModeSleep2->setEnabled(sleep);
		ui->radioTModeHighSpeed2->setEnabled(hs);
		ui->radioTModeHighVol2->setEnabled(hv);
	}
}

void DeviceConfig::canModeCmdSet(int subBusId, QRadioButton *hsCan, QRadioButton *swCan, QRadioButton *ftCan,
		QRadioButton *normal, QRadioButton *standby, QRadioButton *sleep,
		QRadioButton *hs, QRadioButton *hv)
{
	int bus = subBusId;
	char txvr = -1, mode = -1;

	if (hsCan->isChecked()) {
		txvr = 0;
		if (normal->isChecked())
			mode = 0;
		else if (standby->isChecked())
			mode = 1;		
	}
	else if (ftCan->isChecked()) {
		txvr = 1;
		if (sleep->isChecked())
			mode = 1;
		else if (normal->isChecked())
			mode = 3;	
	}
	else if (swCan->isChecked()) {
		txvr = 2;
		if (sleep->isChecked())
			mode = 0;
		else if (hs->isChecked())
			mode = 1;	
		else if (hv->isChecked())
			mode = 2;
		else if (normal->isChecked())
			mode = 3;
	}

#ifndef F_NO_DEBUG
	qDebug() << QObject::tr("txvr = %1, mode = %2, bus = %3").arg(txvr).arg(mode).arg(bus);
#endif

	if ((txvr == -1)||(mode == -1)||(bus < 0))
		return;

	QByteArray raw = XCmdFrame::buildCanCmdSetCanTransceiverCtl(bus, txvr, mode);
//	pro->sendMsgRaw(raw);
}

void DeviceConfig::canFreqCmdSet(int subBusId, QComboBox *canfreq, QLineEdit *canfreqRaw)
{
	QByteArray raw;
	int bus = subBusId;
	if (!canfreqRaw->text().isEmpty()) {
		QString hexStr = canfreqRaw->text().simplified();
		hexStr.replace(" ", "");
		QByteArray data = QByteArray::fromHex(hexStr.toLatin1());
		raw = XCmdFrame::buildCanCmdSetFrequency(bus, data);
	} else {
		int freq = canfreq->currentText().toInt();
		raw = XCmdFrame::buildCanCmdSetFrequency(bus, freq);
	}

//	pro->sendMsgRaw(raw);
}

void DeviceConfig::canFreqCmdSet(int subBusId, QLineEdit *canfreqRaw)
{
	QByteArray raw;
	int bus = subBusId;
	if (canfreqRaw->text().isEmpty()) {
		return;
	}

	QString hexStr = canfreqRaw->text().simplified();
	hexStr.replace(" ", "");
	QByteArray data = QByteArray::fromHex(hexStr.toLatin1());
	raw = XCmdFrame::buildCanCmdSetFrequency(bus, data);

//	pro->sendMsgRaw(raw);
}

void DeviceConfig::canFreqCmdSet(int busIndex, quint16 freqRawData)
{
    QByteArray raw;
    QByteArray data;

    data.append((freqRawData>>8) & 0xFF);
    data.append((freqRawData) & 0xFF);
    raw = XCmdFrame::buildCanCmdSetFrequency(busIndex, data);

//    pro->sendMsgRaw(raw);
}

void DeviceConfig::canFdOptionsCmdSet(int bus, quint8 enable, quint8 brs, quint8 arbiRate, quint8 dataRate)
{
    QByteArray raw;
    raw = XCmdFrame::buildCanCmdSetFdOptions(bus, enable, brs, arbiRate, dataRate);
//    pro->sendMsgRaw(raw);
}

void DeviceConfig::on_datarefresh_clicked()
{
    QRadioButton *radioTurboMode      = ui->rbCan1TurBoMode;     //((idx == 1) ? ui->rbCan1TurBoMode : ui->rbCan2TurBoMode);
    QRadioButton *radioFIFOMode       = ui->rbCan1FIFOMode;      //((idx == 1) ? ui->rbCan1FIFOMode : ui->rbCan2FIFOMode);
    QComboBox *canSpeed               = ui->canFreq1;            //((idx == 1) ? ui->canFreq1 : ui->canFreq2);
//    QCheckBox *canEnable              = ui->cbCAN1Enable;        //((idx == 1) ? ui->cbCAN1Enable : ui->cbCAN2Enable);
    QGroupBox *fdEnable               = ui->gpFdEnable1;         //((idx == 1) ? ui->gpFdEnable1 : ui->gpFdEnable2);
    QCheckBox *fdBrsEnable            = ui->fdBrsEnable1;        //((idx == 1) ? ui->fdBrsEnable1 : ui->fdBrsEnable2);
    QComboBox *fdDataSpeed            = ui->fdDataFreq1;         //((idx == 1) ? ui->fdDataFreq1 : ui->fdDataFreq2);
    QRadioButton *wgStdRateCtv        = ui->rbCan1StdRateCtv;    //((idx == 1) ? ui->rbCan1StdRateCtv : ui->rbCan2StdRateCtv);
    QRadioButton *wgStdRatePdv        = ui->rbCan1StdRatePdv;    //((idx == 1) ? ui->rbCan1StdRatePdv : ui->rbCan2StdRatePdv);
    QRadioButton *wgFDRateCtv         = ui->rbCan1FDRateCtv;     //((idx == 1) ? ui->rbCan1FDRateCtv : ui->rbCan2FDRateCtv);
    QRadioButton *wgFDRatePdv         = ui->rbCan1FDRatePdv;     //((idx == 1) ? ui->rbCan1FDRatePdv : ui->rbCan2FDRatePdv);
    QComboBox *wgBtRate               = ui->cbCan1BtRate;        //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;         //((idx == 1) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs                = ui->leCan1BtPrs;         //((idx == 1) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1                = ui->leCan1BtPs1;         //((idx == 1) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2                = ui->leCan1BtPs2;         //((idx == 1) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw                = ui->leCan1BtSjw;         //((idx == 1) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp                = ui->leCan1BtBrp;         //((idx == 1) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8               = ui->leCan1BtDiv8;        //((idx == 1) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    QComboBox *wgFDBtRate             = ui->cbCan1FDBtRate;      //((idx == 1) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt              = ui->leCan1FDBtSpt;       //((idx == 1) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs              = ui->leCan1FDBtPrs;       //((idx == 1) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1              = ui->leCan1FDBtPs1;       //((idx == 1) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2              = ui->leCan1FDBtPs2;       //((idx == 1) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw              = ui->leCan1FDBtSjw;       //((idx == 1) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp              = ui->leCan1FDBtBrp;       //((idx == 1) ? ui->leCan1FDBtBrp : ui->leCan2FDBtBrp);
    QCheckBox *tresistance            = ui->terminalresistance;

    ConnObject &conobject= AppSingleton<ConnObject>::instance();

    QString curDevName = conobject.getRealName(curchn);//curchn;

    unsigned long long canrate = wgBtRate->currentText().toULongLong();
    float smpoint = wgBtSpt->currentText().toFloat();
    unsigned char preandcus[1];
    unsigned char seg[1];
    unsigned char seg1[1];
    unsigned char seg2[1];
    unsigned char brp[1];
    unsigned char sjw[1];

//    int a = wbGetDefaultCanSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
//                               canrate,
//                               smpoint,
//                               preandcus,
//                               seg,
//                               seg1,
//                               seg2,
//                               brp,
//                               sjw);

    unsigned short len = 100;

    int aa = wbGetCanSamplePointList((const wb_int8_t *)curDevName.toLatin1().data(),
                                     canrate,
//                                             wgBtRate->currentIndex()+6,
                                             m_samplepoint2,
                                             &len,
                                             0
                                             );
    qInfo()<<"aa "<<aa;
    wgBtSpt->clear();
    for (int i =0;i<len;i++)
    {
        wgBtSpt->addItem(QString::number(m_samplepoint2[i].sample,'f',1));
    }

//    qInfo()<<"result "<<a;
//    wgStdRatePdv->setChecked(preandcus[0]);
//    wgBtRate->setCurrentText(QString::number(canrate,10));
//    wgBtSpt->setText(QString::number(smpoint[0],'f',1));
//    wgBtPrs->setText(QString::number(seg[0],16));
//    wgBtPs1->setText(QString::number(seg1[0],16));
//    wgBtPs2->setText(QString::number(seg2[0],16));
//    wgBtSjw->setText(QString::number(sjw[0],16));
//    wgBtBrp->setText(QString::number(brp[0],16));
//    wgBtSpt->addItem(QString::number(0));
    wgBtSpt->setCurrentText(QString::number(m_samplepoint2[0].sample,'f',1));
    wgBtPrs->setText(QString::number(m_samplepoint2[0].pro_seg,10));
    wgBtPs1->setText(QString::number(m_samplepoint2[0].phase_seg1,10));
    wgBtPs2->setText(QString::number(m_samplepoint2[0].phase_seg2,10));
    wgBtSjw->setText(QString::number(m_samplepoint2[0].rJumpwidth,10));
    wgBtBrp->setText(QString::number(m_samplepoint2[0].preDivider,10));
}

void DeviceConfig::on_cansamplepoint(int index)
{
    /*QComboBox *wgBtRate               = ui->cbCan1BtRate;        //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;
    QComboBox *wgBtRate               = ui->cbCan1BtRate; */
    //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;         //((idx == 1) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs                = ui->leCan1BtPrs;         //((idx == 1) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1                = ui->leCan1BtPs1;         //((idx == 1) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2                = ui->leCan1BtPs2;         //((idx == 1) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw                = ui->leCan1BtSjw;         //((idx == 1) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp                = ui->leCan1BtBrp;         //((idx == 1) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8               = ui->leCan1BtDiv8;

    wgBtSpt->setCurrentText(QString::number(m_samplepoint2[index].sample,'f',1));
    wgBtPrs->setText(QString::number(m_samplepoint2[index].pro_seg,10));
    wgBtPs1->setText(QString::number(m_samplepoint2[index].phase_seg1,10));
    wgBtPs2->setText(QString::number(m_samplepoint2[index].phase_seg2,10));
    wgBtSjw->setText(QString::number(m_samplepoint2[index].rJumpwidth,10));
    wgBtBrp->setText(QString::number(m_samplepoint2[index].preDivider,10));
}

void DeviceConfig::on_canfdsamplepoint(int index)
{
    /*QComboBox *wgBtRate               = ui->cbCan1BtRate;        //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;
    QComboBox *wgFDBtRate             = ui->cbCan1FDBtRate; */     //((idx == 1) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt              = ui->leCan1FDBtSpt;       //((idx == 1) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs              = ui->leCan1FDBtPrs;       //((idx == 1) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1              = ui->leCan1FDBtPs1;       //((idx == 1) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2              = ui->leCan1FDBtPs2;       //((idx == 1) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw              = ui->leCan1FDBtSjw;       //((idx == 1) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp              = ui->leCan1FDBtBrp;

    wgFDBtSpt->setCurrentText(QString::number(m_samplepoint3[index].sample,'f',1));
    wgFDBtPrs->setText(QString::number(m_samplepoint3[index].pro_seg,10));
    wgFDBtPs1->setText(QString::number(m_samplepoint3[index].phase_seg1,10));
    wgFDBtPs2->setText(QString::number(m_samplepoint3[index].phase_seg2,10));
    wgFDBtSjw->setText(QString::number(m_samplepoint3[index].rJumpwidth,10));
    wgFDBtBrp->setText(QString::number(m_samplepoint3[index].preDivider,10));
}

void DeviceConfig::on_canfdrefresh_clicked()
{
    ConnObject &conobject= AppSingleton<ConnObject>::instance();

    QString curDevName = conobject.getRealName(curchn);//curchn;
    QRadioButton *radioTurboMode      = ui->rbCan1TurBoMode;     //((idx == 1) ? ui->rbCan1TurBoMode : ui->rbCan2TurBoMode);
    QRadioButton *radioFIFOMode       = ui->rbCan1FIFOMode;      //((idx == 1) ? ui->rbCan1FIFOMode : ui->rbCan2FIFOMode);
    QComboBox *canSpeed               = ui->canFreq1;            //((idx == 1) ? ui->canFreq1 : ui->canFreq2);
//    QCheckBox *canEnable              = ui->cbCAN1Enable;        //((idx == 1) ? ui->cbCAN1Enable : ui->cbCAN2Enable);
    QGroupBox *fdEnable               = ui->gpFdEnable1;         //((idx == 1) ? ui->gpFdEnable1 : ui->gpFdEnable2);
    QCheckBox *fdBrsEnable            = ui->fdBrsEnable1;        //((idx == 1) ? ui->fdBrsEnable1 : ui->fdBrsEnable2);
    QComboBox *fdDataSpeed            = ui->fdDataFreq1;         //((idx == 1) ? ui->fdDataFreq1 : ui->fdDataFreq2);
    QRadioButton *wgStdRateCtv        = ui->rbCan1StdRateCtv;    //((idx == 1) ? ui->rbCan1StdRateCtv : ui->rbCan2StdRateCtv);
    QRadioButton *wgStdRatePdv        = ui->rbCan1StdRatePdv;    //((idx == 1) ? ui->rbCan1StdRatePdv : ui->rbCan2StdRatePdv);
    QRadioButton *wgFDRateCtv         = ui->rbCan1FDRateCtv;     //((idx == 1) ? ui->rbCan1FDRateCtv : ui->rbCan2FDRateCtv);
    QRadioButton *wgFDRatePdv         = ui->rbCan1FDRatePdv;     //((idx == 1) ? ui->rbCan1FDRatePdv : ui->rbCan2FDRatePdv);
    QComboBox *wgBtRate               = ui->cbCan1BtRate;        //((idx == 1) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt                = ui->leCan1BtSpt;         //((idx == 1) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs                = ui->leCan1BtPrs;         //((idx == 1) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1                = ui->leCan1BtPs1;         //((idx == 1) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2                = ui->leCan1BtPs2;         //((idx == 1) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw                = ui->leCan1BtSjw;         //((idx == 1) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp                = ui->leCan1BtBrp;         //((idx == 1) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8               = ui->leCan1BtDiv8;        //((idx == 1) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    QComboBox *wgFDBtRate             = ui->cbCan1FDBtRate;      //((idx == 1) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt              = ui->leCan1FDBtSpt;       //((idx == 1) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs              = ui->leCan1FDBtPrs;       //((idx == 1) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1              = ui->leCan1FDBtPs1;       //((idx == 1) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2              = ui->leCan1FDBtPs2;       //((idx == 1) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw              = ui->leCan1FDBtSjw;       //((idx == 1) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp              = ui->leCan1FDBtBrp;       //((idx == 1) ? ui->leCan1FDBtBrp : ui->leCan2FDBtBrp);
    QCheckBox *tresistance            = ui->terminalresistance;

    bool o = true;
    unsigned long long fdcanrate = wgFDBtRate->currentText().toULongLong();  //重复使用上面的变量名
    float fdsmpoint = wgFDBtSpt->currentText().toFloat();
    unsigned char fdpreandcus[1];
    unsigned char fdseg[1];
    unsigned char fdseg1[1];
    unsigned char fdseg2[1];
    unsigned char fdbrp[1];
    unsigned char fdsjw[1];


//    SamplePoint_T m_samplepoint1[1024] = {0};
    unsigned short len = 100;
    wbGetCanSamplePointList((const wb_int8_t *)curDevName.toLatin1().data(),
                            fdcanrate,
//                                             wgFDBtRate->currentIndex(),
                                             m_samplepoint3,
                                             &len,
                                             1
                                             );
//    wbSetCanfdOption((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)wgFdEnable->isChecked(),(wb_uint8_t)wgFdBrsEnable->isChecked());

//    int b = wbGetCanDataDefaultSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
//                                   fdcanrate,
//                                   fdsmpoint,
//                                   fdpreandcus,
//                                   fdseg,
//                                   fdseg1,
//                                   fdseg2,
//                                   fdbrp,
//                                   fdsjw);
    wgFDBtSpt->clear();
    for (int i =0;i<len;i++)
    {
        wgFDBtSpt->addItem(QString::number(m_samplepoint3[i].sample,'f',1));
    }
//   qInfo()<<"result11 "<<b;
//       wgFDRatePdv->setChecked(fdpreandcus[0]);
//       wgFDBtRate->setCurrentText(QString::number(fdcanrate,10));
//    wgFDBtSpt->addItem(QString::number(0));
    wgFDBtSpt->setCurrentText(QString::number(m_samplepoint3[0].sample,'f',1));
    wgFDBtPrs->setText(QString::number(m_samplepoint3[0].pro_seg,10));
    wgFDBtPs1->setText(QString::number(m_samplepoint3[0].phase_seg1,10));
    wgFDBtPs2->setText(QString::number(m_samplepoint3[0].phase_seg2,10));
    wgFDBtSjw->setText(QString::number(m_samplepoint3[0].rJumpwidth,10));
    wgFDBtBrp->setText(QString::number(m_samplepoint3[0].preDivider,10));
}

void DeviceConfig::feedbackCAN(int subBusId)
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
//    QRadioButton *wgTypeHsCan = ((subBusId == 0) ? ui->radioTTypeHCAN1 : ui->radioTTypeHCAN2);
//    QRadioButton *wgTypeSwCan = ((subBusId == 0) ? ui->radioTTypeSCAN1 : ui->radioTTypeSCAN2);
//    QRadioButton *wgTypeFtCan = ((subBusId == 0) ? ui->radioTTypeFTCAN1 : ui->radioTTypeFTCAN2);

//    QString curDevName = ui->availableDevice->currentText();
    ConnObject &conobject= AppSingleton<ConnObject>::instance();

    QString curDevName = conobject.getRealName(curchn);//curchn;


    /*QRadioButton *wgModeNormal      = ui->radioTModeNormal1;     //((subBusId == 0) ? ui->radioTModeNormal1 : ui->radioTModeNormal2);
    QRadioButton *wgModeStandBy     = ui->radioTModeStandby1;    //((subBusId == 0) ? ui->radioTModeStandby1 : ui->radioTModeStandby2);
    QRadioButton *wgModeSleep       = ui->radioTModeSleep1;      //((subBusId == 0) ? ui->radioTModeSleep1 : ui->radioTModeSleep2);
    QRadioButton *wgModeHspeed      = ui->radioTModeHighSpeed1;  //((subBusId == 0) ? ui->radioTModeHighSpeed1 : ui->radioTModeHighSpeed2);
    QRadioButton *wgModeHv          = ui->radioTModeHighVol1; */   //((subBusId == 0) ? ui->radioTModeHighVol1 : ui->radioTModeHighVol2);
    QComboBox *wgCanFreq            = ui->canFreq1;              //((subBusId == 0) ? ui->canFreq1 : ui->canFreq2);
//    QCheckBox *wgCanEnable          = ui->cbCAN1Enable;          //((subBusId == 0) ? ui->cbCAN1Enable : ui->cbCAN2Enable);
    QGroupBox *wgFdEnable           = ui->gpFdEnable1;           //((subBusId == 0) ? ui->gpFdEnable1 : ui->gpFdEnable2);
    QCheckBox *wgFdBrsEnable        = ui->fdBrsEnable1;          //((subBusId == 0) ? ui->fdBrsEnable1 : ui->fdBrsEnable2);
    QComboBox *wgFdDataRate         = ui->fdDataFreq1;           //((subBusId == 0) ? ui->fdDataFreq1 : ui->fdDataFreq2);
    QRadioButton *wgStdRateCtv      = ui->rbCan1StdRateCtv;      //((idx == 1) ? ui->rbCan1StdRateCtv : ui->rbCan2StdRateCtv);
    QRadioButton *wgStdRatePdv      = ui->rbCan1StdRatePdv;      //((subBusId == 0) ? ui->rbCan1StdRateCtv : ui->rbCan2StdRateCtv);
    QRadioButton *wgFDRateCtv       = ui->rbCan1FDRateCtv;       //((idx == 1) ? ui->rbCan1FDRateCtv : ui->rbCan2FDRateCtv);
    QRadioButton *wgFDRatePdv       = ui->rbCan1FDRatePdv;
    QComboBox *wgBtRate             = ui->cbCan1BtRate;          //((subBusId == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt              = ui->leCan1BtSpt;           //((subBusId == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs              = ui->leCan1BtPrs;           //((subBusId == 0) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1              = ui->leCan1BtPs1;           //((subBusId == 0) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2              = ui->leCan1BtPs2;           //((subBusId == 0) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw              = ui->leCan1BtSjw;           //((subBusId == 0) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp              = ui->leCan1BtBrp;           //((subBusId == 0) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8             = ui->leCan1BtDiv8;          //((subBusId == 0) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    QComboBox *wgFDBtRate           = ui->cbCan1FDBtRate;        //((subBusId == 0) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt            = ui->leCan1FDBtSpt;         //((subBusId == 0) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs            = ui->leCan1FDBtPrs;         //((subBusId == 0) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1            = ui->leCan1FDBtPs1;         //((subBusId == 0) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2            = ui->leCan1FDBtPs2;         //((subBusId == 0) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw            = ui->leCan1FDBtSjw;         //((subBusId == 0) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp            = ui->leCan1FDBtBrp;         //((subBusId == 0) ? ui->leCan1FDBtBrp : ui->leCan2FDBtBrp);
    QButtonGroup *wgRateMode        = m_gpCan1StdRateMode;       //((subBusId == 0) ? m_gpCan1StdRateMode : m_gpCan2StdRateMode);
    QButtonGroup *wgFDRateMode      = m_gpCan1FDRateMode;        //((subBusId == 0) ? m_gpCan1FDRateMode : m_gpCan2FDRateMode);
    QRadioButton *rbTurboMode       = ui->rbCan1TurBoMode;       //((subBusId == 0) ? ui->rbCan1TurBoMode : ui->rbCan2TurBoMode);

	bool canModeChanged = false, freqChanged = false;
    CAN_CONF_ST &canConfRead = m_sysConfRead.canConf[subBusId];

    m_canFDSpeedIndex = ui->fdDataFreq1->currentIndex();//重复操作
    m_canSpeedIndex = ui->canFreq1->currentIndex();


    /// @date: 2023.08.30 change by ly
    /// @brief:
    /// 启用brs是否
    bool o = true;
    //是否启用canfd brs
    wbSetCanfdOption((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)wgFdEnable->isChecked(),(wb_uint8_t)wgFdBrsEnable->isChecked());
    if (wgStdRatePdv->isChecked())
    {
        //can 波特率
        wbSetCanBaudrate((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint64_t)wgBtRate->currentText().toLongLong(&o,10));
    }
    else
    {
        SamplePoint m_samplepoint;

        m_samplepoint.baudrate = (wb_uint64_t)wgBtRate->currentText().toLongLong(&o,10);
        m_samplepoint.sample = (wb_float32_t)wgBtSpt->currentText().toFloat();
    //    m_samplepoint1.pro_seg = (wb_uint8_t) wgFDRatePdv->isChecked();
        m_samplepoint.pro_seg = (wb_uint8_t)(uintptr_t) wgBtPrs->text().toUInt(&o,10);
        m_samplepoint.phase_seg1 = (wb_uint8_t)(uintptr_t) wgBtPs1->text().toUInt(&o,10);
        m_samplepoint.phase_seg2 = (wb_uint8_t)(uintptr_t) wgBtPs2->text().toUInt(&o,10);
        m_samplepoint.preDivider = (wb_uint8_t)(uintptr_t) wgBtBrp->text().toUInt(&o,10);
        m_samplepoint.rJumpwidth = (wb_uint8_t)(uintptr_t) wgBtSjw->text().toUInt(&o,10);

        wbSetCanSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
                            &m_samplepoint,
                            1,
                            0);
    }
    if (wgFDRatePdv->isChecked())
    {
        //canfd 波特率
        wbSetCanDataBaudrate((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint64_t)wgFDBtRate->currentText().toLongLong(&o,10));
    }
    else
    {

        SamplePoint m_samplepoint1;
        m_samplepoint1.baudrate = (wb_uint64_t)wgFDBtRate->currentText().toLongLong(&o,10);
        m_samplepoint1.sample = (wb_float32_t)wgFDBtSpt->currentText().toFloat();
    //    m_samplepoint1.pro_seg = (wb_uint8_t) wgFDRatePdv->isChecked();
        m_samplepoint1.pro_seg = (wb_uint8_t)(uintptr_t) wgFDBtPrs->text().toUInt(&o,10);
        m_samplepoint1.phase_seg1 = (wb_uint8_t)(uintptr_t) wgFDBtPs1->text().toUInt(&o,10);
        m_samplepoint1.phase_seg2 = (wb_uint8_t)(uintptr_t) wgFDBtPs2->text().toUInt(&o,10);
        m_samplepoint1.preDivider = (wb_uint8_t)(uintptr_t) wgFDBtBrp->text().toUInt(&o,10);
        m_samplepoint1.rJumpwidth = (wb_uint8_t)(uintptr_t) wgFDBtSjw->text().toUInt(&o,10);

        wbSetCanSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
                            &m_samplepoint1,
                            1,
                            1);
    }
    //wbGetCanfdOption((const wb_uint8_t *)curDevName.toLatin1().data(),(wb_uint8_t *)wgFdEnable->isChecked(),(wb_uint8_t *)wgFdBrsEnable->isChecked());

    //canfd 数据段采样点配置
//    wbSetCanDataSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
//                            (wb_uint64_t)wgFDBtRate->currentText().toLongLong(&o,10),
//                            (wb_float32_t)wgFDBtSpt->text().toFloat(),
//                            (wb_uint8_t) wgFDRatePdv->isChecked(),
//                            (wb_uint8_t)(uintptr_t) wgFDBtPrs->text().toUInt(&o,16),
//                            (wb_uint8_t)(uintptr_t) wgFDBtPs1->text().toUInt(&o,16),
//                            (wb_uint8_t)(uintptr_t) wgFDBtPs2->text().toUInt(&o,16),
//                            (wb_uint8_t)(uintptr_t) wgFDBtBrp->text().toUInt(&o,16),
//                            (wb_uint8_t)(uintptr_t) wgFDBtSjw->text().toUInt(&o,16));

    //traffic mode
    bool transmode = ui->rbCan1FIFOMode->isChecked();
    wbSetCanTxQueueType((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)transmode);

    //终端电阻
    wbEnableCanResistor((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)ui->terminalresistance->isChecked());

    //采样点配置
//    wbSetCanSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
//                        (wb_uint64_t)wgBtRate->currentText().toLongLong(&o,10),
//                        (wb_float32_t)wgBtSpt->text().toFloat(),
//                        (wb_uint8_t) wgStdRatePdv->isChecked(),
//                        (wb_uint8_t)(uintptr_t) wgBtPrs->text().toUInt(&o,16),
//                        (wb_uint8_t)(uintptr_t) wgBtPs1->text().toUInt(&o,16),
//                        (wb_uint8_t)(uintptr_t) wgBtPs2->text().toUInt(&o,16),
//                        (wb_uint8_t)(uintptr_t) wgBtBrp->text().toUInt(&o,16),
//                        (wb_uint8_t)(uintptr_t) wgBtSjw->text().toUInt(&o,16));

	// if we hasn't get all of the config from device, don't set
//    if (!m_isFeedBackCanEnable[subBusId]) {
//		return;
//	}

//    quint8 protocolIdx = ((subBusId == 0)?BUS_CAN1:BUS_CAN2);
//    if (wgCanEnable->isChecked()) {
//		addBusProtocol(m_sysConfWrite.protocols, XBusFrame::getBusTypeValue(protocolIdx));
//        if (wgFdEnable->isChecked()) {
//            addBusProtocol(m_sysConfWrite.protocols, subBusId?PROTOCOL_ID_CAN2_FD:PROTOCOL_ID_CAN1_FD);
//        }
//	}

//    quint8  propseg  = wgBtPrs->text().toUInt();
//    quint8  pseg1    = wgBtPs1->text().toUInt();
//    quint8  pseg2    = wgBtPs2->text().toUInt();
//    quint16 brp      = wgBtBrp->text().toUInt();
//    quint8  sjw      = wgBtSjw->text().toUInt();
//    quint32 bitrate  = wgBtRate->currentText().toUInt();
//    quint16 sptInt   = wgBtSpt->text().toDouble() * 10;
//    quint8  reserve1 = wgBtDiv8->text().toUInt();

//    if (AppGlobals::instance().isInfineonDevice()) { // CAN Classical, ICITS ...
//        if (wgRateMode->checkedId() == RATE_BY_PREDEFINED) {
//            quint16 freqRaw;
//            bool ret = XCmdFrame::getStdBaudrateDataByIndex(wgCanFreq->currentIndex(), &freqRaw);
//            if ((ret && (freqRaw != canConfRead.freq))) {
//                canFreqCmdSet(subBusId, freqRaw);
//            }
//        } else {
//            QByteArray raw;
//            quint8 isRateSetByManual = (wgRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//            raw = XCmdFrame::buildCanCmdSetBitTimingStd(subBusId, isRateSetByManual,
//                                                        propseg, pseg1, pseg2, brp, sjw,
//                                                        bitrate, sptInt, reserve1, 0);
//            pro->sendMsgRaw(raw);
//        }
//    } else { // NXP devices, CAN FD support, WIZBUS ...
//        {
//            QByteArray raw;
//            XCmdFrame::TRAFFIC_MODE mode;
//            if (rbTurboMode->isChecked()) {
//                mode = XCmdFrame::TurboMode;
//            } else {
//                mode = XCmdFrame::FIFOMode;
//            }
//            raw = XCmdFrame::buildCanCmdEnableTrafficMode(subBusId, mode);
//            pro->sendMsgRaw(raw);
//        }
//        if ((wgRateMode->checkedId() == RATE_BY_PREDEFINED) &&
//                (wgFDRateMode->checkedId() == RATE_BY_PREDEFINED) ) {
//            //
//            // Since arbi rate and data rate configured by one command, we use
//            // old commands only when all rates are configured by predefined
//            //
//            quint8 isRateSetByManual = (wgRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//            quint8 isFDRateSetByManual = (wgFDRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//            quint8 fdEnable = wgFdEnable->isChecked()?1:0;
//            quint8 fdBrsEnable = wgFdBrsEnable->isChecked()?1:0;
//            quint8 fdArbiRate = wgCanFreq->currentIndex();
//            quint8 fdDataRate = wgFdDataRate->currentIndex();

//            if ((canConfRead.fdEnable != fdEnable)
//                    || (canConfRead.fdBrsEnable != fdBrsEnable)
//                    || (canConfRead.fdArbiRate != fdArbiRate)
//                    || (canConfRead.fdDataRate != fdDataRate)
//                    || (isRateSetByManual != canConfRead.isStdRateSetByManual)
//                    || (isFDRateSetByManual != canConfRead.isFDRateSetByManual)
//                    ) {
//                canFdOptionsCmdSet(subBusId, fdEnable, fdBrsEnable, fdArbiRate, fdDataRate);
//            }

//            // if new commands support, we need also set rate mode with new commands
//            if (AppGlobals::instance().isBTCmdSupport()) {
//                QByteArray raw;

//                quint8 isRateSetByManual = (wgRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//                if ((isRateSetByManual != canConfRead.isStdRateSetByManual)
//                        ) {
//                    raw = XCmdFrame::buildCanCmdSetBitTimingStd(subBusId, isRateSetByManual,
//                                                                propseg, pseg1, pseg2, brp, sjw,
//                                                                bitrate, sptInt, reserve1, 0);
//                    pro->sendMsgRaw(raw);
//                }

//                isRateSetByManual = (wgFDRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//                propseg = wgFDBtPrs->text().toUInt();
//                pseg1 = wgFDBtPs1->text().toUInt();
//                pseg2 = wgFDBtPs2->text().toUInt();
//                brp = wgFDBtBrp->text().toUInt();
//                sjw = wgFDBtSjw->text().toUInt();
//                bitrate = wgFDBtRate->currentText().toUInt();
//                sptInt = wgFDBtSpt->text().toDouble() * 10;
//                if ((isRateSetByManual != canConfRead.isFDRateSetByManual)
//                        ) {
//                    raw = XCmdFrame::buildCanCmdSetBitTimingFD(subBusId, isRateSetByManual,
//                                                                propseg, pseg1, pseg2, brp, sjw,
//                                                                bitrate, sptInt, 0, 0);
//                    pro->sendMsgRaw(raw);
//                }
//            }
//        } else {
//            // new commands will be used, BTCmd must has been supported
//            QByteArray raw;

//            quint8 isRateSetByManual = (wgRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//            if ((isRateSetByManual != canConfRead.isStdRateSetByManual)
//                    || (propseg != canConfRead.stdBt.propseg)
//                    || (pseg1 != canConfRead.stdBt.pseg1)
//                    || (pseg2 != canConfRead.stdBt.pseg2)
//                    || (brp != canConfRead.stdBt.brp)
//                    || (sjw != canConfRead.stdBt.sjw)
//                    || (reserve1 != canConfRead.stdBt.reserve1)
//                    ) {
//                raw = XCmdFrame::buildCanCmdSetBitTimingStd(subBusId, isRateSetByManual,
//                                                            propseg, pseg1, pseg2, brp, sjw,
//                                                            bitrate, sptInt, reserve1, 0);
//                pro->sendMsgRaw(raw);
//            }


//            quint8 fdEnable = wgFdEnable->isChecked()?1:0;
//            quint8 fdBrsEnable = wgFdBrsEnable->isChecked()?1:0;
//            if ((fdEnable != canConfRead.fdEnable)
//                    || (fdBrsEnable != canConfRead.fdBrsEnable)
//                    ) {
//                raw = XCmdFrame::buildCanCmdSetFdEnable(subBusId, fdEnable, fdBrsEnable);
//                pro->sendMsgRaw(raw);
//            }


//            isRateSetByManual = (wgFDRateMode->checkedId() == RATE_BY_PREDEFINED)?0:1;
//            propseg = wgFDBtPrs->text().toUInt();
//            pseg1 = wgFDBtPs1->text().toUInt();
//            pseg2 = wgFDBtPs2->text().toUInt();
//            brp = wgFDBtBrp->text().toUInt();
//            sjw = wgFDBtSjw->text().toUInt();
//            bitrate = wgFDBtRate->currentText().toUInt();
//            sptInt = wgFDBtSpt->text().toDouble() * 10;
//            if ((isRateSetByManual != canConfRead.isFDRateSetByManual)
//                    || (propseg != canConfRead.fdBt.propseg)
//                    || (pseg1 != canConfRead.fdBt.pseg1)
//                    || (pseg2 != canConfRead.fdBt.pseg2)
//                    || (brp != canConfRead.fdBt.brp)
//                    || (sjw != canConfRead.fdBt.sjw)
//                    ) {
//                raw = XCmdFrame::buildCanCmdSetBitTimingFD(subBusId, isRateSetByManual,
//                                                            propseg, pseg1, pseg2, brp, sjw,
//                                                            bitrate, sptInt, 0, 0);
//                pro->sendMsgRaw(raw);
//            }
//        }
//    }

//#ifndef F_NO_DEBUG
//	qDebug() << QObject::tr("canType = %1, trcvMode = %2; type: %3, %4, %5; mode: %6, %7, %8, %9, %10").\
//		arg(canConfRead.canType).\
//		arg(canConfRead.trcvMode).\
////        arg(wgTypeHsCan->isChecked()).\
////        arg(wgTypeFtCan->isChecked()).\
////        arg(wgTypeSwCan->isChecked()).
//        arg(wgModeNormal->isChecked()).\
//        arg(wgModeStandBy->isChecked()).\
//        arg(wgModeHspeed->isChecked()).\
//        arg(wgModeSleep->isChecked()).\
//        arg(wgModeHv->isChecked());
//#endif

//    if /*((wgTypeHsCan->isChecked() && (canConfRead.canType != 0))
//            || (wgTypeFtCan->isChecked() && (canConfRead.canType != 1))
//            || (wgTypeSwCan->isChecked() && (canConfRead.canType != 2))*/
//             ((wgModeNormal->isChecked() && (canConfRead.trcvMode != 0))
//            || (wgModeStandBy->isChecked() && (canConfRead.trcvMode != 2))
//            || (wgModeSleep->isChecked() && (canConfRead.trcvMode != 1))
//            || (wgModeHspeed->isChecked() && (canConfRead.trcvMode != 3))
//            || (wgModeHv->isChecked() && (canConfRead.trcvMode != 4)))
//		canModeChanged = true;

//#ifndef F_NO_DEBUG
//	qDebug() << QObject::tr("canModeChanged = %1").arg(canModeChanged);
//#endif

//	if (!canModeChanged) {
//		return;
//	}

    //canModeCmdSet(subBusId, wgTypeHsCan, wgTypeSwCan, wgTypeFtCan, wgModeNormal, wgModeStandBy, wgModeSleep, wgModeHspeed, wgModeHv);
}

void DeviceConfig::feedbackLIN(int subBusId, QGroupBox *linEnable, QComboBox *lversion, QLineEdit *speed, QCheckBox *cksum)
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
//    QString curDevName = ui->availableDevice->currentText();

    ConnObject &con = AppSingleton<ConnObject>::instance();
    QString curDevName = con.getRealName(curchn);

    if (curDevName == "")
    {
        return;
    }

    bool o = true;

    unsigned short curda = QByteArray(ui->linSpeed1->text().toUtf8()).toUInt();


    //lin 波特率
    int a = wbSetLinBaudrate((wb_int8_t *)curDevName.toLatin1().data(),curda);

    //lin 下位机版本 version，0：lin1.3 1:lin2.0
    int b = wbSetLinVersion((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)(uintptr_t) lversion->currentIndex());

    //lin 添加消息
    QTableWidget *tableWidget = ui->tblLIN1SST;
    int row = tableWidget->rowCount();
    for (int raw = 0; raw < row; raw++)
    {
        QString m_id = tableWidget->item(raw,1)->text().mid(2,-1);
        bool m_ckm = getTableCheckBoxStatus(raw, LIN_SST_ST::COL_CKSUM, tableWidget)?1:0;
//        QString m_ckm = tableWidget->item(raw,2)->text();
//        QByteArray m_data;
//        m_data.resize(1024);
        unsigned char *m_data;
//        int m_data = tableWidget->item(raw,3)->text().toUInt(&o,16);
        QString temp_data = tableWidget->item(raw,3)->text().trimmed().replace(" ", "");
        if (temp_data.size()%2 != 0)
        {
            temp_data = "0"+temp_data;
        }
        QByteArray dataStr = QByteArray::fromHex(temp_data.toLatin1());
        m_data = (unsigned char*)(dataStr.data());



//        m_data = temp_data.toInt(&o,16);
        int Bytesize = qCeil(temp_data.size()/2);

//        uint Bytesize = ceil(temp_data.size()/2);
//        for (int j =0;j<Bytesize;++j )
//        {
//            QString hexstring = (temp_data.mid(j*2,2));
//            m_data[j] = hexstring.toUInt(&o,16);
//        }
//        QString len = QString::number(sizeof(m_data));
        bool enable = getTableCheckBoxStatus(raw, LIN_SST_ST::COL_ENABLE, tableWidget)?1:0;
        int c = wbSetLinSlaveData((const wb_int8_t *)curDevName.toLatin1().data(),
                            (wb_uint8_t) m_id.toUInt(&o,16) /*ID范围为 0x00-0x3f*/,
                            m_data,
                            (wb_uint8_t)Bytesize,
                            (wb_uint8_t)m_ckm,
                                  1);
        unsigned char temp = m_id.toUInt(&o,16);
//        unsigned char temp1 = m_data.toUInt(&o,16);
        int d = wbEnableLinSlaveData((const wb_int8_t *)curDevName.toLatin1().data(),
                            (wb_uint8_t)m_id.toUInt(&o,16), /*当id==0xff时，操作所有已配置消息，id在[0x00,0x3f]之间时，操作单个id*/
                            (wb_uint8_t)enable,
                                     1);

    }


	QByteArray raw;
    LIN_CONF_ST &linConfWrite = m_sysConfWrite.linConf[subBusId];
    LIN_CONF_ST &linConfRead = m_sysConfRead.linConf[subBusId];

	// if we hasn't get all of the config from device, don't set
    if (!m_isFeedBackLinEnable[subBusId]) {
		return;
	}

    quint8 protocolIdx = subBusId?BUS_LIN2:BUS_LIN1;
	if (linEnable->isChecked()) {
		addBusProtocol(m_sysConfWrite.protocols, XBusFrame::getBusTypeValue(protocolIdx));
	}

	linConfWrite.ver = XCmdFrame::getLinVersionByDescription(lversion->currentText());

	if ((linConfWrite.ver != 0) && (linConfWrite.ver != linConfRead.ver)) {
        raw = XCmdFrame::buildLinCmdSetVersion(subBusId, linConfWrite.ver);
//		pro->sendMsgRaw(raw);
	}

	linConfWrite.baudrate = speed->text().toULong();
	if (linConfWrite.baudrate != linConfRead.baudrate) {
        raw = XCmdFrame::buildLinCmdSetBaudrate(subBusId, linConfWrite.baudrate);
//		pro->sendMsgRaw(raw);
	}

	linConfWrite.autochksum = (cksum->checkState() == Qt::Unchecked) ? 0 : 1;
	if (linConfWrite.autochksum != linConfRead.autochksum) {
        raw = XCmdFrame::buildLinCmdSetAutoChecksum(subBusId, linConfWrite.autochksum);
//		pro->sendMsgRaw(raw);
	}

    feedbackSSTTable(subBusId);
}

void DeviceConfig::feedbackInterfaceTree()
{

}

void DeviceConfig::feedbackProtocols()
{
	bool needUpdate = false;
	quint8 *protocolsRead = m_sysConfRead.protocols;
	quint8 *protocolsWrite = m_sysConfWrite.protocols;

	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		if (protocolsRead[i] != 0) {
			if (!isBusProtocolEnable(protocolsWrite, protocolsRead[i])) {
				// not found in write protocols, remove it
				needUpdate = true;
				protocolsRead[i] = 0;
			}
		}
	}

	for (int i = 0; i < CONF_PROTO_NUM; ++i) {
		if (protocolsWrite[i] != 0) {
			if (addBusProtocol(protocolsRead, protocolsWrite[i]) == 1) {
				needUpdate = true;
			}
		}
	}

	if (needUpdate == true) {
		QByteArray baProtocols;
		for (int i = 0; i < CONF_PROTO_NUM; ++i) {
			if (protocolsRead[i] != 0) {
				baProtocols.append(protocolsRead[i]);
			}
		}
#ifndef F_NO_DEBUG
		qDebug() << "write protocols = " << Utils::Base::formatByteArray(&baProtocols);
#endif
		QByteArray raw = XCmdFrame::buildCfgCmdSetSSBusProtocols(baProtocols);
//		pro->sendMsgRaw(raw);
    }
}

void DeviceConfig::feedbackFr(int subBusId)
{
    Q_UNUSED(subBusId)
    addBusProtocol(m_sysConfWrite.protocols, XBusFrame::getBusTypeValue(BUS_FLEXRAY1));
}

void DeviceConfig::initFR1ProtocolTable()
{
    QStringList tblHeader;
    tblHeader<<"Parameter"<<"Custom"<<"Database"<<"Unit"<<"Description";
    ui->tblFR1Protocol->setColumnCount(FR_CONF_ST::COL_COUNT);
    ui->tblFR1Protocol->setHorizontalHeaderLabels(tblHeader);

    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_NAME, 180);
    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_CUSTOM, 70);
    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_DATABASE, 70);
    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_DESCRIPTION, 260);

    QFont font("Lucida Console", 8, QFont::Normal, false);
    ui->tblFR1Protocol->setFont(font);
    setTableStyle(ui->tblFR1Protocol);
}

void DeviceConfig::appendFR1ProtocolTblRowItems(int row,
        const QString &name, const QString &unit, const QString description,
        const QString &customValue, const QString &dbValue)
{
    QTableWidget *tableWidget = ui->tblFR1Protocol;
    QTableWidgetItem *item;

    addRow(tableWidget, FR_CONF_ST::COL_COUNT);

    item = tableWidget->item(row, FR_CONF_ST::COL_NAME);
    item->setText(name);
    item->setFlags(item->flags() & (~Qt::ItemIsEditable));
    item = tableWidget->item(row, FR_CONF_ST::COL_UNIT);
    item->setText(unit);
    item->setFlags(item->flags() & (~Qt::ItemIsEditable));
    item = tableWidget->item(row, FR_CONF_ST::COL_DESCRIPTION);
    item->setText(description);
    item->setToolTip(description);
    item->setFlags(item->flags() & (~Qt::ItemIsEditable));
    item = tableWidget->item(row, FR_CONF_ST::COL_DATABASE);
    item->setText(dbValue);
    item->setFlags(item->flags() & (~Qt::ItemIsEditable));
    item = tableWidget->item(row, FR_CONF_ST::COL_CUSTOM);
    item->setText(customValue);
}

//void DeviceConfig::updateFr1ProtocolTableCluster(const fr_ClusterParameters &cluster)
//{
//    QTableWidget *tableWidget = ui->tblFR1Protocol;
//    QTableWidgetItem *item;
//    int row;

//#define UPDATE_PARAM_C(id, cV) {                                \
//    row = g_frClusterItemInfos.value(id).rowIndex;              \
//    item = tableWidget->item(row, FR_CONF_ST::COL_CUSTOM);      \
//    item->setText(QString::number((cV)));                       \
//}

//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gColdstartAttempts,
//                   cluster.gColdstartAttempts);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdActionPointOffset,
//                   cluster.gdActionPointOffset);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdCASRxLowMax,
//                   cluster.gdCASRxLowMax);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdDynamicSlotIdlePhase,
//                   cluster.gdDynamicSlotIdlePhase);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdMinislot,
//                   cluster.gdMinislot);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdMinislotActionPointOffset,
//                   cluster.gdMinislotActionPointOffset);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdStaticSlot,
//                   cluster.gdStaticSlot);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdSymbolWindow,
//                   cluster.gdSymbolWindow);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdTSSTransmitter,
//                   cluster.gdTSSTransmitter);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolRxIdle,
//                   cluster.gdWakeupSymbolRxIdle);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolRxLow,
//                   cluster.gdWakeupSymbolRxLow);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolRxWindow,
//                   cluster.gdWakeupSymbolRxWindow);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolTxIdle,
//                   cluster.gdWakeupSymbolTxIdle);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolTxLow,
//                   cluster.gdWakeupSymbolTxLow);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gListenNoise,
//                   cluster.gListenNoise);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gMacroPerCycle,
//                   cluster.gMacroPerCycle);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gMaxWithoutClockCorrectionFatal,
//                   cluster.gMaxWithoutClockCorrectionFatal);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gMaxWithoutClockCorrectionPassive,
//                   cluster.gMaxWithoutClockCorrectionPassive);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gNumberOfMinislots,
//                   cluster.gNumberOfMinislots);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gNumberOfStaticSlots,
//                   cluster.gNumberOfStaticSlots);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gOffsetCorrectionStart,
//                   cluster.gOffsetCorrectionStart);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gPayloadLengthStatic,
//                   cluster.gPayloadLengthStatic);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gSyncNodeMax,
//                   cluster.gSyncNodeMax);
//    UPDATE_PARAM_C(XCmdFrame::eFrCp_gNetworkManagementVectorLength,
//                   cluster.gNetworkManagementVectorLength);

//#undef UPDATE_PARAM_C

//}

//void DeviceConfig::updateFr1ProtocolTableNode(const fr_NodeParameters &node)
//{
//    QTableWidget *tableWidget = ui->tblFR1Protocol;
//    QTableWidgetItem *item;
//    int row;

//#define UPDATE_PARAM_N(id, cV) {                                \
//    row = g_frNodeItemInfos.value(id).rowIndex;                 \
//    item = tableWidget->item(row, FR_CONF_ST::COL_CUSTOM);      \
//    item->setText(QString::number((cV)));                       \
//}

//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pAllowHaltDueToClock,
//                   node.pAllowHaltDueToClock);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pAllowPassiveToActive,
//                   node.pAllowPassiveToActive);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pdAcceptedStartupRange,
//                   node.pdAcceptedStartupRange);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pClusterDriftDamping,
//                   node.pClusterDriftDamping);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pDecodingCorrection,
//                   node.pDecodingCorrection);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pDelayCompensation_A,
//                   node.pDelayCompensation_A);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pDelayCompensation_B,
//                   node.pDelayCompensation_B);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pdListenTimeout,
//                   node.pdListenTimeout);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pExternOffsetCorrection,
//                   node.pExternOffsetCorrection);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pExternRateCorrection,
//                   node.pExternRateCorrection);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pKeySlotId,
//                   node.pKeySlotId);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pKeySlotUsedForStartup,
//                   node.pKeySlotUsedForStartup);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pKeySlotUsedForSync,
//                   node.pKeySlotUsedForSync);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pLatestTx,
//                   node.pLatestTx);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMacroInitialOffset_A,
//                   node.pMacroInitialOffset_A);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMacroInitialOffset_B,
//                   node.pMacroInitialOffset_B);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMicroInitialOffset_A,
//                   node.pMicroInitialOffset_A);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMicroInitialOffset_B,
//                   node.pMicroInitialOffset_B);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMicroPerCycle,
//                   node.pMicroPerCycle);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pOffsetCorrectionOut,
//                   node.pOffsetCorrectionOut);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pRateCorrectionOut,
//                   node.pRateCorrectionOut);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pSingleSlotEnabled,
//                   node.pSingleSlotEnabled);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pWakeupChannel,
//                   node.pWakeupChannel);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pWakeupPattern,
//                   node.pWakeupPattern);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pPayloadLengthDynMax,
//                   node.pPayloadLengthDynMax);

//#undef UPDATE_PARAM_N
//}

void DeviceConfig::resetFR1ProtocolTable()
{
    ui->tblFR1Protocol->setRowCount(0);
    ui->tblFR1Protocol->clearContents();
}

//void DeviceConfig::fillFR1ProtocolTable()
//{
//    QTableWidget *tableWidget = ui->tblFR1Protocol;
//    int row = 0;
//    FR_CONF_ST &conf = m_sysConfRead.frConf;
//    quint8 id = 0;

//    const ASAM::FIBEX::FBCluster *fbCluster = nullptr;
//    const ASAM::FIBEX::FBEcu* fbEcu = nullptr;
//    ASAM::FIBEX::File *pFibexFile = DataBaseManager::Instance()->getFibexHandler(BUS_FLEXRAY1);
//    if (pFibexFile) {
//        fbCluster = pFibexFile->fibex()->getFirstCluster();
//        ui->ckIsFR1DbUsed->setEnabled(true);
//    } else {
//        ui->ckIsFR1DbUsed->setDisabled(true);
//    }

//    ui->cbFR1DbName->clear();
//    ui->cbFR1Controller->clear();
//    if (fbCluster) {
//        ui->cbFR1DbName->addItem(fbCluster->name());
//        const ASAM::FIBEX::FBChannel *channel = pFibexFile->fibex()->getChannelByName();
//        if (channel) {
//            for (ASAM::FIBEX::FBEcu *ecu : channel->m_ecus) {
//                ui->cbFR1Controller->addItem(ecu->name(), QVariant::fromValue(ecu));
//            }
//        }

////        int index = ui->cbFR1Controller->findText(m_frCtrollerName);
////        if (index != -1) {
////            ui->cbFR1Controller->setCurrentIndex(index);
////        } else {
////            ui->cbFR1Controller->setCurrentIndex(0);
////        }
//        ui->cbFR1Controller->setCurrentIndex(m_frControllerIndex);
//    }

//    QString dbValue;
////    dbValue = fbCluster?QString::number(fbCluster->m_frCluster->m_speed/1000000, 'f', 2):"";
////    appendFR1ProtocolTblRowItems(row++, "Baudrate", "MHz",
////                                "Description",
////                                QString::number(conf.speed, 'f', 2),
////                                dbValue);


//#define READ_PARAM_C(id, dV, cV)                                            \
//{                                                                           \
//    g_frClusterItemInfos[id].rowIndex = row;                                \
//    QString dbValueStr = (fbCluster&&fbCluster->m_frCluster)?QString::number((dV)):""; \
//    appendFR1ProtocolTblRowItems(row++,                                     \
//                                 g_frClusterItemInfos[id].name,             \
//                                 g_frClusterItemInfos[id].unit,             \
//                                 g_frClusterItemInfos[id].description,      \
//                                 QString::number((cV)),                     \
//                                 dbValueStr);                               \
//}

//#define READ_PARAM_C_X1(id, dV, cV, cond)                                   \
//{                                                                           \
//    g_frClusterItemInfos[id].rowIndex = row;                                \
//    QString dbValueStr = (cond)?QString::number((dV)):"";                   \
//    appendFR1ProtocolTblRowItems(row++,                                     \
//                                 g_frClusterItemInfos[id].name,             \
//                                 g_frClusterItemInfos[id].unit,             \
//                                 g_frClusterItemInfos[id].description,      \
//                                 QString::number((cV)),                     \
//                                 dbValueStr);                               \
//}

////    READ_PARAM_C(XCmdFrame::eFrCp_gColdstartAttempts,
////                 fbCluster->m_frCluster->m_coldStartAttempts,
////                 conf.cluster.gColdstartAttempts);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdActionPointOffset,
////                 fbCluster->m_frCluster->m_actionPointOffset,
////                 conf.cluster.gdActionPointOffset);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdCASRxLowMax,
////                 fbCluster->m_frCluster->m_casRxLowMax,
////                 conf.cluster.gdCASRxLowMax);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdDynamicSlotIdlePhase,
////                 fbCluster->m_frCluster->m_dynamicSlotIdlePhase,
////                 conf.cluster.gdDynamicSlotIdlePhase);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdMinislot,
////                 fbCluster->m_frCluster->m_miniSlot,
////                 conf.cluster.gdMinislot);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdMinislotActionPointOffset,
////                 fbCluster->m_frCluster->m_minislotActionPointOffset,
////                 conf.cluster.gdMinislotActionPointOffset);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdStaticSlot,
////                 fbCluster->m_frCluster->m_staticSlot,
////                 conf.cluster.gdStaticSlot);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdSymbolWindow,
////                 fbCluster->m_frCluster->m_symbolWindow,
////                 conf.cluster.gdSymbolWindow);

////    READ_PARAM_C(XCmdFrame::eFrCp_gdTSSTransmitter,
////                 fbCluster->m_frCluster->m_TSSTransmitter,
////                 conf.cluster.gdTSSTransmitter);

////    READ_PARAM_C_X1(XCmdFrame::eFrCp_gdWakeupSymbolRxIdle,
////                    fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolRxIdle,
////                    conf.cluster.gdWakeupSymbolRxIdle,
////                    (fbCluster && fbCluster->m_frCluster && fbCluster->m_frCluster->m_wakeUp));

////    READ_PARAM_C_X1(XCmdFrame::eFrCp_gdWakeupSymbolRxLow,
////                    fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolRxLow,
////                    conf.cluster.gdWakeupSymbolRxLow,
////                    (fbCluster && fbCluster->m_frCluster && fbCluster->m_frCluster->m_wakeUp));

////    READ_PARAM_C_X1(XCmdFrame::eFrCp_gdWakeupSymbolRxWindow,
////                    fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolRxWindow,
////                    conf.cluster.gdWakeupSymbolRxWindow,
////                    (fbCluster && fbCluster->m_frCluster && fbCluster->m_frCluster->m_wakeUp));

////    READ_PARAM_C_X1(XCmdFrame::eFrCp_gdWakeupSymbolTxIdle,
////                    *fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolTxIdle,
////                    conf.cluster.gdWakeupSymbolTxIdle,
////                    (fbCluster
////                     && fbCluster->m_frCluster
////                     && fbCluster->m_frCluster->m_wakeUp
////                     && fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolTxIdle));

////    READ_PARAM_C_X1(XCmdFrame::eFrCp_gdWakeupSymbolTxLow,
////                    *fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolTxLow,
////                    conf.cluster.gdWakeupSymbolTxLow,
////                    (fbCluster
////                     && fbCluster->m_frCluster
////                     && fbCluster->m_frCluster->m_wakeUp
////                     && fbCluster->m_frCluster->m_wakeUp->m_wakeUpSymbolTxLow));

////    READ_PARAM_C(XCmdFrame::eFrCp_gListenNoise,
////                 fbCluster->m_frCluster->m_listenNoise,
////                 conf.cluster.gListenNoise);

////    READ_PARAM_C(XCmdFrame::eFrCp_gMacroPerCycle,
////                 fbCluster->m_frCluster->m_macroPerCycle,
////                 conf.cluster.gMacroPerCycle);

////    READ_PARAM_C(XCmdFrame::eFrCp_gMaxWithoutClockCorrectionFatal,
////                 fbCluster->m_frCluster->m_maxWithoutClockCorrectionFatal,
////                 conf.cluster.gMaxWithoutClockCorrectionFatal);

////    READ_PARAM_C(XCmdFrame::eFrCp_gMaxWithoutClockCorrectionPassive,
////                 fbCluster->m_frCluster->m_maxWithoutClockCorrectionPassive,
////                 conf.cluster.gMaxWithoutClockCorrectionPassive);

////    READ_PARAM_C(XCmdFrame::eFrCp_gNumberOfMinislots,
////                 fbCluster->m_frCluster->m_numberOfMinislots,
////                 conf.cluster.gNumberOfMinislots);

////    READ_PARAM_C(XCmdFrame::eFrCp_gNumberOfStaticSlots,
////                 fbCluster->m_frCluster->m_numberOfStaticSlots,
////                 conf.cluster.gNumberOfStaticSlots);

////    READ_PARAM_C(XCmdFrame::eFrCp_gOffsetCorrectionStart,
////                 fbCluster->m_frCluster->m_offsetCorrectionStart,
////                 conf.cluster.gOffsetCorrectionStart);

////    READ_PARAM_C(XCmdFrame::eFrCp_gPayloadLengthStatic,
////                 fbCluster->m_frCluster->m_payloadLengthStatic,
////                 conf.cluster.gPayloadLengthStatic);

////    READ_PARAM_C(XCmdFrame::eFrCp_gSyncNodeMax,
////                 fbCluster->m_frCluster->m_syncNodeMax,
////                 conf.cluster.gSyncNodeMax);

////    READ_PARAM_C(XCmdFrame::eFrCp_gNetworkManagementVectorLength,
////                 fbCluster->m_frCluster->m_networkManagementVectorLength,
////                 conf.cluster.gNetworkManagementVectorLength);

//    ASAM::FIBEX::FRControllerType *frController = nullptr;
//    ASAM::FIBEX::FRConnectorType *frConnector = nullptr;
//    if (ui->cbFR1Controller->count()) {
//        fbEcu = ui->cbFR1Controller->currentData().value<ASAM::FIBEX::FBEcu *>();
//        //qDebug() << *fbEcu;

//        if (fbEcu && fbEcu->m_fxEcu) {
//            if (fbEcu->m_fxEcu->m_controllers.count()) {
//                frController = fbEcu->m_fxEcu->m_controllers.values().at(0);
//            }
//            if (fbEcu->m_fxEcu->m_connectors.count()) {
//                frConnector = fbEcu->m_fxEcu->m_connectors.values().at(0);
//            }
//        }
//    }

//#define READ_PARAM_N_X1(id, dV, cV, cond)                               \
//{                                                                       \
//    g_frNodeItemInfos[id].rowIndex = row;                               \
//    QString dbValueStr = (cond)?QString::number((dV)):"";               \
//    appendFR1ProtocolTblRowItems(row++,                                 \
//                                 g_frNodeItemInfos[id].name,            \
//                                 g_frNodeItemInfos[id].unit,            \
//                                 g_frNodeItemInfos[id].description,     \
//                                 QString::number((cV)),                 \
//                                 dbValueStr);                           \
//}

////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pAllowHaltDueToClock,
////                    frController->m_allowHaltDueToClock,
////                    conf.node.pAllowHaltDueToClock,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pAllowPassiveToActive,
////                    frController->m_allowPassiveToActive,
////                    conf.node.pAllowPassiveToActive,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pdAcceptedStartupRange,
////                    frController->m_acceptedStartupRange,
////                    conf.node.pdAcceptedStartupRange,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pClusterDriftDamping,
////                    frController->m_clusterDriftDamping,
////                    conf.node.pClusterDriftDamping,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pDecodingCorrection,
////                    frController->m_decodingCorrection,
////                    conf.node.pDecodingCorrection,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pDelayCompensation_A,
////                    frController->m_delayCompensationA,
////                    conf.node.pDelayCompensation_A,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pDelayCompensation_B,
////                    frController->m_delayCompensationB,
////                    conf.node.pDelayCompensation_B,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pdListenTimeout,
////                    frController->m_listenTimeout,
////                    conf.node.pdListenTimeout,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pExternOffsetCorrection,
////                    frController->m_externOffsetCorrection,
////                    conf.node.pExternOffsetCorrection,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pExternRateCorrection,
////                    frController->m_externRateCorrection,
////                    conf.node.pExternRateCorrection,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pKeySlotId,
////                    frController->m_keySlotUsage.m_keySlotId,
////                    conf.node.pKeySlotId,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pKeySlotUsedForStartup,
////                    (frController->m_keySlotUsage.m_keySlotUsage == ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::STARTUP_SYNC)?1:0,
////                    conf.node.pKeySlotUsedForStartup,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pKeySlotUsedForSync,
////                    (frController->m_keySlotUsage.m_keySlotUsage != ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::NONE)?1:0,
////                    conf.node.pKeySlotUsedForSync,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pLatestTx,
////                    frController->m_latestTx,
////                    conf.node.pLatestTx,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pMacroInitialOffset_A,
////                    frController->m_macroInitialOffsetA,
////                    conf.node.pMacroInitialOffset_A,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pMacroInitialOffset_B,
////                    frController->m_macroInitialOffsetB,
////                    conf.node.pMacroInitialOffset_B,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pMicroInitialOffset_A,
////                    frController->m_microInitialOffsetA,
////                    conf.node.pMicroInitialOffset_A,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pMicroInitialOffset_B,
////                    frController->m_microInitialOffsetB,
////                    conf.node.pMicroInitialOffset_B,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pMicroPerCycle,
////                    frController->m_microPerCycle,
////                    conf.node.pMicroPerCycle,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pOffsetCorrectionOut,
////                    frController->m_offsetCorrectionOut,
////                    conf.node.pOffsetCorrectionOut,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pRateCorrectionOut,
////                    frController->m_rateCorrectionOut,
////                    conf.node.pRateCorrectionOut,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pSingleSlotEnabled,
////                    frController->m_singleSlotEnabled,
////                    conf.node.pSingleSlotEnabled,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pWakeupChannel,
////                    frConnector->m_wakeUpChannel,
////                    conf.node.pWakeupChannel,
////                    frConnector);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pWakeupPattern,
////                    frController->m_wakeUpPattern,
////                    conf.node.pWakeupPattern,
////                    frController);
////    READ_PARAM_N_X1(XCmdFrame::eFrNp_pPayloadLengthDynMax,
////                    frController->m_maxDynamicPayloadLength,
////                    conf.node.pPayloadLengthDynMax,
////                    frController);

//#undef READ_PARAM_N_X1

//    tableWidget->setCurrentItem(NULL);
//}

//static inline void fr1ProtocolConfigure(quint8 category, quint8 id, quint64 value, IProject *pro)
//{
//    QByteArray ba;
//    ba = XCmdFrame::buildFlexRayCmdSetParam(category, id, value);
//    pro->sendMsgRaw(ba);
//}

//static inline void fr1SetClusterParameter(quint8 id,
//                                          quint64 oldValue,
//                                          QTableWidget *tableWidget,
//                                          int col,
//                                          IProject *pro)
//{
//    if (!g_frClusterItemInfos.contains(id))
//        return;

//    int row = g_frClusterItemInfos.value(id).rowIndex;
//    QTableWidgetItem *item = tableWidget->item(row, col);
//    quint64 v = item->text().toULongLong();

//    if (oldValue != v) {
//        fr1ProtocolConfigure(XCmdFrame::eFrPcCluster,
//                             id,
//                             v, pro);
//    }
//}

//static inline void fr1SetNodeParameter(quint8 id,
//                                       quint64 oldValue,
//                                       QTableWidget *tableWidget,
//                                       int col,
//                                       IProject *pro)
//{
//    if (!g_frNodeItemInfos.contains(id))
//        return;

//    int row = g_frNodeItemInfos.value(id).rowIndex;
//    QTableWidgetItem *item = tableWidget->item(row, col);
//    quint64 v = item->text().toULongLong();

//    if (oldValue != v) {
//        fr1ProtocolConfigure(XCmdFrame::eFrPcNode,
//                             id,
//                             v, pro);
//    }
//}

void DeviceConfig::feedBackFR1ProtocolTable()
{
    QTableWidget *tableWidget = ui->tblFR1Protocol;
    FR_CONF_ST &confRead = m_sysConfRead.frConf;
//    fr_ClusterParameters &cluster = confRead.cluster;
    int col = ui->ckIsFR1DbUsed->isChecked() ?
                FR_CONF_ST::COL_DATABASE :
                FR_CONF_ST::COL_CUSTOM;

#define SET_PARAM_C(id, cV)                                         \
    fr1SetClusterParameter(id,                                      \
                           static_cast<quint64>((cV)),              \
                           tableWidget, col, pro);

//    SET_PARAM_C(XCmdFrame::eFrCp_gColdstartAttempts,
//                cluster.gColdstartAttempts);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdActionPointOffset,
//                cluster.gdActionPointOffset);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdCASRxLowMax,
//                cluster.gdCASRxLowMax);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdDynamicSlotIdlePhase,
//                cluster.gdDynamicSlotIdlePhase);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdMinislot,
//                cluster.gdMinislot);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdMinislotActionPointOffset,
//                cluster.gdMinislotActionPointOffset);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdStaticSlot,
//                cluster.gdStaticSlot);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdSymbolWindow,
//                cluster.gdSymbolWindow);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdTSSTransmitter,
//                cluster.gdTSSTransmitter);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolRxIdle,
//                cluster.gdWakeupSymbolRxIdle);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolRxLow,
//                cluster.gdWakeupSymbolRxLow);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolRxWindow,
//                cluster.gdWakeupSymbolRxWindow);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolTxIdle,
//                cluster.gdWakeupSymbolTxIdle);
//    SET_PARAM_C(XCmdFrame::eFrCp_gdWakeupSymbolTxLow,
//                cluster.gdWakeupSymbolTxLow);
//    SET_PARAM_C(XCmdFrame::eFrCp_gListenNoise,
//                cluster.gListenNoise);
//    SET_PARAM_C(XCmdFrame::eFrCp_gMacroPerCycle,
//                cluster.gMacroPerCycle);
//    SET_PARAM_C(XCmdFrame::eFrCp_gMaxWithoutClockCorrectionFatal,
//                cluster.gMaxWithoutClockCorrectionFatal);
//    SET_PARAM_C(XCmdFrame::eFrCp_gMaxWithoutClockCorrectionPassive,
//                cluster.gMaxWithoutClockCorrectionPassive);
//    SET_PARAM_C(XCmdFrame::eFrCp_gNumberOfMinislots,
//                cluster.gNumberOfMinislots);
//    SET_PARAM_C(XCmdFrame::eFrCp_gNumberOfStaticSlots,
//                cluster.gNumberOfStaticSlots);
//    SET_PARAM_C(XCmdFrame::eFrCp_gOffsetCorrectionStart,
//                cluster.gOffsetCorrectionStart);
//    SET_PARAM_C(XCmdFrame::eFrCp_gPayloadLengthStatic,
//                cluster.gPayloadLengthStatic);
//    SET_PARAM_C(XCmdFrame::eFrCp_gSyncNodeMax,
//                cluster.gSyncNodeMax);
//    SET_PARAM_C(XCmdFrame::eFrCp_gNetworkManagementVectorLength,
//                cluster.gNetworkManagementVectorLength);

#undef SET_PARAM_C

//#define SET_PARAM_N(id, cV)                                         \
//    fr1SetNodeParameter(id,                                         \
//                        static_cast<quint64>((cV)),                 \
//                        tableWidget, col, pro);

//    fr_NodeParameters &node = confRead.node;

//    SET_PARAM_N(XCmdFrame::eFrNp_pAllowHaltDueToClock,
//                node.pAllowHaltDueToClock);
//    SET_PARAM_N(XCmdFrame::eFrNp_pAllowPassiveToActive,
//                node.pAllowPassiveToActive);
//    SET_PARAM_N(XCmdFrame::eFrNp_pdAcceptedStartupRange,
//                node.pdAcceptedStartupRange);
//    SET_PARAM_N(XCmdFrame::eFrNp_pClusterDriftDamping,
//                node.pClusterDriftDamping);
//    SET_PARAM_N(XCmdFrame::eFrNp_pDecodingCorrection,
//                node.pDecodingCorrection);
//    SET_PARAM_N(XCmdFrame::eFrNp_pDelayCompensation_A,
//                node.pDelayCompensation_A);
//    SET_PARAM_N(XCmdFrame::eFrNp_pDelayCompensation_B,
//                node.pDelayCompensation_B);
//    SET_PARAM_N(XCmdFrame::eFrNp_pdListenTimeout,
//                node.pdListenTimeout);
//    SET_PARAM_N(XCmdFrame::eFrNp_pExternOffsetCorrection,
//                node.pExternOffsetCorrection);
//    SET_PARAM_N(XCmdFrame::eFrNp_pExternRateCorrection,
//                node.pExternRateCorrection);
//    SET_PARAM_N(XCmdFrame::eFrNp_pKeySlotId,
//                node.pKeySlotId);
//    SET_PARAM_N(XCmdFrame::eFrNp_pKeySlotUsedForStartup,
//                node.pKeySlotUsedForStartup);
//    SET_PARAM_N(XCmdFrame::eFrNp_pKeySlotUsedForSync,
//                node.pKeySlotUsedForSync);
//    SET_PARAM_N(XCmdFrame::eFrNp_pLatestTx,
//                node.pLatestTx);
//    SET_PARAM_N(XCmdFrame::eFrNp_pMacroInitialOffset_A,
//                node.pMacroInitialOffset_A);
//    SET_PARAM_N(XCmdFrame::eFrNp_pMacroInitialOffset_B,
//                node.pMacroInitialOffset_B);
//    SET_PARAM_N(XCmdFrame::eFrNp_pMicroInitialOffset_A,
//                node.pMicroInitialOffset_A);
//    SET_PARAM_N(XCmdFrame::eFrNp_pMicroInitialOffset_B,
//                node.pMicroInitialOffset_B);
//    SET_PARAM_N(XCmdFrame::eFrNp_pMicroPerCycle,
//                node.pMicroPerCycle);
//    SET_PARAM_N(XCmdFrame::eFrNp_pOffsetCorrectionOut,
//                node.pOffsetCorrectionOut);
//    SET_PARAM_N(XCmdFrame::eFrNp_pRateCorrectionOut,
//                node.pRateCorrectionOut);
//    SET_PARAM_N(XCmdFrame::eFrNp_pSingleSlotEnabled,
//                node.pSingleSlotEnabled);
//    SET_PARAM_N(XCmdFrame::eFrNp_pWakeupChannel,
//                node.pWakeupChannel);
//    SET_PARAM_N(XCmdFrame::eFrNp_pWakeupPattern,
//                node.pWakeupPattern);
//    SET_PARAM_N(XCmdFrame::eFrNp_pPayloadLengthDynMax,
//                node.pPayloadLengthDynMax);

#undef SET_PARAM_N

}

void DeviceConfig::feedbackConfig()
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
//    feedBackFilterMessageTable();
    if (curindex == 2)
    {

        if (m_index == -1)
        {
            ConnObject &conobject= AppSingleton<ConnObject>::instance();
//            ui->curchannel->currentText()
            QString m_chnname = conobject.getRealName(ui->curchannel->currentText());//同步修改
//            QString curDevName = ui->availableDevice->currentText();
            //移除周期性消息
            wbDelCycleMsgInHw(m_chnname.toUtf8().constData(),m_index);
            m_index =0;

        }
        else
        {
            feedbackPeriodicMessageTable();
        }
    }
    if (curindex == 3)
    {
        feedbackCAN(0);
        //feedbackCAN(1);
    }

    if (curindex == 4)
    {
        feedbackLIN(0, ui->LINsetting, ui->linVersion1, ui->linSpeed1, ui->ckAutoCksum);
        //feedbackLIN(1, ui->cbLIN2Enable, ui->leLIN2Version, ui->leLIN2Speed, ui->ckLIN2AutoCksum);
    }


//    feedbackFr(0);
//    feedBackFR1ProtocolTable();
	
//    feedBackISOTP(0);
//    feedBackISOTP(1);
    if (curindex == 1)
    {
        feedbackIpSettings();

    }
    // compare write protocols and read protocols, if different set it
    //feedbackProtocols();
}

void DeviceConfig::feedbackIpSettings()
{
    /// @date: 2023.09.21 change by ly
    /// @brief:wizbus4 function changed

    bool o =true;
    //ip 地址
    int ip3 = ui->le_ipSeg3->text().toInt(&o,10);
    int ip2 = ui->le_ipSeg2->text().toInt(&o,10);
    int ip1 = ui->le_ipSeg1->text().toInt(&o,10);
    int ip0 = ui->le_ipSeg0->text().toInt(&o,10);
    wb_uint32_t m_ip1;
    m_ip1 = (ip3 << 24)+(ip2 << 16)+(ip1 << 8)+(ip0);
    //mask地址
    int mask3 = ui->le_subMaskSeg3->text().toInt(&o,10);
    int mask2 = ui->le_subMaskSeg2->text().toInt(&o,10);
    int mask1 = ui->le_subMaskSeg1->text().toInt(&o,10);
    int mask0 = ui->le_subMaskSeg0->text().toInt(&o,10);
    wb_uint32_t m_mask1;
    m_mask1 = (mask3 << 24)+(mask2 << 16)+(mask1 << 8)+(mask0);
    //网关
    int gateway3 = ui->le_defGateSeg3->text().toInt(&o,10);
    int gateway2 = ui->le_defGateSeg2->text().toInt(&o,10);
    int gateway1 = ui->le_defGateSeg1->text().toInt(&o,10);
    int gateway0 = ui->le_defGateSeg0->text().toInt(&o,10);
    wb_uint32_t m_gateway1;
    m_gateway1 = (gateway3 << 24)+(gateway2 << 16)+(gateway1 << 8)+(gateway0);

    //设备名称
    QString curDevName = ui->availableDevice->currentText();
    QByteArray ba=curDevName.toUtf8();


    wbSetIpAddress((char *)curDevName.toUtf8().constData(),
                   m_ip1,
                   m_mask1,
                   m_gateway1);

    //UDP port 设置
    unsigned short m_port = ui->le_port->text().toShort(&o,10);

    wbSetUdpPort((const wb_int8_t *)curDevName.toUtf8().constData(),m_port);
}

void DeviceConfig::configureIpSettings(quint32 ip, quint32 submask, quint32 gateWay, quint16 port)
{
    QByteArray raw;
    raw = XCmdFrame::buildCfgCmdSetEthIpSettings(ip, submask, gateWay);
//    pro->sendMsgRaw(raw);

    raw = XCmdFrame::buildCfgCmdSetEthPortSettings(port);
//    pro->sendMsgRaw(raw);
}

quint32 DeviceConfig::constructUint32FromUint8(quint8 seg0, quint8 seg1, quint8 seg2, quint8 seg3)
{
    quint32 num = 0;
    num = (seg3 << (3 * 8)) | (seg2 << (2 * 8)) | (seg1 << (1 * 8)) | (seg0 << (0 * 8));
    return num;
}

void DeviceConfig::loadBlankProject()
{
//	if(blockInterfaces.count() == 0) {
//		for(int i = WGTIDX_BEGIN; i < WGTIDX_END; i++) {

//			blockInterfaces[pageLabel[i]] = QString::number(i <= WGTIDX_LIN1);
//			blockInterfaces[pageLabel[i]][mode] = "0";
//            if(i == WGTIDX_CAN1 /*|| i == WGTIDX_CAN2*/) {
//				blockInterfaces[pageLabel[i]][type] = "0";
//				blockInterfaces[pageLabel[i]][freq] = "8";
//			}
//            else if(i == WGTIDX_LIN1) {
//				blockInterfaces[pageLabel[i]][version] = "5";
//				blockInterfaces[pageLabel[i]][freq] = "115200";
//			}
//		}
////		pro->setConfModify(0);
//	}
}

void DeviceConfig::on_btnCancel_clicked()
{
	/*
	   QTreeWidgetItem *interfaces = ui->treeWidget->topLevelItem(WGTIDX_INTERFACES);

	   for(int i = interfaces->childCount() - 1; i >= 0; i--)
	   delete interfaces->takeChild(i);

	   fillConfig();
	   */

    QWidget::hide();
}

void DeviceConfig::on_btnApply_clicked()
{
    feedbackConfig(); //把配置写入WIZBUS
    /// @date: 2023.01.30 change by MAHG
    /// @brief:写入结束后前端已经发送反馈了，没必要再拉取一次配置
//    on_btnRefresh_clicked(); //从WIZBUS读取配置
    m_responseTimeoutTimer->start(2000);
}

void DeviceConfig::on_btnRefresh_clicked()
{
	presentDataInitialize();
}

void DeviceConfig::on_btnPmTblClear_clicked()
{
    QString curresult;
    if (isChinese)
    {
        curresult = AppMessageBox::warning(this,"全部删除","消息将全部删除，是否继续？",{"确定","取消"});
    }
    else
    {
        curresult = AppMessageBox::warning(this,"Delete All","All messages will be deleted.Continue?",{"Yes","Cancel"});
    }
    if (curresult == "取消" || curresult == "Cancel")
    {
        return;
    }
    else
    {
        for(int i=0;i<PERIOD_MSG_NUM ;i++)
        {
            setTableCheckBoxStatus(i, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, false);
    //        QComboBox* box=qobject_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,PERIOD_CONF_ST::COL_BUS));
    //        if(box)
    //            box->setCurrentIndex(0);
            ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_ID)->setText("");
            ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_DELAY)->setText("0");
            ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_PERIOD)->setText("0");
            ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_FORMAT)->setText("");
            ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_DATA)->setText("");

    //        QByteArray raw;
    //        raw = XCmdFrame::buildCfgCmdPeriodicMessageDelete(i);
    //        pro->sendMsgRaw(raw);
        }

        m_index = -1;



    //    QList<QTableWidgetItem *> items = ui->tblPeriodicMsg->selectedItems();

    //    if (items.count() <= 0)
    //        return;

    //    for (int i = 0; i < items.count(); i++) {
    //        QTableWidgetItem *item = items[i];
    //        int col = item->column();
    //        switch (col) {
    //            case PERIOD_CONF_ST_t::COL_ENABLE:
    ////				item->setCheckState(Qt::Unchecked);
    //                setTableCheckBoxStatus(item->row(), col, ui->tblPeriodicMsg, false);
    //                break;
    //            case PERIOD_CONF_ST_t::COL_PERIOD:
    //            case PERIOD_CONF_ST_t::COL_DELAY:
    //                item->setText(QStringLiteral("0"));
    //                break;
    //            case PERIOD_CONF_ST_t::COL_BUS:
    //                {
    //                    QComboBox *cb = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(item->row(), col));
    //                    cb->setCurrentIndex(0);
    //                    break;
    //                }
    //            case PERIOD_CONF_ST_t::COL_ID:
    //                item->setText("");
    //                break;
    //            case PERIOD_CONF_ST_t::COL_DATA:
    //                item->setText("");
    //                break;
    //            default:
    //                break;
    //        }
    //        QByteArray raw;
    //        raw = XCmdFrame::buildCfgCmdPeriodicMessageDelete(i);
    //        pro->sendMsgRaw(raw);
    //    }

    }

}

void DeviceConfig::on_btnPmTblEnAll_clicked()
{
	for (int row = 0; row < PERIOD_MSG_NUM; row++) {
		QString s = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text();
		if (!s.isEmpty()) {
            setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, true);
//			ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ENABLE)->setCheckState(Qt::Checked);

		}
	}
}

void DeviceConfig::on_btnPmTblDisAll_clicked()
{
	for (int row = 0; row < PERIOD_MSG_NUM; row++) {
		PERIOD_CONF_ST &conf = m_sysConfRead.periodConf[row];
		QString s = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text();
		if (!s.isEmpty()) {
            setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, false);
//			ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ENABLE)->setCheckState(Qt::Unchecked);
		}
	}
}

void DeviceConfig::handle_pbSSTAdd_clicked(int busIndex)
{

    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
    QTableWidget *tableWidget = ui->tblLIN1SST;//busIndex?ui->tblLIN2SST:ui->tblLIN1SST;

    if (tableWidget->rowCount() >= LIN_SST_NUM) {
		return;
	}

    addRow1(tableWidget, LIN_SST_ST::COL_COUNT);
//    QTableWidgetItem *item =
//            tableWidget->item(tableWidget->rowCount()-1, LIN_SST_ST::COL_PID);
//	item->setFlags(item->flags() ^ Qt::ItemIsEditable);
//	item->setData(Qt::BackgroundRole, QBrush(Qt::lightGray));

    resetSSTTableRow(busIndex, tableWidget->rowCount()-1);
}

void DeviceConfig::handle_pbSSTDelete_clicked(int busIndex)
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
    QString curresult;
    if (isChinese)
    {
        curresult = AppMessageBox::warning(this,"删除","消息将删除，是否继续？",{"确定","取消"});
    }
    else
    {
        curresult = AppMessageBox::warning(this,"Delete Message","Messages will be deleted.Continue?",{"Yes","Cancel"});
    }
    if (curresult == "取消" || curresult == "Cancel")
    {
        return;
    }
    else
    {
        QTableWidget *tableWidget = ui->tblLIN1SST;//busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
        ConnObject &con = AppSingleton<ConnObject>::instance();
        QString curDevName = con.getRealName(curchn);
        int rowIndex = tableWidget->currentRow();
        QString curId = tableWidget->item(rowIndex,1)->text();
        bool o = true;
        int xx = curId.toUtf8().toUInt(&o,16);

        if (rowIndex != -1) {
            int cc = wbClearLinSlaveData(curDevName.toUtf8().constData(),(unsigned char)curId.toUtf8().toUInt(&o,16),1 );
            tableWidget->removeRow(rowIndex);
            qInfo()<<"outr"<< cc;

        }
    }
}

void DeviceConfig::handle_tblLIN1SST_itemChanged(QTableWidgetItem *item)
{
	if (item == NULL)
    {
        return;
    }

    if (item->text() == "")
    {
        return;
    }

    if (item->column() == 1)
    {
        QRegExp rx_dec ("[1-3][a-fA-F0-9]{0,1}|[a-fA-F0-9]{0,1}");
        if(!rx_dec.exactMatch(item->text()))
        {
            if (isChinese)
            {
               AppMessageBox::warning(this,"输入类型错误","输入包含非法字符。",{"确定"});
            }
            else
            {
               AppMessageBox::warning(this,"Input Type Error","Input words have invalid character.");
            }
            item->setText("");
            return;
        }
        ui->tblLIN1SST->blockSignals(true);
        QString text = item->text();
        if (text.mid(0,2) == "0x" || text.mid(0,2) =="0X")
        {
            text = text.mid(2,-1);
        }
        text = text.toUpper();
        item->setText("0x"+text);
    }

    if (item->column() == 3)
    {
        ui->tblLIN1SST->blockSignals(true);
        QString str = item->text();
        bool isCkm =  getTableCheckBoxStatus(item->row(), LIN_SST_ST::COL_CKSUM, ui->tblLIN1SST)?1:0;

        if (isCkm)
        {
            if(str.size()>18)
            {
                if (isChinese)
                {
                    AppMessageBox::warning(this,"长度错误","输入数据长度超过9字节，只保留前9字节。",{"确定"});
                }
                else
                {
                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 9 bytes,the first 9 bytes will be preserved.");
                }
                str = str.mid(0,18);
            }
        }
        else
        {
            if (str.size()>16)
            {
                if (isChinese)
                {
                    AppMessageBox::warning(this,"长度错误","输入数据长度超过8字节，只保留前8字节。",{"确定"});
                }
                else
                {
                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 8 bytes,the first 8 bytes will be preserved.");
                }
                str = str.mid(0,16);
            }
        }

        int insertCount = (str.count() / 2) + ((str.count() % 2) ? 1 : 0);  // 计算需插入空格的数量
        for (int i = 1; i < insertCount; i++)
        {                             // 遍历插入空格
            str.insert(3 * i - 1, " ");
        }
        str = str.toUpper();
        item->setText(str);

    }
    ui->tblLIN1SST->blockSignals(false);

//	int row = item->row();
//	int column = item->column();

//	if (column != LIN_SST_ST::COL_ID)
//		return;

//	QString s = item->text();
//	quint8 id, pid;
//	QTableWidget *table = item->tableWidget();
//	if (!s.isEmpty()) {
//		quint64 v = Utils::Base::parseHexStringToNum(s);
//		id = v;
//		if (v < 64) {
//			pid = XBusFrame::linCalculateIdParity(id);
//			table->item(row, LIN_SST_ST::COL_PID)->setText(Utils::Base::formatHexNum(pid));
//		} else {
//			table->item(row, LIN_SST_ST::COL_PID)->setText("Invalid");
//		}
//	} else {
//		if (table->item(row, LIN_SST_ST::COL_PID))
//			table->item(row, LIN_SST_ST::COL_PID)->setText("");
//    }

}

//void DeviceConfig::on_cbLIN1Enable_toggled(bool checked)
//{
//    if (checked) {
//        ui->widgetLIN1->setEnabled(true);
//    } else {
//        ui->widgetLIN1->setEnabled(false);
//    }
//}


void DeviceConfig::on_pbLIN1SSTAdd_clicked()
{
    handle_pbSSTAdd_clicked(0);
}

void DeviceConfig::on_pbLIN1SSTDelete_clicked()
{
    handle_pbSSTDelete_clicked(0);
}

void DeviceConfig::on_tblLIN1SST_itemChanged(QTableWidgetItem *item)
{
    handle_tblLIN1SST_itemChanged(item);
}

void DeviceConfig::on_pbLIN2SSTAdd_clicked()
{
    handle_pbSSTAdd_clicked(1);
}

void DeviceConfig::on_pbLIN2SSTDelete_clicked()
{
    handle_pbSSTDelete_clicked(1);
}

void DeviceConfig::on_tblLIN2SST_itemChanged(QTableWidgetItem *item)
{
    handle_tblLIN1SST_itemChanged(item);
}

void DeviceConfig::on_cbLIN2Enable_toggled(bool checked)
{
    if (checked) {
        ui->widgetLIN2->setEnabled(true);
    } else {
        ui->widgetLIN2->setEnabled(false);
    }
}
void DeviceConfig::applayFinish()
{
	if(need_save == 1) {
		timer.stop();
		need_save = 0;
		on_btnSave_clicked();
	}
}

void DeviceConfig::on_btnSave_clicked()
{
    QString curDevName = ui->availableDevice->currentText();
    wbSaveUserConfig((char *)curDevName.toUtf8().constData());
#ifdef DISABLE_BUTTON_EXECUTING
    ui->btnSave->setEnabled(false);
#endif
    QByteArray raw = XCmdFrame::buildCfgCmdSaveConfig();
//    pro->sendMsgRaw(raw);

    TProgressDialog dialog(1000, this);
    dialog.exec();

#ifdef DISABLE_BUTTON_EXECUTING
    QTimer::singleShot(1000, this, [=](){
            ui->btnSave->setEnabled(true);
            });
#endif


}


void DeviceConfig::sendHexCmd(const QString &hexStr)
{
    QString baHexStr = hexStr.simplified().replace(" ", "");
//    if (baHexStr.isEmpty()) {
//        return;
//    }
    QByteArray raw = QByteArray::fromHex(baHexStr.toLatin1());
//#ifndef F_NO_DEBUG
//    qDebug() << tr("send raw = %1").arg(Utils::Base::formatByteArray(&raw));
//#endif
//    pro->sendMsgRaw(raw);
}

/*  use pushbutton to test message receive
void DeviceConfig::on_pushButton_2_clicked()
{

    ui->plainTextEdit_2->clear();
//    emit ui->comboBox->lineEdit()->returnPressed();
//    myarray = "";
    msgReceive();

}
void DeviceConfig::msgReceive()
{
    QString mRequest = "08cb00";
    sendHexCmd(mRequest);
//    QByteArray raw = XCmdFrame::buildCfgCmdSaveConfig();
//    XCmdFrame frame(raw);
//    mRequest = "08cb01";
//    sendHexCmd(mRequest);
//    mRequest = "08cb02";
//    sendHexCmd(mRequest);
//    m_isQueryResponseTimeout = false;
//    QTimer::singleShot(1000, this, [=](){
//        m_isQueryResponseTimeout = true;
//    });

//    pro->sendMsgRaw(mRequest1);

//    QString c = MsgSenderDialog::handleCmdResponse();

//    qDebug()<<c;
}*/

void DeviceConfig::on_btnRestore_clicked()
{

    QString curDevName = ui->availableDevice->currentText();

    wbRestoreToDefault((char*)curDevName.toUtf8().constData());
    QByteArray raw = XCmdFrame::buildCfgCmdRestoreConfig();
//    pro->sendMsgRaw(raw);

    TProgressDialog dialog(1000, this);
    dialog.exec();

    QTimer::singleShot(500, this, [=](){
            presentDataInitialize();
            });
}

void DeviceConfig::on_btnReboot_clicked()
{
    QString curDevName = ui->availableDevice->currentText();
    wbRebootDevice((char*)curDevName.toUtf8().constData());
    QByteArray raw = XCmdFrame::buildCfgCmdReset();
//    pro->sendMsgRaw(raw);

    TProgressDialog dialog(1000, this);
    dialog.exec();

    QTimer::singleShot(500, this, [=](){
            presentDataInitialize();
            });
}

//void DeviceConfig::on_cbCAN1Enable_toggled(bool checked)
//{
//#ifndef F_NO_DEBUG
//	qDebug() << tr("on_cbCAN1Enable_toggled checked = %1").arg(checked);
//#endif

//	if (checked) {
//		ui->widgetCAN1->setEnabled(true);
//	} else {
//		ui->widgetCAN1->setEnabled(false);
//	}
//}

void DeviceConfig::on_cbCAN2Enable_toggled(bool checked)
{
#ifndef F_NO_DEBUG
	qDebug() << tr("on_cbCAN2Enable_toggled checked = %1").arg(checked);
#endif

	if (checked) {
		ui->widgetCAN2->setEnabled(true);
	} else {
		ui->widgetCAN2->setEnabled(false);
	}
}


void DeviceConfig::uploadCAN(int i, QString str, QCheckBox *en, QRadioButton *ht, QRadioButton *ft, QRadioButton *st, QRadioButton *mnm, QRadioButton *msy, QRadioButton *mhs,QRadioButton *msl, QRadioButton *mhv, QComboBox *cf)
{
	QStringList list = str.split(',');

	en->setChecked((list[0] == "1")? true:false);

	if(list[1] == "0") {
		ht->setChecked(true);
//		if(i == 0)
//			on_radioTTypeHCAN1_clicked();
//		else
//			on_radioTTypeHCAN2_clicked();
	}

	if(list[1] == "1") {
		ft->setChecked(true);
//		if(i == 0)
//			on_radioTTypeFTCAN1_clicked();
//		else
//			on_radioTTypeFTCAN2_clicked();
	}
	if(list[1] == "2") {
		st->setChecked(true);
//		if(i == 0)
//			on_radioTTypeSCAN1_clicked();
//		else
//			on_radioTTypeSCAN2_clicked();
	}

	if(list[2] == "0")
		mnm->setChecked(true);
	if(list[2] == "1")
		msy->setChecked(true);
	if(list[2] == "2")
		mhs->setChecked(true);
	if(list[2] == "3")
		msl->setChecked(true);
	if(list[2] == "4")
		mhv->setChecked(true);

	qDebug()<<list[3];
	cf->setCurrentIndex(list[3].toInt());

}

int DeviceConfig::uploadLIN1(QString str)
{
	QStringList list = str.split(',');
    ui->LINsetting->setChecked(((list[0] == "1") ? true:false));
	ui->linVersion1->setCurrentIndex(list[1].toInt());
	ui->linSpeed1->setText(list[2]);
	ui->ckAutoCksum->setChecked((list[3] == "1")?true:false);

	return list[4].toInt();
}

int DeviceConfig::uploadLIN2(QString str)
{
    QStringList list = str.split(',');
    ui->cbLIN2Enable->setChecked(((list[0] == "1") ? true:false));
    ui->leLIN2Version->setCurrentIndex(list[1].toInt());
    ui->leLIN2Speed->setText(list[2]);
    ui->ckLIN2AutoCksum->setChecked((list[3] == "1")?true:false);

    return list[4].toInt();
}

void DeviceConfig::uploadLINTable(QString str, int busIndex)
{
    QTableWidget *tableWidget = busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
	QStringList list = str.split(',');

    int row = tableWidget->rowCount();
    addRow1(tableWidget, LIN_SST_ST::COL_COUNT);

    createTableCheckBox(row, LIN_SST_ST::COL_ENABLE, tableWidget, (list[0] == "1"));
//    tableWidget->item(row, LIN_SST_ST::COL_ENABLE)->setCheckState((list[0] == "1")?Qt::Checked:Qt::Unchecked);
    tableWidget->item(row, LIN_SST_ST::COL_ID)->setText(list[1]);
//    tableWidget->item(row, LIN_SST_ST::COL_PID)->setText(list[2]);
    tableWidget->item(row, LIN_SST_ST::COL_CKSUM)->setText(list[2]);
    tableWidget->item(row, LIN_SST_ST::COL_DATA)->setText(list[3]);
}

void DeviceConfig::uploadPeriMsg(QString str, int i)
{
	QStringList list = str.split(',');

    if(list.count() < 3 || ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_ENABLE) == NULL)
		return;

    createTableCheckBox(i, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, (list[0] == "1"));
//	ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_ENABLE)->setCheckState(((list[0] == "1")? Qt::Checked:Qt::Unchecked));
	ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_DELAY)->setText(list[1]);
	ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_PERIOD)->setText(list[2]);

//    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(i, PERIOD_CONF_ST::COL_BUS));
//	combox->setCurrentIndex(list[3].toInt());

	ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_ID)->setText(list[4]);
	ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_DATA)->setText(list[5]);
}




//void DeviceConfig::downloadconfig()     //ly test
//{

//    QFile file(filename1);
//    QTextStream in(&file);

//    QString temp1 = "08cc00";
//    QByteArray temp = temp1.toLatin1();

//    QString ite = in.readLine();
//    int ss = 0;

//    if  (ss<2)
//    {
//        sendHexCmd(temp);
//        for (int i=1;i<=dec4;i++)
//        {
//            if (responseResult ==1)
//            {
//                QString ite4 = in.readLine();

//                QString ite5 = ite4.simplified().replace(" ", "");

//                QString temp1 = "f8CC801008cc0";
//                temp1.append(QString::number(i, 10));
//                QString ite6 = ite5.mid(6,-1);
//                temp1.append(ite6);

//                QByteArray temp = temp1.toLatin1();
//                sendHexCmd(temp);
//                ss+=1;
//            }
//            else if (dec9 == 255)
//            {
//                ss+=1;
//                return;
//            }
//            else
//            {
//                ss+=1;
//            }
//        }
//    }
//    else
//    {
//        return;
//    }

//}


void DeviceConfig::on_btnLoadConfig_clicked()
{
//    DeviceConfig* window = this;   // Or whatever the target window object is
//    std::thread t1(&DeviceConfig::sendcm1, window);
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Config File"), QDir::currentPath(), tr("Document files (*.cfg);;All files(*.*)"));
    if (fileName.isEmpty())
        return;
    downloadThread=QThread::create(&DeviceConfig::sendcm,this,fileName);
    connect(downloadThread,&QThread::finished,downloadThread,&QThread::deleteLater);
    downloadThread->start();
//    QThread::msleep(1000);
//    t1.detach();
//    QFuture<void> f1 = QtConcurrent::run(sendcm ,QString("Qter"));
//    f1.waitForFinished();

}


void DeviceConfig::SlotQMessageBox(QString _title, QString _text)
{
    QMessageBox::information(this, _title, _text);
}

void DeviceConfig::sendcm(const QString& fileName)
{

//    QString mRequest = "08cb00";
//    sendHexCmd(mRequest);
//    QThread::msleep(500);
    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){

        QMessageBox::warning(this,"Warnning","can't open",QMessageBox::Yes);
        return;
    }

    QTextStream in(&file);

    QString ite = in.readLine();

    QString ite1 = ite.simplified().replace(" ", "");

    QString temp1 = "08cc00";

    QString ite2 = ite1.mid(6,-1);
    temp1.append(ite2);

    QString ite3 = ite1.mid(14,2);
//    QString ite8 = ite1.mid(6,2);

    QByteArray temp = temp1.toLatin1();
    bool ok;
    totalpackNumber = ite3.toInt(&ok,16);
//    downloadResponse = ite8.toInt(&ok,16);
    mRawTitle= temp1.mid(0,6);
    sendHexCmd(temp);
//  QThread::msleep(500);

//    mRawTitleEnd=;
    std::mutex mutex;
    std::unique_lock<std::mutex> lock(mutex);
    cv.wait_for(lock,std::chrono::milliseconds(500));
    if(mRawTitleEnd != "01")
    {
        //报错
        qInfo()<<"res over time!";
        emitQMessageBox("error", "download overtime");
        return;
    }

//        sendHexCmd(temp);
        for (int i=1;i<=totalpackNumber;i++)
        {


            int ss = 0;//尝试发送2次
            QString ite4 = in.readLine();
            while  (ss<2)//for 循环
            {

                QString ite5 = ite4.simplified().replace(" ", "");


                if (i<16)
                {
                    temp1 = "f8CC801008cc0";
                    temp1.append(QString::number(i, 16)).append(ite5);
                }
                else
                {
                    temp1 = "f8CC801008cc";
                    temp1.append(QString::number(i, 16)).append(ite5);
                }


//                QString temp2 = temp1.append(QString::number(i, 10));
////                QString ite6 = ite5.mid(6,-1);
//                QString temp3 = temp2.append(ite5);

                QByteArray temp = temp1.toLatin1();
//                QByteArray temp10 = mRawTitle.toHex();
                mRawTitle = temp1.mid(8,6);
                sendHexCmd(temp);
                qInfo()<<"res over time!"<<temp1;
//                mRawTitleEnd = 0x0;
                std::mutex mutex;
                std::unique_lock<std::mutex> lock(mutex);
                cv.wait_for(lock,std::chrono::milliseconds(500));
                if(mRawTitleEnd == "01" || mRawTitleEnd == "ff")
                {
                    ss +=2;
                    continue;
                }
                else
                {
                    ss+=1;
                    continue;
                }
            }
//            if(mRawTitleEnd ==0x01 || mRawTitleEnd == 0xff)
//            {
//               break;
//            }
        }

        std::mutex mutex2;
        std::unique_lock<std::mutex> lock2(mutex2);
        cv2.wait_for(lock2,std::chrono::milliseconds(500));

        if (mRawTitleEnd == "ff")
        {
            emitQMessageBox("Finished", "Upload Finished ");
        }
        else
        {
            emitQMessageBox("Error", "Upload Failed ");
        }
        //通知更新成功

//        QString temp11 = "08c1";
//        sendHexCmd(temp11);




//these follow code is the old version,temporarily blocked by ly 2023.7.5
//	uploadCAN(0, in.readLine(), ui->cbCAN1Enable,ui->radioTTypeHCAN1, ui->radioTTypeFTCAN1,ui->radioTTypeSCAN1,
//			ui->radioTModeNormal1,ui->radioTModeStandby1,ui->radioTModeHighSpeed1,ui->radioTModeSleep1,ui->radioTModeHighVol1,
//            ui->canFreq1);

//	uploadCAN(1, in.readLine(), ui->cbCAN2Enable,ui->radioTTypeHCAN2, ui->radioTTypeFTCAN2,ui->radioTTypeSCAN2,
//			ui->radioTModeNormal2,ui->radioTModeStandby2,ui->radioTModeHighSpeed2,ui->radioTModeSleep2,ui->radioTModeHighVol2,
//            ui->canFreq2);

//    int items = uploadLIN1(in.readLine());
//    for(int c = 0; c < items; c++) {
//        uploadLINTable(in.readLine(), 0);
//    }

//    items = uploadLIN2(in.readLine());
//    for(int c = 0; c < items; c++) {
//        uploadLINTable(in.readLine(), 1);
//    }

//	while(!in.atEnd()) {

//		resetPMSGTblRow(i);
//		uploadPeriMsg(in.readLine(), i);

//		i++;
//	}

    file.close();

//	on_btnApply_clicked();
//    need_save = 1;
//    mRequest = "08cb00";
//    sendHexCmd(mRequest);
}




QString DeviceConfig::downloadcan(int i, QCheckBox *en, QRadioButton*ht, QRadioButton*ft, QRadioButton*st, QRadioButton*mnm, QRadioButton*msy, QRadioButton*mhs, QRadioButton*msl, QRadioButton*mhv, QComboBox *cf)
{
	QString line = "";

	if(en->isChecked())
		line+="1,";
	else
		line+="0,";

	if(ht->isChecked())
		line+="0,";
	else if(ft->isChecked())
		line+="1,";
	else if(st->isChecked())
		line+="2,";

	if(mnm->isChecked())
		line+="0,";
	if(msy->isChecked())
		line+="1,";
	if(mhs->isChecked())
		line+="2,";
	if(msl->isChecked())
		line+="3,";
	if(mhv->isChecked())
		line+="4,";

	line+=QString::number(cf->currentIndex());

	line+="\n";
	return line;
}

QString DeviceConfig::downloadLIN1()
{
	QString line = "";

    line+=((ui->LINsetting->isChecked()) ? "1,":"0,");
	line+=QString::number(ui->linVersion1->currentIndex());
	line+=",";
	line+=ui->linSpeed1->text();
	line+=",";
	line+=((ui->ckAutoCksum->isChecked())?"1,":"0,");
    line+= QString::number(ui->tblLIN1SST->rowCount());
	line+="\n";

	return line;
}

QString DeviceConfig::downloadLIN2()
{
    QString line = "";

    line+=((ui->cbLIN2Enable->isChecked()) ? "1,":"0,");
    line+=QString::number(ui->leLIN2Version->currentIndex());
    line+=",";
    line+=ui->leLIN2Speed->text();
    line+=",";
    line+=((ui->ckLIN2AutoCksum->isChecked())?"1,":"0,");
    line+= QString::number(ui->tblLIN2SST->rowCount());
    line+="\n";

    return line;
}

QString DeviceConfig::downloadLINTable(int busIndex)
{
    QTableWidget *tableWidget = busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
    QString line ="";

    for(int row = 0; row < tableWidget->rowCount();row++) {

        line+=getTableCheckBoxStatus(row, LIN_SST_ST::COL_ENABLE, tableWidget) ? "1," : "0,";
//        line+=((tableWidget->item(row, LIN_SST_ST::COL_ENABLE)->isSelected()) ? "1," : "0,");
        line+=tableWidget->item(row, LIN_SST_ST::COL_ID)->text();
        line+=",";

//        line+=tableWidget->item(row, LIN_SST_ST::COL_PID)->text();
        line+=tableWidget->item(row, LIN_SST_ST::COL_CKSUM)->text();
        line+=",";
        line+=tableWidget->item(row, LIN_SST_ST::COL_DATA)->text();
        line+="\n";
    }
    return line;
}


void DeviceConfig::on_btnSaveConfig_clicked()
{
    mRawresult = "";
    QString mRequest = "08cb00";
    sendHexCmd(mRequest);
    QString fileName = QFileDialog::getSaveFileName(NULL, tr("Save File"), "", tr("icits (*.cfg)"));
    QString line = "";

    if (fileName.isEmpty())
        return;

    uploadThread=QThread::create(&DeviceConfig::receivecmd,this,fileName);       //new thread for upload
    connect(uploadThread,&QThread::finished,uploadThread,&QThread::deleteLater);
    uploadThread->start();


}

void DeviceConfig::receivecmd(const QString& fileName)
{

    QThread::msleep(200);
    QString arrs3 = QString::fromLatin1(mRawresult.toHex(' '));
    QString arrs4 = arrs3.replace(' ',"");
    mRawTitle1 = arrs4.mid(2,4);
    std::mutex mutex1;
    std::unique_lock<std::mutex> lock(mutex1);              // wait for info checked
    cv1.wait_for(lock,std::chrono::milliseconds(500));
    singlePackNumber1 = singlePackNumber;


    QString mrawresult1;
    mrawresult1.append(QString::fromLatin1(mRawresult.toHex(' ')));
    mrawresult1.append('\n');

        for (int i = 1; i <= singlePackNumber1; i++)
        {
            if (i<16)
            {
                QString mRequest = "08cb";
                mRequest.append("0");
                mRequest.append(QString::number(i, 16));
                sendHexCmd(mRequest);
                QThread::msleep(200);
                mRawTitle1 = mRequest.mid(2,4);
                std::mutex mutex1;
                std::unique_lock<std::mutex> lock(mutex1);
                cv1.wait_for(lock,std::chrono::milliseconds(500));
                QByteArray mrawresult2 = mRawresult.mid(3,-1);
                mrawresult1.append(QString::fromLatin1(mrawresult2.toHex(' ')));
                mrawresult1.append('\n');

                QString temp12 = mRawTitle1;
                int cresult = temp12.compare(mRequest);
                if (cresult ==0)
                {
                    break;
                }

            }
            else
            {
                QString mRequest = "08cb";
                mRequest.append(QString::number(i, 16));
                qInfo()<<QString::number(i, 16);
                sendHexCmd(mRequest);
                QThread::msleep(200);
                mRawTitle1 = mRequest.mid(2,4);
                std::mutex mutex1;
                std::unique_lock<std::mutex> lock(mutex1);
                cv1.wait_for(lock,std::chrono::milliseconds(500));
                QByteArray mrawresult2 = mRawresult.mid(3,-1);
                qInfo()<<QString::fromLatin1(mrawresult2.toHex(' '));
                mrawresult1.append(QString::fromLatin1(mrawresult2.toHex(' ')));
                mrawresult1.append('\n');
//                QDebug()<<QString::fromLatin1(mRawresult.toHex(' ')));
                QString temp15 = mRawTitle1;
                int cresult = temp15.compare(mRequest);
                if (cresult ==0)
                {
                    break;
                }

            }
        }




//    qInfo()<<"res:"<<mrawresult1;
    QFile file(fileName);
    file.open(QIODevice::Truncate | QIODevice::WriteOnly);
    QTextStream in(&file);
    in<<mrawresult1;

//	if (!fileName.isEmpty()) {

//		line = downloadcan(0,ui->cbCAN1Enable,ui->radioTTypeHCAN1, ui->radioTTypeFTCAN1,ui->radioTTypeSCAN1,
//				ui->radioTModeNormal1,ui->radioTModeStandby1,ui->radioTModeHighSpeed1,ui->radioTModeSleep1,ui->radioTModeHighVol1,
//                ui->canFreq1);
//		in<<line;

//		line = downloadcan(1,ui->cbCAN2Enable,ui->radioTTypeHCAN2, ui->radioTTypeFTCAN2,ui->radioTTypeSCAN2,
//				ui->radioTModeNormal2,ui->radioTModeStandby2,ui->radioTModeHighSpeed2,ui->radioTModeSleep2,ui->radioTModeHighVol2,
//                ui->canFreq2);
//		in<<line;

//        line = downloadLIN1();
//		in<<line;

//        line =downloadLINTable(0);
//		in<<line;

//        line = downloadLIN2();
//        in<<line;

//        line =downloadLINTable(1);
//        in<<line;

//		line = downloadperimsg();
//		in<<line;
//	}


	file.close();
    emitQMessageBox("finished", "download finished ");
}

QString DeviceConfig::downloadperimsg()
{
	QString line ="", l="";

	for (int i = 0; i < PERIOD_MSG_NUM; i++) {

		QString id = ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_ID)->text();		
//        QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(i, PERIOD_CONF_ST::COL_BUS));

		if((id == "0") || (id == "") || id.isEmpty() || id.isNull())
			continue;

		l="";
        l += getTableCheckBoxStatus(i, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg) ? "1," : "0,";
//		l +=((ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_ENABLE)->checkState() == Qt::Checked) ?  "1," :  "0,");
		l += ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_DELAY)->text();
		l += ",";
		l += ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_PERIOD)->text();
		l += ",";
//		l += QString::number(combox->currentIndex());
		l += ",";
		l += ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_ID)->text();
		l += ",";
		l += ui->tblPeriodicMsg->item(i, PERIOD_CONF_ST::COL_DATA)->text();

		if(l != "0,0,1,,") {
			line+=l;
			line+="\n";
		}
	}
	return line;
}

#if 0
void DeviceConfig::on_cbLIN1Enable_clicked()
{
	if(ui->cbLIN1Enable->checkState() == Qt::Checked) {
		if(ui->linVersion1->currentIndex() == -1)
			ui->linVersion1->setCurrentIndex(1);
	}
}
#endif

void DeviceConfig::fillEthernetSettings()
{

//    if (!AppGlobals::instance().isEthernetCmdSupport()) {
//        return;
//    }

    //1. get conf data
    //2. set to the interface
    ETH_CONF_ST eth_conf = m_sysConfRead.ethConf;
//    if (eth_conf.dhcp == DHCP_STATE::CLOSE) {
        ui->gpEthIPSettings->setEnabled(true);
        ui->lb_dhcp->setText(QString("Disabled"));
//    } else {
//        ui->gpEthIPSettings->setEnabled(false);
//        ui->lb_dhcp->setText(QString("Enabled"));
//    }
    qDebug() << "setting ip interface";
    quint8 ipseg0 = eth_conf.ip & 0xff;
    quint8 ipseg1 = (eth_conf.ip >> 8) & 0xff;
    quint8 ipseg2 = (eth_conf.ip >> 16) & 0xff;
    quint8 ipseg3 = (eth_conf.ip >> 24) & 0xff;

    quint8 muskseg0 = eth_conf.subMask & 0xff;
    quint8 muskseg1 = (eth_conf.subMask >> 8) & 0xff;
    quint8 muskseg2 = (eth_conf.subMask >> 16) & 0xff;
    quint8 muskseg3 = (eth_conf.subMask >> 24) & 0xff;

    quint8 gateWayseg0 = eth_conf.gateWay & 0xff;
    quint8 gateWayseg1 = (eth_conf.gateWay >> 8) & 0xff;
    quint8 gateWayseg2 = (eth_conf.gateWay >> 16) & 0xff;
    quint8 gateWayseg3 = (eth_conf.gateWay >> 24) & 0xff;

    quint16 port = eth_conf.port;

    ui->le_ipSeg0->setText(QString::number(ipseg0));
    ui->le_ipSeg1->setText(QString::number(ipseg1));
    ui->le_ipSeg2->setText(QString::number(ipseg2));
    ui->le_ipSeg3->setText(QString::number(ipseg3));

    ui->le_subMaskSeg0->setText(QString::number(muskseg0));
    ui->le_subMaskSeg1->setText(QString::number(muskseg1));
    ui->le_subMaskSeg2->setText(QString::number(muskseg2));
    ui->le_subMaskSeg3->setText(QString::number(muskseg3));

    ui->le_defGateSeg0->setText(QString::number(gateWayseg0));
    ui->le_defGateSeg1->setText(QString::number(gateWayseg1));
    ui->le_defGateSeg2->setText(QString::number(gateWayseg2));
    ui->le_defGateSeg3->setText(QString::number(gateWayseg3));


    ui->le_port->setText(QString::number(port));
}

void DeviceConfig::onManual_canBitTimingSelected(int param)
{
    bool isFDData = (param >> 8)&0xFF ? true : false;
    int subBusId = param & 0xFF;

    qDebug() << "action_canBitTimingSelected" << isFDData << subBusId;

    if (isFDData) { // FD data phase
        QComboBox *wgFDBtRate   = ((subBusId == 0) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
        QComboBox *wgFDBtSpt    = ui->leCan1FDBtSpt;//((subBusId == 0) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
        QLineEdit *wgFDBtPrs    = ((subBusId == 0) ? ui->leCan1FDBtPrs : ui->leCan2FDBtPrs);
        QLineEdit *wgFDBtPs1    = ((subBusId == 0) ? ui->leCan1FDBtPs1 : ui->leCan2FDBtPs1);
        QLineEdit *wgFDBtPs2    = ((subBusId == 0) ? ui->leCan1FDBtPs2 : ui->leCan2FDBtPs2);
        QLineEdit *wgFDBtSjw    = ((subBusId == 0) ? ui->leCan1FDBtSjw : ui->leCan2FDBtSjw);
        QLineEdit *wgFDBtBrp    = ((subBusId == 0) ? ui->leCan1FDBtBrp : ui->leCan2FDBtBrp);

        /*
        quint32 baudrate = 0, sptInt = 0;
        bool ret = CANBitTimingCal::calBitTimingBaseParameters(
                    m_cbt.m_propSeg, m_cbt.m_phaseSeg1, m_cbt.m_phaseSeg2, m_cbt.m_brp,
                    &sptInt, &baudrate);
        */
        bool ret = true;
        if (ret) {
            wgFDBtRate->setCurrentText(QString::number(m_cbt.m_bitrate));
            wgFDBtSpt->setCurrentText(QString::number(static_cast<double>(m_cbt.m_samplePoint)/10, 'f', 1));
            wgFDBtPrs->setText(QString::number(m_cbt.m_propSeg));
            wgFDBtPs1->setText(QString::number(m_cbt.m_phaseSeg1));
            wgFDBtPs2->setText(QString::number(m_cbt.m_phaseSeg2));
            wgFDBtSjw->setText(QString::number(m_cbt.m_sjw));
            wgFDBtBrp->setText(QString::number(m_cbt.m_brp));

            // record btp for later calculating
            m_fdBtpTmp[subBusId].propseg = m_cbt.m_propSeg;
            m_fdBtpTmp[subBusId].pseg1 = m_cbt.m_phaseSeg1;
        }

    } else {
        QComboBox *wgBtRate     = ((subBusId == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
        QComboBox *wgBtSpt      = ui->leCan1BtSpt;//((subBusId == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
        QLineEdit *wgBtPrs      = ((subBusId == 0) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
        QLineEdit *wgBtPs1      = ((subBusId == 0) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
        QLineEdit *wgBtPs2      = ((subBusId == 0) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
        QLineEdit *wgBtSjw      = ((subBusId == 0) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
        QLineEdit *wgBtBrp      = ((subBusId == 0) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
        QLineEdit *wgBtDiv8     = ((subBusId == 0) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);

        wgBtRate->setCurrentText(QString::number(m_cbt.m_outputBitrate));
        wgBtSpt->setCurrentText(QString::number(static_cast<double>(m_cbt.m_outputSpt)/10, 'f', 1));
        wgBtPrs->setText(QString::number(m_cbt.m_propSeg));
        wgBtPs1->setText(QString::number(m_cbt.m_phaseSeg1));
        wgBtPs2->setText(QString::number(m_cbt.m_phaseSeg2));
        wgBtSjw->setText(QString::number(m_cbt.m_sjw));
        wgBtBrp->setText(QString::number(m_cbt.m_brp));
        wgBtDiv8->setText(QString::number(0));

        // record btp for later calculating
        m_stdBtpTmp[subBusId].propseg = m_cbt.m_propSeg;
        m_stdBtpTmp[subBusId].pseg1 = m_cbt.m_phaseSeg1;
    }
}

void DeviceConfig::action_btnCanBtList_clicked(bool isFDData, int subBusId)
{
    QButtonGroup *wgRateMode;
    QComboBox *wgBtRate;
    QComboBox *wgBtSpt;

    if (isFDData) {
        wgRateMode = ((subBusId == 0) ? m_gpCan1FDRateMode : m_gpCan2FDRateMode);
        wgBtRate = ((subBusId == 0) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
        wgBtSpt = ui->leCan1BtSpt;//((subBusId == 0) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);
    } else {
        wgRateMode = ((subBusId == 0) ? m_gpCan1StdRateMode : m_gpCan2StdRateMode);
        wgBtRate = ((subBusId == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
        wgBtSpt = ui->leCan1BtSpt;//((subBusId == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    }
    if (wgRateMode->checkedId() == RATE_BY_PREDEFINED) {
        return;
    }

    m_cbt.m_samplePoint = wgBtSpt->currentText().toDouble() * 10;
    m_cbt.m_bitrate = wgBtRate->currentText().toUInt();

    QString devName;
    if (isFDData) {
        devName = "flexcan_fdd";
    } else {
        QGroupBox *wgFdEnable = ((subBusId == 0) ? ui->gpFdEnable1 : ui->gpFdEnable2);
        bool isFDEnable = wgFdEnable->isChecked();
        devName = isFDEnable ? "flexcan_fda" : "flexcan_std";
    }

//    BitTimingDialog dialog(devName, &m_cbt, this);

    QSignalMapper signalMapperObject;
    QSignalMapper *signalMapper = &signalMapperObject;
    connect(signalMapper, static_cast<void (QSignalMapper::*)(int) >(&QSignalMapper::mapped),
            this, &DeviceConfig::onManual_canBitTimingSelected);
    int param = (isFDData << 8)|subBusId;
//    signalMapper->setMapping(&dialog, param);
//    connect(&dialog, &BitTimingDialog::cbtSelected, signalMapper, static_cast<void (QSignalMapper::*)() >(&QSignalMapper::map));

//    dialog.exec();
}

void DeviceConfig::action_btnCanConfirm_clicked(bool isFDData1, int subBusId1)
{
    QButtonGroup *wgRateMode1;
    QComboBox *wgBtRate1;
    QComboBox *wgBtSpt1;
    bitTimingParameter_t btp;

    if (isFDData1) {
        wgRateMode1 = ((subBusId1 == 0) ? m_gpCan1FDRateMode : m_gpCan2FDRateMode);
        wgBtRate1 = ((subBusId1 == 0) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
        wgBtSpt1 = ui->leCan1FDBtSpt;//;((subBusId1 == 0) ? ui->leCan1FDBtSpt : ui->leCan2FDBtSpt);

        btp.propseg =  ((subBusId1 == 0) ? ui->leCan1FDBtPrs->text().toInt() : ui->leCan2FDBtPrs->text().toInt());
        btp.pseg1 = ((subBusId1 == 0) ? ui->leCan1FDBtPs1->text().toInt() : ui->leCan2FDBtPs1->text().toInt());
        btp.pseg2 = ((subBusId1 == 0) ? ui->leCan1FDBtPs2->text().toInt() : ui->leCan2FDBtPs2->text().toInt());
        btp.brp = ((subBusId1 == 0) ? ui->leCan1FDBtBrp->text().toInt() : ui->leCan2FDBtBrp->text().toInt());

    } else {
        wgRateMode1 = ((subBusId1 == 0) ? m_gpCan1StdRateMode : m_gpCan2StdRateMode);
        wgBtRate1 = ((subBusId1 == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
        wgBtSpt1 = ui->leCan1BtSpt;//((subBusId1 == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);

        btp.propseg = ((subBusId1 == 0) ? ui->leCan1BtPrs->text().toInt() : ui->leCan2BtPrs->text().toInt());
        btp.pseg1 = ((subBusId1 == 0) ? ui->leCan1BtPs1->text().toInt() : ui->leCan2BtPs1->text().toInt());
        btp.pseg2 = ((subBusId1 == 0) ? ui->leCan1BtPs2->text().toInt() : ui->leCan2BtPs2->text().toInt());
        btp.brp = ((subBusId1 == 0) ? ui->leCan1BtBrp->text().toInt() : ui->leCan2BtBrp->text().toInt());
    }
    if (wgRateMode1->checkedId() == RATE_BY_PREDEFINED) {
        return;
    }

//    btp.propseg = ui->leCan1BtPrs->text().toInt();
//    btp.pseg1 = ui->leCan1BtPs1->text().toInt();
//    btp.pseg2 = ui->leCan1BtPs2->text().toInt();
//    btp.brp = ui->leCan1BtBrp->text().toInt();
//    quint32 baudrate = ui->cbCan1BtRate->currentText().toInt();
    quint32 baudrate = 0;
    quint32 sptInt = 0;
//    if (ret) {
//        quint32 baudrate = 0, sptInt = 0;
    bool ret = CANBitTimingCal::calBitTimingBaseParameters(
                btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
                &sptInt, &baudrate);
    if (ret) {
        wgBtRate1->setEditable(true);

        wgBtRate1->setCurrentText(QString::number(baudrate));
        wgBtSpt1->setCurrentText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
//            wgFDBtPrs->setText(QString::number(btp.propseg));
//            wgFDBtPs1->setText(QString::number(btp.pseg1));
//            wgFDBtPs2->setText(QString::number(btp.pseg2));
//            wgFDBtSjw->setText(QString::number(btp.sjw));
//            wgFDBtBrp->setText(QString::number(btp.brp));
    }

    m_cbt.m_samplePoint = wgBtSpt1->currentText().toDouble() * 10;
    m_cbt.m_bitrate = wgBtRate1->currentText().toUInt();

}


void DeviceConfig::feedBackISOTP(int chn)
{    
    if (ScanISOTPPage(chn)) {
        SendISOTPCmdsToDevice(chn);
//        emit pro->devConfigIsotpUpdated();
    } else {
        qDebug() << "Scan ISOTP PAGE failed";
    }
}

bool DeviceConfig::ScanISOTPPage(int chn)
{
    if (chn > 1 || chn < 0) {
        return false;
    }

    QCheckBox *cb_isotp = (chn == 0) ? ui->cb_Isotp1 : ui->cb_Isotp2;

    quint8 protocolIdx = ((chn == 0) ? BUS_ISOTP1 : BUS_ISOTP2);
    if (cb_isotp->isChecked()) {
        addBusProtocol(m_sysConfWrite.protocols, XBusFrame::getBusTypeValue(protocolIdx));
    } else {
        removeBusProtocol(m_sysConfWrite.protocols,  XBusFrame::getBusTypeValue(protocolIdx));
        fillBlankPosWithNoneZeroValue(m_sysConfWrite.protocols, CONF_PROTO_NUM);
    }

//TX
    //#1
    QCheckBox *cb_PadWith0x00_Tx = (chn == 0) ? ui->cb_PadWith0x00_Tx1 : ui->cb_PadWith0x00_Tx2;
    //#2
    QCheckBox *cb_IncludeExtendedId_Tx = (chn == 0) ? ui->cb_IncludeExtendedId_Tx1 :  ui->cb_IncludeExtendedId_Tx2;
    //#3
    QCheckBox *cb_OverideSTmin_Tx = (chn == 0) ? ui->cb_OverideSTmin_Tx1 : ui->cb_OverideSTmin_Tx2;
    //#4
    QLineEdit *le_STmin_Tx = (chn == 0) ? ui->le_STmin_Tx1 : ui->le_STmin_Tx2;
    //#5
    QLineEdit *le_ReceiverFlwCtrID_Tx = (chn == 0) ? ui->le_ReceiverFlwCtrID_Tx1 : ui->le_ReceiverFlwCtrID_Tx2;

    //#6
    QLineEdit *le_RevFlwCtrlExtendedId_Tx = (chn == 0) ? ui->le_RevFlwCtrlExtendedId_Tx1 : ui->le_RevFlwCtrlExtendedId_Tx2;
    //#7
    QRadioButton *rb_OnlyISOTPMsgDisplay_Tx = (chn == 0) ? ui->rb_OnlyISOTPMsgDisplay_Tx1 : ui->rb_OnlyISOTPMsgDisplay_Tx2;

//RX
    //#1
    QLineEdit *le_ReceiveID_Rx = (chn == 0) ? ui->le_ReceiveID_Rx1 : ui->le_ReceiveID_Rx2;

    //#2
    QCheckBox *cb_ReceiveExtendID_Rx = (chn == 0) ? ui->cb_ReceiveExtendID_Rx1 : ui->cb_ReceiveExtendID_Rx2;
    QLineEdit *le_ReceiveExtendID_Rx = (chn == 0) ? ui->le_ReceiveExtendID_Rx1 : ui->le_ReceiveExtendID_Rx2;
    //#3
    QLineEdit *le_ReceiveIDMask_Rx = (chn == 0) ? ui->le_ReceiveIDMask_Rx1 : ui->le_ReceiveIDMask_Rx2;

    //#4
    QLineEdit *le_ReceiveExtendedIDMask_Rx = (chn == 0) ? ui->le_ReceiveExtendedIDMask_Rx1 : ui->le_ReceiveExtendedIDMask_Rx2;
    //#5
    m_sysConfWrite.isotpConf[chn].RxRevSendFlwCtrlFrmFF = true;
    //#6
    QRadioButton *rb_OnlyISOTPMsgDisplay_Rx = (chn == 0) ? ui->rb_OnlyISOTPMsgDisplay_Rx1 : ui->rb_OnlyISOTPMsgDisplay_Rx2;
    //#7
    QLineEdit *le_FlowControlID_Rx = (chn == 0) ? ui->le_FlowControlID_Rx1 : ui->le_FlowControlID_Rx2;
    //#8
    QCheckBox *cb_FlwCtrlExtendedId_Rx = (chn == 0) ? ui->cb_FlwCtrlExtendedId_Rx1 : ui->cb_FlwCtrlExtendedId_Rx2;
    QLineEdit *le_FlowCtrlExtendedId_Rx = (chn == 0) ? ui->le_FlowCtrlExtendedId_Rx1 : ui->le_FlowCtrlExtendedId_Rx2;
    //#9
    QCheckBox *cb_FlowControlPadWith0x00_Rx = (chn == 0) ? ui->cb_FlowControlPadWith0x00_Rx1 : ui->cb_FlowControlPadWith0x00_Rx2;

    //#10
    QRadioButton *rb_WaitToSendCF_Rx = (chn == 0) ? ui->rb_WaitToSendCF_Rx1 : ui->rb_WaitToSendCF_Rx2;

    //#11
    QLineEdit *le_BlockSize_Rx = (chn == 0) ? ui->le_BlockSize_Rx1 : ui->le_BlockSize_Rx2;

    //#12
    QLineEdit *le_STmin_Rx = (chn == 0) ? ui->le_STmin_Rx1 : ui->le_STmin_Rx2;

    bool ok = false;
    //#1
    m_sysConfWrite.isotpConf[chn].TxPadWith00 = cb_PadWith0x00_Tx->isChecked();
    //#2
    m_sysConfWrite.isotpConf[chn].TxIncludeExtendedID = cb_IncludeExtendedId_Tx->isChecked();
    //#3
    m_sysConfWrite.isotpConf[chn].TxOverridSTmin = cb_OverideSTmin_Tx->isChecked();
    //#4
    if (m_sysConfWrite.isotpConf[chn].TxOverridSTmin) {
        quint32 stmin = getLineEditValue(ok, le_STmin_Tx, 0, 0xFF);
        if (!ok) {
            isotp_warning(tr("STmin_Tx"));
            return false;
        }
        m_sysConfWrite.isotpConf[chn].TxStminValue = stmin;
    } else {
        m_sysConfWrite.isotpConf[chn].TxStminValue = 0;
    }

    //#5
    ok = false;
    quint32 revId = getLineEditValue(ok, le_ReceiverFlwCtrID_Tx, 0, 0xFFFFFFFF);
    if (!ok) {
        //isotp_warning(tr("flow control id Tx"));
        return false;
    }
    m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId = revId;

    //#6
    if (cb_IncludeExtendedId_Tx->isChecked()) {
        ok = false;
        quint32 extendid = getLineEditValue(ok, le_RevFlwCtrlExtendedId_Tx, 0, 0xFF);
        if (!ok) {
            //isotp_warning(tr("flow control extended id"));
            return false;
        }
        m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlExtendedID = extendid;
    }

    //#7
    m_sysConfWrite.isotpConf[chn].TxDisISOTPFrameOnly = rb_OnlyISOTPMsgDisplay_Tx->isChecked();

    //receive configure
    //#1
    ok = false;
    quint32 rxId = getLineEditValue(ok, le_ReceiveID_Rx, 0, 0x1FFFFFF);
    if (!ok) {
        //isotp_warning(tr("Receive ID Rx"));
        return false;
    }
    m_sysConfWrite.isotpConf[chn].RxRevID = rxId;
    //#1.1
    m_sysConfWrite.isotpConf[chn].RxRevExtendedIDIncluded = cb_ReceiveExtendID_Rx->isChecked();
    //#2
    ok = false;
    if (cb_ReceiveExtendID_Rx->isChecked()) {
        //get xd for receive id
        quint32 rxExtendId = getLineEditValue(ok, le_ReceiveExtendID_Rx, 0, 0xFF);
        if (!ok) {
            //message please input correct receive extended id
            //isotp_warning(tr("Receive Extended ID Rx"));
            return false;
        }
        m_sysConfWrite.isotpConf[chn].RxRevExtendedID = rxExtendId;
    }
    //#3
    ok = false;
    quint32 rxIdMask = getLineEditValue(ok, le_ReceiveIDMask_Rx, 0, 0x1FFFFFF);
    if (!ok) {
        //message please input correct receive id
        //isotp_warning(tr("Receive ID Mask Rx"));
        return false;
    }
    m_sysConfWrite.isotpConf[chn].RxRevIDMask = rxIdMask;
    //#4
    ok = false;
    if (cb_ReceiveExtendID_Rx->isChecked()) {
        quint32 rxExtendIdMask = getLineEditValue(ok, le_ReceiveExtendedIDMask_Rx, 0, 0xFF);
        if (!ok) {
            //isotp_warning(tr("Receive Extended ID Mask Rx"));
            return false;
        }
        m_sysConfWrite.isotpConf[chn].RxRevExtendedIDMask = rxExtendIdMask;
    }
    //#4.1
    m_sysConfWrite.isotpConf[chn].RxRevExtendedIDMaskIncluded = cb_ReceiveExtendID_Rx->isChecked();

    //#5
    m_sysConfWrite.isotpConf[chn].RxRevSendFlwCtrlFrmFF = true;

    //#6
    m_sysConfWrite.isotpConf[chn].RxRevDisOnlyISOTPFrame = rb_OnlyISOTPMsgDisplay_Rx->isChecked();

    //#7
    ok = false;
    quint32 flwCtrlId = getLineEditValue(ok, le_FlowControlID_Rx, 0, 0x1FFFFFF);
    if (!ok) {
        //isotp_warning(tr("Flow Control ID Rx"));
        return false;
    }
    m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId = flwCtrlId;

    //#8
    if (cb_FlwCtrlExtendedId_Rx->isChecked()) {
        ok = false;
        quint32 flwCtrlExtendedId = getLineEditValue(ok, le_FlowCtrlExtendedId_Rx, 0, 0xFF);
        if (!ok) {
            //isotp_warning(tr("Flow Control Extended ID Rx"));
            return false;
        }
        m_sysConfWrite.isotpConf[chn].RxFlwCtrlExtendedId = flwCtrlExtendedId;
    }
    //#8.1
    m_sysConfWrite.isotpConf[chn].RxFlwCtrlExtendedIdIncluded = cb_FlwCtrlExtendedId_Rx->isChecked();

    //#9
    m_sysConfWrite.isotpConf[chn].RxFlwCtrlPadWith00 = cb_FlowControlPadWith0x00_Rx->isChecked();

    //#10
    m_sysConfWrite.isotpConf[chn].RxFlwCtrlFlowStatus = rb_WaitToSendCF_Rx->isChecked();

    //#11
    ok = false;
    quint32 blockSize = getLineEditValue(ok, le_BlockSize_Rx, 0, 0xFF);
    if (!ok) {
        //isotp_warning(tr("BlockSize Rx"));
        return false;
    }
    m_sysConfWrite.isotpConf[chn].RxFlwCtrlBlockSize = blockSize;

    //#12
    ok = false;
    quint32  STminValue = getLineEditValue(ok, le_STmin_Rx, 0, 0xFF);
    if (!ok) {
        //isotp_warning(tr("STmin Rx"));
        return false;
    }

    m_sysConfWrite.isotpConf[chn].RxFlwCtrlSTmin = STminValue;

#ifndef F_NO_DEBUG
    qDebug() << "TxIsPadWith00: " << m_sysConfWrite.isotpConf[chn].TxPadWith00 << "\n"
             << "TxIncludeExtendedID: " << m_sysConfWrite.isotpConf[chn].TxIncludeExtendedID << "\n"
            << "TxOverridSTmin: " << m_sysConfWrite.isotpConf[chn].TxOverridSTmin << "\n"
            << "TxStminValue: " << m_sysConfWrite.isotpConf[chn].TxStminValue << "\n"
            << "TxRevFlowCtrlCanId: " << m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId << "\n"
            << "TxRevFlowCtrlExtendedID: " << m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlExtendedID << "\n"
            << "TxDisOnlyISOTPFrame: " << m_sysConfWrite.isotpConf[chn].TxDisISOTPFrameOnly << "\n"
            << "RxRevID: " << m_sysConfWrite.isotpConf[chn].RxRevID << "\n"
            << "RxRevExtendedID: " << m_sysConfWrite.isotpConf[chn].RxRevExtendedID << "\n"
            << "RxRevIDMask: " << m_sysConfWrite.isotpConf[chn].RxRevIDMask << "\n"
            << "RxRevExtendedIDMask: " << m_sysConfWrite.isotpConf[chn].RxRevExtendedIDMask << "\n"
            << "RxRevSendFlwCtrlFrmFF: " << m_sysConfWrite.isotpConf[chn].RxRevSendFlwCtrlFrmFF << "\n"
            << "RxFlwCtrlCanId: " << m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId << "\n"
            << "RxFlwCtrlExtendedId: " << m_sysConfWrite.isotpConf[chn].RxFlwCtrlExtendedId << "\n"
            << "RxFlwCtrlPadWith00: " << m_sysConfWrite.isotpConf[chn].RxFlwCtrlPadWith00 << "\n"
            << "RxFlwCtrlFlowStatus: " << m_sysConfWrite.isotpConf[chn].RxFlwCtrlFlowStatus << "\n"
            << "RxFlwCtrlBlockSize: " << m_sysConfWrite.isotpConf[chn].RxFlwCtrlBlockSize << "\n"
            << "RxFlwCtrlSTmin: " << m_sysConfWrite.isotpConf[chn].RxFlwCtrlSTmin << "\n"
            << "RxRevDisOnlyISOTPFrame: " << m_sysConfWrite.isotpConf[chn].RxRevDisOnlyISOTPFrame;
#endif
    return true;
}

quint32 DeviceConfig::getLineEditValue(bool &ok, QLineEdit *le, quint32 min, quint32 max)
{
    QPalette palette;
    quint32 ret = 0;
    if (!le) {
        ok = false;
        return 0;
    }

    QString str = le->text();

#ifndef F_NO_DEBUG
    qDebug() << "str:" << str << str.isEmpty() << str.isNull() << "le->text().isEmpty()" << le->text().isEmpty();
#endif

    if (str.contains(QString("0x"), Qt::CaseInsensitive)) {
        str = str.right(str.size() - 2);
    }

    ret = str.toUInt(&ok, 16);

    if (!ok || str.isEmpty() || ret < min || ret > max) {
        palette.setColor(QPalette::Base, Qt::red);        
    } else {
        palette.setColor(QPalette::Base, Qt::white);
    }
    le->setPalette(palette);
    return ret;
}
void DeviceConfig::configureTransmitData(int chn)
{
    if (chn > 1 || chn < 0) {
        return;
    }
    //CAN 1: C4 06 XX YY ID1 ID2 [ID3 ID4]opt [XD]opt
    //CAN 2: CC 06 XX YY ID1 ID2 [ID3 ID4]opt [XD]opt
    QByteArray raw;
    quint8 header = (chn == 0) ? 0xC4 : 0xCC;
    quint8 id = 0x06;
    quint8 XX = 0;
    quint8 YY = 0;
    raw.append(header);
    raw.append(id);
    if (m_sysConfWrite.isotpConf[chn].TxPadWith00) {
        XX |= 0x01;
    } else {
        XX &= ~0x01;
    }
    if (m_sysConfWrite.isotpConf[chn].TxOverridSTmin) {
        XX |= (0x01 << 1);
        YY = m_sysConfWrite.isotpConf[chn].TxStminValue;
    } else {
        XX &= ~(0x01 << 1);
        YY = 0;
    }
    if (m_sysConfWrite.isotpConf[chn].TxIncludeExtendedID) {
        XX |= 0x01 << 2;
    } else {
        XX &= ~(0x01 << 2);
    }
    if (m_sysConfWrite.isotpConf[chn].TxDisISOTPFrameOnly) {
        XX |= (0x01 << 3);
    } else {
        XX &= ~(0x01 << 3);
    }
    raw.append(XX);
    raw.append(YY);

    //ID1 ID2 [ID3 ID4]opt [XD]opt
    quint8 ID1 = 0;
    quint8 ID2 = 0;
    if (!(bool)IS_EXTENDED(m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId)){
        //11bits id
        ID2 = m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId & 0xFF;
        ID1 = (m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId >> 8) & 0xFF;
        raw.append(ID1);
        raw.append(ID2);
    } else {
        //29bits id
        char ID3 = 0;
        char ID4 = 0;
        ID4 = m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId & 0xFF;
        ID3 = (m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId >> 8) & 0xFF;
        ID2 = (m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId >> 16) & 0xFF;
        ID1 = (m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlCanId >> 24) & 0xFF;
        SET_BIT(ID1, 7);
        raw.append(ID1);
        raw.append(ID2);
        raw.append(ID3);
        raw.append(ID4);
    }

    if (m_sysConfWrite.isotpConf[chn].TxIncludeExtendedID) {
        //include extend id
        quint8 XD = m_sysConfWrite.isotpConf[chn].TxRevFlowCtrlExtendedID;
        raw.append(XD);
    }

#ifndef F_NO_DEBUG
    qDebug() << "isotp transmit data: " << raw.toHex(' ').constData();
#endif

//    pro->sendMsgRaw(raw);
}

void DeviceConfig::receiveMessageConfiguration(int chn)
{
    if (chn > 1 || chn < 0) {
        return;
    }

    //CAN 1: C4 07 XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    //CAN 2: CC 07 XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    QByteArray raw;
    char header = (chn == 0) ? 0xC4 : 0xCC;
    char id = 0x07;
    raw.append(header);
    raw.append(id);
    char XX = 0;
    char XD = 0;
    if (m_sysConfWrite.isotpConf[chn].RxRevDisOnlyISOTPFrame) {
        XX |= 0x01;
    } else {
        XX &= ~0x01;
    }
    if (m_sysConfWrite.isotpConf[chn].RxRevExtendedIDIncluded) {
        XX |= (0x01 << 2);
        XD = m_sysConfWrite.isotpConf[chn].RxRevExtendedID;
    } else {
        XX &= ~(0x01 << 2);
    }
    raw.append(XX);

    char ID1 = 0;
    char ID2 = 0;
    if (!(bool)IS_EXTENDED(m_sysConfWrite.isotpConf[chn].RxRevID)) {
        //11bits
        ID2 = m_sysConfWrite.isotpConf[chn].RxRevID & 0xff;
        ID1 = (m_sysConfWrite.isotpConf[chn].RxRevID >> 8) & 0xff;
        raw.append(ID1);
        raw.append(ID2);

    } else {
        //29bits
        char ID3 = 0;
        char ID4 = 0;
        ID4 = m_sysConfWrite.isotpConf[chn].RxRevID & 0xff;
        ID3 = (m_sysConfWrite.isotpConf[chn].RxRevID >> 8) & 0xff;
        ID2 = (m_sysConfWrite.isotpConf[chn].RxRevID >> 16) & 0xff;
        ID1 = (m_sysConfWrite.isotpConf[chn].RxRevID >> 24) & 0xff;
        SET_BIT(ID1, 7);
        raw.append(ID1);
        raw.append(ID2);
        raw.append(ID3);
        raw.append(ID4);
    }
    if (m_sysConfWrite.isotpConf[chn].RxRevExtendedIDIncluded) {
        raw.append(XD);
    }

    //#mask
    char ID1m = 0;
    char ID2m = 0;
    if (!(bool)IS_EXTENDED(m_sysConfWrite.isotpConf[chn].RxRevIDMask)) {
        //11bits
        ID2m = m_sysConfWrite.isotpConf[chn].RxRevIDMask & 0xff;
        ID1m = (m_sysConfWrite.isotpConf[chn].RxRevIDMask >> 8) & 0xff;
        raw.append(ID1m);
        raw.append(ID2m);
    } else {
        //29bits
        char ID3m = 0;
        char ID4m = 0;
        ID4m = m_sysConfWrite.isotpConf[chn].RxRevIDMask & 0xff;
        ID3m = (m_sysConfWrite.isotpConf[chn].RxRevIDMask >> 8) & 0xff;
        ID2m = (m_sysConfWrite.isotpConf[chn].RxRevIDMask >> 16) & 0xff;
        ID1m = (m_sysConfWrite.isotpConf[chn].RxRevIDMask >> 24) & 0xff;
        raw.append(ID1m);
        raw.append(ID2m);
        raw.append(ID3m);
        raw.append(ID4m);
    }
    if (m_sysConfWrite.isotpConf[chn].RxRevExtendedIDMaskIncluded) {
        char XDm = m_sysConfWrite.isotpConf[chn].RxRevExtendedIDMask;
        raw.append(XDm);
    }

#ifndef F_NO_DEBUG
    qDebug() << "isotp received data: " << raw.toHex(' ').constData();
#endif

//    pro->sendMsgRaw(raw);
}

void DeviceConfig::flowControlMessageConfiguration(int chn)
{
    if (chn > 1 || chn < 0) {
        return;
    }
    //CAN 1: XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    //CAN 2: XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    QByteArray raw;
    char header = (chn == 0) ? 0xC4 : 0xCC;
    char id = 0x08;
    raw.append(header);
    raw.append(id);

    char XX = 0;
    if (m_sysConfWrite.isotpConf[chn].RxFlwCtrlPadWith00) {
        XX |= 0x01;
    }
    if (m_sysConfWrite.isotpConf[chn].RxFlwCtrlFlowStatus) {
        XX |= (0x01 << 2);
    } else {
        XX &= ~(0x01 << 2);
    }
    raw.append(XX);

    char YY = m_sysConfWrite.isotpConf[chn].RxFlwCtrlBlockSize;
    char ZZ = m_sysConfWrite.isotpConf[chn].RxFlwCtrlSTmin;
    raw.append(YY);
    raw.append(ZZ);

    //#ID
    char ID1 = 0;
    char ID2 = 0;
    if (!(bool)IS_EXTENDED(m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId)) {
        //11bits
        ID2 = m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId & 0xff;
        ID1 = (m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId >> 8) & 0xff;
        raw.append(ID1);
        raw.append(ID2);
    } else {
        //29bits
        char ID3 = 0;
        char ID4 = 0;
        ID4 = m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId & 0xff;
        ID3 = (m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId >> 8) & 0xff;
        ID2 = (m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId >> 16) & 0xff;
        ID1 = (m_sysConfWrite.isotpConf[chn].RxFlwCtrlCanId >> 24) & 0xff;
        SET_BIT(ID1, 7);
        raw.append(ID1);
        raw.append(ID2);
        raw.append(ID3);
        raw.append(ID4);
    }
    if (m_sysConfWrite.isotpConf[chn].RxFlwCtrlExtendedIdIncluded) {
        char XD = m_sysConfWrite.isotpConf[chn].RxFlwCtrlExtendedId;
        raw.append(XD);
    }
#ifndef F_NO_DEBUG
    qDebug() << "isotp flwCtrl data: " << raw.toHex(' ').constData();
#endif
//    pro->sendMsgRaw(raw);
}

void DeviceConfig::configureReceiveData(int chn)
{
    receiveMessageConfiguration(chn);
    flowControlMessageConfiguration(chn);
}

void DeviceConfig::SendISOTPCmdsToDevice(int chn)
{
    configureTransmitData(chn);
    configureReceiveData(chn);
}

void DeviceConfig::clearISOTPTxConfigure(int chn)
{
    QByteArray raw;
    char header = chn ? 0xC4 : 0xCC;
    char id = 0x06;
    char value = 0xFF;
    raw.append(header);
    raw.append(id);
    raw.append(value);

//    pro->sendMsgRaw(raw);
}

void DeviceConfig::clearISOTPRxConfigure(int chn)
{
    QByteArray raw;
    char header = chn ? 0xC4 : 0xCC;
    char id = 0x08;
    char value = 0xFF;
    raw.append(header);
    raw.append(id);
    raw.append(value);

//    pro->sendMsgRaw(raw);
}

void DeviceConfig::isotp_warning(QString arg)
{
    QString str = QString("Please input the correct value %0").arg(arg);
    QMessageBox::warning(this, tr("ISOTP Configure"), str);
}

void DeviceConfig::on_btnCan1BtList_clicked()
{
    action_btnCanBtList_clicked(false, 0);
}

void DeviceConfig::on_btnCan2BtList_clicked()
{
    action_btnCanBtList_clicked(false, 1);
}

void DeviceConfig::on_btnCan1FDBtList_clicked()
{
    action_btnCanBtList_clicked(true, 0);
}

void DeviceConfig::on_btnCan2FDBtList_clicked()
{
    action_btnCanBtList_clicked(true, 1);
}

void DeviceConfig::on_btnCan1Confirm_clicked() //added by ly 2023.6.29 for manual calculate baudrate and samplepoint
{
    action_btnCanConfirm_clicked(false, 0);
}

void DeviceConfig::on_btnCan2Confirm_clicked()
{
    action_btnCanConfirm_clicked(false, 1);
}

void DeviceConfig::on_btnCan1FDConfirm_clicked()
{
    action_btnCanConfirm_clicked(true, 0);
}

void DeviceConfig::on_btnCan2FDConfirm_clicked()
{
    action_btnCanConfirm_clicked(true, 1);
}


void DeviceConfig::action_canFreq_currentTextChanged(int index, int subBusId)
{
    QComboBox *wgBtRate = ui->cbCan1BtRate;//((subBusId == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt  = ui->leCan1BtSpt;//((subBusId == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs  = ui->leCan1BtPrs;//((subBusId == 0) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1  = ui->leCan1BtPs1;//((subBusId == 0) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2  = ui->leCan1BtPs2;//((subBusId == 0) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw  = ui->leCan1BtSjw;//((subBusId == 0) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp  = ui->leCan1BtBrp;//((subBusId == 0) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8 = ui->leCan1BtDiv8;//((subBusId == 0) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    bitTimingParameter_t btp;
    CAN_CONF_ST &canConf = m_sysConfRead.canConf[subBusId];
    quint32 baudrate = 0, sptInt = 0;
    bool ret = XCmdFrame::getFdArbiRateBitTimingByIndex(index, &btp);
    bool ret1 = CANBitTimingCal::calBitTimingBaseParameters(
                btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
                &sptInt, &baudrate);

    wgBtRate->setCurrentText(QString::number(baudrate));
    wgBtSpt->setCurrentText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
    wgBtPrs->setText(QString::number(btp.propseg));
    wgBtPs1->setText(QString::number(btp.pseg1));
    wgBtPs2->setText(QString::number(btp.pseg2));
    wgBtSjw->setText(QString::number(btp.sjw));
    wgBtBrp->setText(QString::number(btp.brp));
    wgBtDiv8->setText(QString::number(btp.reserve1));
#ifdef DEBUG_TOBE_REMOVED
    qDebug() << "action_canFreq_activated called" << subBusId << index;
#endif

    // read bit timing parameters from predefined values
//    if (!AppGlobals::instance().isFDSupport()) {
//        bool ret = XCmdFrame::getStdBitTimingByIndex(index, &btp);
//        if (ret) {
//            quint32 baudrate = 0, sptInt = 0;
//            bool ret = CANBitTimingCal::calBitTimingBaseParameters(
//                        btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
//                        &sptInt, &baudrate);
//            if (ret) {
//                wgBtRate->setCurrentText(QString::number(baudrate));
//                wgBtSpt->setText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
//                wgBtPrs->setText(QString::number(btp.propseg));
//                wgBtPs1->setText(QString::number(btp.pseg1));
//                wgBtPs2->setText(QString::number(btp.pseg2));
//                wgBtSjw->setText(QString::number(btp.sjw));
//                wgBtBrp->setText(QString::number(btp.brp));
//                wgBtDiv8->setText(QString::number(btp.reserve1));

//                // record btp for later calculating
//                m_stdBtpTmp[subBusId] = btp;
//            }
//        }
//    } else {
//        bool ret = XCmdFrame::getFdArbiRateBitTimingByIndex(index, &btp);
//        if (ret) {
//            quint32 baudrate = 0, sptInt = 0;
//            bool ret = CANBitTimingCal::calBitTimingBaseParameters(
//                        btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
//                        &sptInt, &baudrate);
//            if (ret) {
//                wgBtRate->setCurrentText(QString::number(baudrate));
//                wgBtSpt->setText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
//                wgBtPrs->setText(QString::number(btp.propseg));
//                wgBtPs1->setText(QString::number(btp.pseg1));
//                wgBtPs2->setText(QString::number(btp.pseg2));
//                wgBtSjw->setText(QString::number(btp.sjw));
//                wgBtBrp->setText(QString::number(btp.brp));
//                wgBtDiv8->setText(QString::number(btp.reserve1));

//                // record btp for later calculating
//                m_stdBtpTmp[subBusId] = btp;
//            }
//        }
//    }
}

void DeviceConfig::action_canFDFreq_currentTextChanged(int index, int subBusId)
{
    QComboBox *wgFDBtRate = ((subBusId == 0) ? ui->cbCan1FDBtRate : ui->cbCan2FDBtRate);
    QComboBox *wgFDBtSpt  = ui->leCan1FDBtSpt;//((subBusId == 0) ? ui->leCan1FDBtSpt  : ui->leCan2FDBtSpt);
    QLineEdit *wgFDBtPrs  = ((subBusId == 0) ? ui->leCan1FDBtPrs  : ui->leCan2FDBtPrs);
    QLineEdit *wgFDBtPs1  = ((subBusId == 0) ? ui->leCan1FDBtPs1  : ui->leCan2FDBtPs1);
    QLineEdit *wgFDBtPs2  = ((subBusId == 0) ? ui->leCan1FDBtPs2  : ui->leCan2FDBtPs2);
    QLineEdit *wgFDBtSjw  = ((subBusId == 0) ? ui->leCan1FDBtSjw  : ui->leCan2FDBtSjw);
    QLineEdit *wgFDBtBrp  = ((subBusId == 0) ? ui->leCan1FDBtBrp  : ui->leCan2FDBtBrp);
    CAN_CONF_ST &canConf = m_sysConfRead.canConf[subBusId];
    bitTimingParameter_t btp;

    quint32 baudrate = 0, sptInt = 0;
    bool ret = XCmdFrame::getFdDataRateBitTimingByIndex(index, &btp);
    bool ret1 = CANBitTimingCal::calBitTimingBaseParameters(
                btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
                &sptInt, &baudrate);
    wgFDBtRate->setCurrentText(QString::number(baudrate));
    wgFDBtSpt->setCurrentText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
    wgFDBtPrs->setText(QString::number(btp.propseg));
    wgFDBtPs1->setText(QString::number(btp.pseg1));
    wgFDBtPs2->setText(QString::number(btp.pseg2));
    wgFDBtSjw->setText(QString::number(btp.sjw));
    wgFDBtBrp->setText(QString::number(btp.brp));

#ifdef DEBUG_TOBE_REMOVED
    qDebug() << "action_canFDFreq_activated called" << subBusId << index;
#endif

    // read bit timing parameters from predefined values
//    bool ret = XCmdFrame::getFdDataRateBitTimingByIndex(index, &btp);
//    if (ret) {
//        quint32 baudrate = 0, sptInt = 0;
//        bool ret = CANBitTimingCal::calBitTimingBaseParameters(
//                    btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
//                    &sptInt, &baudrate);
//        if (ret) {
//            wgFDBtRate->setCurrentText(QString::number(baudrate));
//            wgFDBtSpt->setText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
//            wgFDBtPrs->setText(QString::number(btp.propseg));
//            wgFDBtPs1->setText(QString::number(btp.pseg1));
//            wgFDBtPs2->setText(QString::number(btp.pseg2));
//            wgFDBtSjw->setText(QString::number(btp.sjw));
//            wgFDBtBrp->setText(QString::number(btp.brp));

//            m_fdBtpTmp[subBusId] = btp;
//        }
//    }
}

/*!
 * \brief DeviceConfig::on_canFreq1_activated
 *
 * We should not use either currentIndexChanged or other functions which will
 * be done programmatically. Since ui initiliazed before m_sysConfRead values
 * update.
 *
 * \param index
 */
void DeviceConfig::on_canFreq1_activated(int index)
{
    action_canFreq_currentTextChanged(index, 0);
}

void DeviceConfig::on_fdDataFreq1_activated(int index)
{
    action_canFDFreq_currentTextChanged(index, 0);
}

void DeviceConfig::on_canFreq2_activated(int index)
{
    action_canFreq_currentTextChanged(index, 1);
}

void DeviceConfig::on_fdDataFreq2_activated(int index)
{
    action_canFDFreq_currentTextChanged(index, 1);
}

void DeviceConfig::action_gpCanStdRateMode_toggled(int id, int subBusId)
{
    QButtonGroup *wgRateMode = ((subBusId == 0) ? m_gpCan1StdRateMode : m_gpCan2StdRateMode);
    QGroupBox *wgBtConfig   = ((subBusId == 0) ? ui->gpCan1BtConfig : ui->gpCan2BtConfig);
    QComboBox *wgPdCanFreq  = ((subBusId == 0) ? ui->canFreq1 : ui->canFreq2);

    QComboBox *wgBtRate     = ((subBusId == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QComboBox *wgBtSpt      = ui->leCan1BtSpt;//((subBusId == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs      = ((subBusId == 0) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtPs1      = ((subBusId == 0) ? ui->leCan1BtPs1 : ui->leCan2BtPs1);
    QLineEdit *wgBtPs2      = ((subBusId == 0) ? ui->leCan1BtPs2 : ui->leCan2BtPs2);
    QLineEdit *wgBtSjw      = ((subBusId == 0) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtBrp      = ((subBusId == 0) ? ui->leCan1BtBrp : ui->leCan2BtBrp);
    QLineEdit *wgBtDiv8     = ((subBusId == 0) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    /*
    QPushButton *wgCan1BtList = ((subBusId == 0) ? ui->btnCan1BtList : ui->btnCan2BtList);
    QComboBox *wgBtRate = ((subBusId == 0) ? ui->cbCan1BtRate : ui->cbCan2BtRate);
    QLineEdit *wgBtSpt  = ((subBusId == 0) ? ui->leCan1BtSpt : ui->leCan2BtSpt);
    QLineEdit *wgBtPrs  = ((subBusId == 0) ? ui->leCan1BtPrs : ui->leCan2BtPrs);
    QLineEdit *wgBtSjw  = ((subBusId == 0) ? ui->leCan1BtSjw : ui->leCan2BtSjw);
    QLineEdit *wgBtDiv8 = ((subBusId == 0) ? ui->leCan1BtDiv8 : ui->leCan2BtDiv8);
    */

#ifdef DEBUG_TOBE_REMOVED
    qDebug() << "action_gpCanStdRateMode_toggled called" << subBusId << wgRateMode->checkedId();
#endif

    int checkedId = wgRateMode->checkedId();
    if (checkedId == RATE_BY_PREDEFINED) {
        wgBtConfig->setDisabled(true);
        wgPdCanFreq->setEnabled(true);

//        action_canFreq_currentTextChanged(wgPdCanFreq->currentIndex(), subBusId);
    } else { // RATE_BY_CUSTOMIZED
        wgBtConfig->setEnabled(true);
        wgPdCanFreq->setDisabled(true);

        CAN_CONF_ST &canConf = m_sysConfRead.canConf[subBusId];
        //BITTIMING_CONF_ST &btp = canConf.stdBt;
        quint32 baudrate = 0, sptInt = 0;
//        bool ret = CANBitTimingCal::calBitTimingBaseParameters(                //blocked by ly 2023.7.10 since software crashed while changing mode(predefine/manul))
//                    btp.propseg, btp.pseg1, btp.pseg2, btp.brp,
//                    &sptInt, &baudrate);
//        if (ret) {
//            wgBtRate->setCurrentText(QString::number(baudrate));
//            wgBtSpt->setText(QString::number(static_cast<double>(sptInt)/10, 'f', 1));
//            wgBtPrs->setText(QString::number(btp.propseg));
//            wgBtPs1->setText(QString::number(btp.pseg1));
//            wgBtPs2->setText(QString::number(btp.pseg2));
//            wgBtSjw->setText(QString::number(btp.sjw));
//            wgBtBrp->setText(QString::number(btp.brp));
//            wgBtDiv8->setText(QString::number(btp.reserve1));
//        }
    }
}

void DeviceConfig::action_gpCanFDRateMode_toggled(int id, int subBusId)
{

    QButtonGroup *wgRateMode = m_gpCan1FDRateMode;//((subBusId == 0) ? m_gpCan1FDRateMode : m_gpCan2FDRateMode);
    QGroupBox *wgBtConfig = ui->gpCan1FDBtConfig;//((subBusId == 0) ? ui->gpCan1FDBtConfig : ui->gpCan2FDBtConfig);
    QComboBox *wgPdCanFreq  = ui->fdDataFreq1;//((subBusId == 0) ? ui->fdDataFreq1 : ui->fdDataFreq2);


    int checkedId = wgRateMode->checkedId();
    if (checkedId == RATE_BY_PREDEFINED) {
        wgBtConfig->setDisabled(true);
        wgPdCanFreq->setEnabled(true);
        ui->label_43->setDisabled(true);
    } else { // RATE_BY_CUSTOMIZED
        wgBtConfig->setEnabled(true);
        wgPdCanFreq->setDisabled(true);
        ui->label_43->setEnabled(true);
    }
}

void DeviceConfig::onManual_gpCan1StdRateMode_toggled(int id, bool checked)
{

    action_gpCanStdRateMode_toggled(id, 0);
}

void DeviceConfig::onManual_gpCan2StdRateMode_toggled(int id, bool checked)
{

    action_gpCanStdRateMode_toggled(id, 1);
}

void DeviceConfig::onManual_gpCan1FDRateMode_toggled(int id, bool checked)
{

    action_gpCanFDRateMode_toggled(id, 0);
}

void DeviceConfig::onManual_gpCan2FDRateMode_toggled(int id, bool checked)
{

    action_gpCanFDRateMode_toggled(id, 1);
}

void DeviceConfig::on_leCan1BtPrs_editingFinished()
{

}

#if 0
void DeviceConfig::on_pb_ClearISOTP_clicked()
{
    qDebug() << "on_pb_ClearISOTP1_clicked";
    clearISOTPTxConfigure();
    clearISOTPRxConfigure();
    on_btnRefresh_clicked();
}
#endif

void DeviceConfig::fillBlankPosWithNoneZeroValue(quint8 *array, size_t size)
{
    if (array == nullptr || size == 0) {
        return;
    }

    size_t i = 0, j = 1;
    while (j < size) {
        if (array[i] == 0) {
            if (array[j] != 0) {
                array[i] = array[j];
                array[j] = 0;
                i++;
                j++;
            } else {
                j++;
                continue;
            }
        } else {
            i++;
            j++;
        }
    }
}

void DeviceConfig::on_pb_filterEnAll_clicked()
{
    for (int row = 0; row < FILTER_MSG_NUM; row++) {
        QString s = ui->tblFilter->item(row, FILTER_CONF_ST::COL_MASK)->text();
        if (!s.isEmpty()) {
            setTableCheckBoxStatus(row, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter, true);
        }
    }
}

void DeviceConfig::on_pb_filterDisAll_clicked()
{
    for (int row = 0; row < FILTER_MSG_NUM; row++) {
        QString s = ui->tblFilter->item(row, FILTER_CONF_ST::COL_MASK)->text();
        if (!s.isEmpty()) {
            setTableCheckBoxStatus(row, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter, false);
        }
    }
}

void DeviceConfig::on_pb_filterDeleteAll_clicked()
{
    /// @date: 2023.01.30 change by mahg
    /// @brief:add: 解决delete后还显示问题
    for(int i=0;i<FILTER_MSG_NUM;i++)
    {
        setTableCheckBoxStatus(i, FILTER_CONF_ST::COL_ENABLE, ui->tblFilter, false);
        QComboBox* box=qobject_cast<QComboBox*>(ui->tblFilter->cellWidget(i,FILTER_CONF_ST::COL_BUS));
        if(box)
            box->setCurrentIndex(0);
       ui->tblFilter->item(i,FILTER_CONF_ST::COL_ID)->setText("");
       ui->tblFilter->item(i,FILTER_CONF_ST::COL_MASK)->setText("");

    }
        QByteArray raw;
        raw = XCmdFrame::buildCanCmdSetFilterDeleteAll();
//        pro->sendMsgRaw(raw);
}

void DeviceConfig::on_cb_Isotp1_toggled(bool checked)
{
    ui->grb_Isotp1_Tx->setEnabled(checked);
    ui->grb_Isotp1_Rx->setEnabled(checked);
}

void DeviceConfig::on_cb_Isotp2_toggled(bool checked)
{
    ui->grb_Isotp2_Tx->setEnabled(checked);
    ui->grb_Isotp2_Rx->setEnabled(checked);
}

void DeviceConfig::on_cbFR1Controller_currentIndexChanged(int index)
{
    QTableWidget *tableWidget = ui->tblFR1Protocol;
    QTableWidgetItem *item;
    int row = 0;

    if (!tableWidget->rowCount())
        return;

//    const ASAM::FIBEX::FBEcu* fbEcu = nullptr;
//    ASAM::FIBEX::FRControllerType *frController = nullptr;
//    ASAM::FIBEX::FRConnectorType *frConnector = nullptr;
//    if (ui->cbFR1Controller->count()) {
//        fbEcu = ui->cbFR1Controller->currentData().value<ASAM::FIBEX::FBEcu *>();
        //qDebug() << *fbEcu;

//        if (fbEcu && fbEcu->m_fxEcu) {
//            if (fbEcu->m_fxEcu->m_controllers.count()) {
//                frController = fbEcu->m_fxEcu->m_controllers.values().at(0);
//            }
//            if (fbEcu->m_fxEcu->m_connectors.count()) {
//                frConnector = fbEcu->m_fxEcu->m_connectors.values().at(0);
//            }
//        }
//    }

//#define UPDATE_PARAM_N(id, dV, cond) {                          \
//    row = g_frNodeItemInfos.value(id).rowIndex;                 \
//    QString dbValueStr = (cond)?QString::number((dV)):"";       \
//    item = tableWidget->item(row, FR_CONF_ST::COL_DATABASE);    \
//    item->setText(dbValueStr);                                  \
//}

//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pAllowHaltDueToClock,
//                   frController->m_allowHaltDueToClock,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pAllowPassiveToActive,
//                   frController->m_allowPassiveToActive,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pdAcceptedStartupRange,
//                   frController->m_acceptedStartupRange,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pClusterDriftDamping,
//                   frController->m_clusterDriftDamping,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pDecodingCorrection,
//                   frController->m_decodingCorrection,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pDelayCompensation_A,
//                   frController->m_delayCompensationA,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pDelayCompensation_B,
//                   frController->m_delayCompensationB,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pdListenTimeout,
//                   frController->m_listenTimeout,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pExternOffsetCorrection,
//                   frController->m_externOffsetCorrection,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pExternRateCorrection,
//                   frController->m_externRateCorrection,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pKeySlotId,
//                   frController->m_keySlotUsage.m_keySlotId,
//                   frController);
////    UPDATE_PARAM_N(XCmdFrame::eFrNp_pKeySlotUsedForStartup,
////                   (frController->m_keySlotUsage.m_keySlotUsage == ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::STARTUP_SYNC)?1:0,
////                   frController);
////    UPDATE_PARAM_N(XCmdFrame::eFrNp_pKeySlotUsedForSync,
////                   (frController->m_keySlotUsage.m_keySlotUsage != ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::NONE)?1:0,
////                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pLatestTx,
//                   frController->m_latestTx,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMacroInitialOffset_A,
//                   frController->m_macroInitialOffsetA,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMacroInitialOffset_B,
//                   frController->m_macroInitialOffsetB,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMicroInitialOffset_A,
//                   frController->m_microInitialOffsetA,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMicroInitialOffset_B,
//                   frController->m_microInitialOffsetB,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pMicroPerCycle,
//                   frController->m_microPerCycle,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pOffsetCorrectionOut,
//                   frController->m_offsetCorrectionOut,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pRateCorrectionOut,
//                   frController->m_rateCorrectionOut,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pSingleSlotEnabled,
//                   frController->m_singleSlotEnabled,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pWakeupChannel,
//                   frConnector->m_wakeUpChannel,
//                   frConnector);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pWakeupPattern,
//                   frController->m_wakeUpPattern,
//                   frController);
//    UPDATE_PARAM_N(XCmdFrame::eFrNp_pPayloadLengthDynMax,
//                   frController->m_maxDynamicPayloadLength,
//                   frController);

//#undef UPDATE_PARAM_N

//    m_frControllerIndex = index;

}

SYS_CONF_ST &DeviceConfig::sysConfWrite()
{
    return m_sysConfWrite;
}

void DeviceConfig::createTableCheckBox(int row, int column, QTableWidget *table, bool checkStatus)
{
    if(table->cellWidget(row, column)) {
        setTableCheckBoxStatus(row, column, table, checkStatus);
        return;
    }

    QWidget *cbWidget = new QWidget(table);
    QCheckBox *checkBox = new QCheckBox(cbWidget);
    QHBoxLayout *hlayout = new QHBoxLayout();
    hlayout->addWidget(checkBox);
    hlayout->setAlignment(Qt::AlignCenter);
    hlayout->setContentsMargins(0,0,0,0);

    checkBox->setChecked(checkStatus);
    cbWidget->setLayout(hlayout);

    table->setCellWidget(row, column, cbWidget);
}

void DeviceConfig::setTableCheckBoxStatus(int row, int column, QTableWidget *table, bool checkStatus)
{
    QWidget *w = table->cellWidget(row, column);
    QTableWidgetItem *w1 = table->item(row, column);
    QCheckBox *checkBox = qobject_cast<QCheckBox*>(w->children().at(0));
    checkBox->setChecked(checkStatus);
}

bool DeviceConfig::getTableCheckBoxStatus(int row, int column, QTableWidget *table)
{
    QWidget *w = table->cellWidget(row, column);
    QCheckBox *checkBox = qobject_cast<QCheckBox*>(w->children().at(0));
    return checkBox->isChecked();
}

void DeviceConfig::setTableStyle(QTableWidget *table)
{
    table->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                         "QTableCornerButton::section{background:#C6C6C6;}");
    table->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
}

void DeviceConfig::on_msgsend_clicked()
{
    emit ui->comboBox->lineEdit()->returnPressed();
}
void DeviceConfig::on_msgclear_clicked()
{
    ui->msgresult->clear();
}
void DeviceConfig::comboBox_returnPressed()
{
    if(ui->treeWidget->currentItem()->text(0) == "Message Sender" || "消息发送中心" ==ui->treeWidget->currentItem()->text(0))
    {
        sendHexStrCmd(ui->comboBox->currentText());

        m_isQueryResponseTimeout = false;
        QTimer::singleShot(1000, this, [=](){
            m_isQueryResponseTimeout = true;
        });
    }
}
void DeviceConfig::on_msgloadfile_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Open", QString(), "BusInsight Message File (*.msg);;All Files (*.*)");
    if (fileName.isEmpty())
        return;

    QFile inFile(fileName);

    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    ui->listWidget->clear();

    while (!inFile.atEnd())
    {
        QString line = QString(inFile.readLine().simplified());

        if (line.isEmpty())
            continue;

        ui->listWidget->addItem(new QListWidgetItem(line));
    }
}
void DeviceConfig::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QStringList sl = item->text().split('"');
    if ((sl.count() == 0) || sl[0].isEmpty())
        return;

    sendHexStrCmd(sl[0]);

    m_isQueryResponseTimeout = false;
    QTimer::singleShot(1000, this, [=](){
        m_isQueryResponseTimeout = true;
    });
}
void DeviceConfig::on_msgsendfile_clicked()
{
    QListWidget *listWidget = ui->listWidget;

    for(int i = 0; i < listWidget->count(); ++i) {
        QListWidgetItem* item = listWidget->item(i);
        QStringList sl = item->text().split('"');
        if ((sl.count() == 0) || sl[0].isEmpty())
            continue;
        sendHexStrCmd(sl[0]);
    }

    m_isQueryResponseTimeout = false;
    QTimer::singleShot(1000, this, [=](){
        m_isQueryResponseTimeout = true;
    });
}

void DeviceConfig::sendHexStrCmd(const QString &hexStr)
{
    QString baHexStr = hexStr.simplified().replace(" ", "");

    if (baHexStr.isEmpty()) {
        return;
    }
    QString curDevName = ui->availableDevice->currentText();
    QByteArray raw = QByteArray::fromHex(baHexStr.toLatin1());
//#ifndef F_NO_DEBUG
//    qDebug() << tr("send raw = %1").arg(Utils::Base::formatByteArray(&raw));
//#endif
//    pro->sendMsgRaw(raw);
    int a = wbSendRawDataStrToDev((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t*)baHexStr.toLatin1().data());
}

void DeviceConfig::handleCmdResponse5(wb_uint8_t *datalen,wb_uint16_t dll)
{
    //QString text;

//#ifndef F_NO_DEBUG
    //qDebug() << tr("cmdId = %1, response = %2").arg(cmdId, 2, 16, QChar('0')).arg(response);
//#endif
//    if (m_isQueryResponseTimeout)
//        return;

    //XCmdFrame frame(raw);
    //QString response = frame.handleCmdResponse();
    //text = QString("ACK CMD [0x%1] - %2").arg(frame.cmdId(), 2, 16, QChar('0')).arg(response);
    int length = int(dll);
    QByteArray m_rdata = QByteArray(reinterpret_cast<const char*>(datalen), length);
//    QByteArray m_rdata ;
//    m_rdata.resize(length);
//    memcpy(m_rdata.data(),datalen,length);
    emit senddata(m_rdata);

}

void DeviceConfig::recshowdata(QByteArray m_rdata)
{
    if (curindex == 6)
    {
        ui->msgresult->appendPlainText(m_rdata.toHex());
    }

}

void DeviceConfig::on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item)
{
    if (item->text() == "")
    {
        return;
    }
    if(item->column() ==4)
    {
        emit bustypeChanged(item->row());
    }

    if (item->column() ==1 || item->column() ==2)
    {
        QRegExp rx("^([0-9]|[1-9]\\d|[1-9]\\d{2}|[1-9]\\d{3}"
                   "|[1-5]\\d{4}|6[0-4]\\d{3}|65[0-4]\\d{2}"
                   "|655[0-2]\\d|6553[0-5])$");
        if(!rx.exactMatch(item->text()))
        {
            if (isChinese)
            {
               AppMessageBox::warning(this,"输入类型错误","输入包含非法字符。",{"确定"});
            }
            else
            {
               AppMessageBox::warning(this,"Input Type Error","Input words have invalid character.");
            }
            item->setText("");
            return;
        }
    }
    if (item->column() == 5)
    {

        QRegExp rx_dec ("1[a-fA-F0-9]{0,7}|[a-fA-F0-9]{0,7}");
        if(!rx_dec.exactMatch(item->text()))
        {
            if (isChinese)
            {
                AppMessageBox::warning(this,"输入类型错误","输入字符应该在0-1FFFFFFF之间。",{"确定"});
            }
            else
            {
                AppMessageBox::warning(this,"Input Type Error","Input words should between 0-1FFFFFFF.");
            }
            item->setText("");
            return;
        }
        ui->tblPeriodicMsg->blockSignals(true);
        QString text = item->text();
        if (text.mid(0,2) == "0x" || text.mid(0,2) =="0X")
        {
            text = text.mid(2,-1);
        }
        text = text.toUpper();
        item->setText("0x"+text);
        ui->tblPeriodicMsg->resizeRowsToContents();
        ui->tblPeriodicMsg->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    }
    if (item->column() == 6)
    {
        ui->tblPeriodicMsg->resizeRowsToContents();
        ui->tblPeriodicMsg->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        if (item->text() =="")
        {
            return;
        }
        QRegExp dec("^[0-9A-Fa-f]+$");

        if(!dec.exactMatch(item->text()))
        {
            if (isChinese)
            {
               AppMessageBox::warning(this,"输入类型错误","输入包含非法字符。",{"确定"});
            }
            else
            {
               AppMessageBox::warning(this,"Input Type Error","Input words have invalid character.");
            }
            item->setText("");
            return;
        }
        ui->tblPeriodicMsg->blockSignals(true);
        QString str = item->text();
        int a = ui->tblPeriodicMsg->currentRow();
        if (qobject_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(a,3))->currentIndex() ==0)//->children().at(0))->setEnabled(false);)
        {
            if (str.size()>16)
            {
                if (isChinese)
                {
                    AppMessageBox::warning(this,"长度错误","输入数据长度超过8字节，只保留前8字节。",{"确定"});
                }
                else
                {
                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 8 bytes,the first 8 bytes will be preserved.");
                }
                str = str.mid(0,16);
            }

        }
        else
        {
            if (str.size()>128)
            {
                if (isChinese)
                {
                    AppMessageBox::warning(this,"长度错误","输入数据长度超过64字节，只保留前64字节。",{"确定"});
                }
                else
                {
                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 64 bytes,the first 64 bytes will be preserved.");
                }

                str = str.mid(0,128);
            }
        }

        if (str.count()%2 != 0)
        {
            str = "0"+str;
        }

        int insertCount = (str.count() / 2) + ((str.count() % 2) ? 1 : 0);  // 计算需插入空格的数量
        for (int i = 1; i < insertCount; i++) {                             // 遍历插入空格
            str.insert(3 * i - 1, " ");
        }
        str = str.toUpper();
        item->setText(str);
    }
    ui->tblPeriodicMsg->blockSignals(false);

}


void DeviceConfig::onComboBoxIndexChanged(int index)
{
    int a = ui->tblPeriodicMsg->currentRow();
    if (index == 0)
    {
        qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(a,4)->children().at(0))->setEnabled(false);
    }
    else
    {
        qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(a,4)->children().at(0))->setEnabled(true);
    }
}


void DeviceConfig::on_fdBrsEnable1_stateChanged(int state)
{
    if(state)
    {
        ui->groupBox_2->setEnabled(true);
    }
    else
    {
        ui->groupBox_2->setEnabled(false);
    }
}


void DeviceConfig::oncurchannelTextChanged(QString curchn)
{
    for (int i = 0;i<ui->tblPeriodicMsg->rowCount();i++)
    {
        if (curchn.mid(0,3) == "CAN")
        {
            ((QComboBox *)ui->tblPeriodicMsg->cellWidget(i,3))->clear();
            ((QComboBox *)ui->tblPeriodicMsg->cellWidget(i,3))->addItem("CAN STD");
            ((QComboBox *)ui->tblPeriodicMsg->cellWidget(i,3))->addItem("CAN FD");
//            qobject_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3)->children().at(0))->insertItem(0,"CAN STD");
//            qobject_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3)->children().at(0))->insertItem(1,"CAN FD");
        }
        else
        {
            ((QComboBox *)ui->tblPeriodicMsg->cellWidget(i,3))->clear();
            ((QComboBox *)ui->tblPeriodicMsg->cellWidget(i,3))->addItem("LIN STD");
        }
    }

}
