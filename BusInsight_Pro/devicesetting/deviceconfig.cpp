#include "deviceconfig.h"
//#include "qscreen.h"
#include "qlineedit.h"
#include "qstandarditemmodel.h"
#include "ui_deviceconfig.h"
#include "tprogressdialog.h"
#include "projectobject.h"
#include "connobject.h"
#include "appmessagebox.h"
#include "databasemanager.h"
#include "utils.h"

#include <QDir>
#include <QFileDialog>
#include <QGroupBox>
#include <QIntValidator>
#include <QDataStream>
#include <QDesktopWidget>
#include <QMessageBox>
#include <QSignalMapper>
#include <QPushButton>
#include <QStyleFactory>
#include <QtMath>
#include <QSpinBox>

#include "wizbus_basic.h"
#include "wizbus_error.h"
#include "wizbus_can.h"
#include "wizbus_lin.h"
#include "wizbus_flexray.h"
#include "wizbus_devsetting.h"
#include "wizbus_types.h"

extern bool isChinese;

enum {
    RATE_BY_PREDEFINED = 0,
    RATE_BY_CUSTOMIZED
};

enum {
	WGTIDX_BASICINFO = 0,
    WGTIDX_IPSETTINGS,
    WGTIDX_MESSAGES,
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
    tr("Cyclic Message"),
    tr("CAN Settings"),
    tr("LIN Settings"),
    tr("Management"),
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

static QVector<FrItemInfo> g_frClusterItemInfos = {
    {0, "gColdstartAttempts", "#", "The maximum number of times that a node in this cluster is permitted to attempt to start the cluster by initiating schedule synchronization."},
    {0, "gdActionPointOffset", "MT", "Number of macroticks the action point is offset from the beginning of a static slots or symbol window."},
    {0, "gdCASRxLowMax", "gdBit", ""},
    {0, "gdDynamicSlotIdlePhase", "Minislots", "The duration of the dynamic slot idle phase in minislots."},
    {0, "gdMinislot", "MT", "The duration of a minislot in macroticks."},
    {0, "gdMinislotActionPointOffset", "MT", "Number of macroticks the minislot action point is offset from the beginning of a minislot."},
    {0, "gdStaticSlot", "MT", "The duration of a slot in the static segment."},
    {0, "gdSymbolWindow", "MT", "The duration of the symbol window."},
    {0, "gdTSSTransmitter", "gdBit", "Number of bits in the Transmission Start Sequence."},
    {0, "gdWakeupSymbolRxIdle", "gdBit", "Number of bits used by the node to test the duration of the \"idle\" portion of a received wakeup symbol."},
    {0, "gdWakeupSymbolRxLow", "gdBit", "Number of bits used by the node to test the LOW portion of a received wakeup symbol."},
    {0, "gdWakeupSymbolRxWindow", "gdBit", "Number of bits used by a node to test the overall duration of a received wakeup symbol."},
    {0, "gdWakeupSymbolTxIdle", "gdBit", "Number of bits used by the node to transmit the idle phase between two low phases inside a wakeup pattern."},
    {0, "gdWakeupSymbolTxLow", "gdBit", "Number of bits used by the node to transmit the low phase of a transmitted wakeup symbol."},
    {0, "gListenNoise", "#", ""},
    {0, "gMacroPerCycle", "#", "The number of macroticks in a communication cycle"},
    {0, "gMaxWithoutClockCorrectionFatal", "#", "Threshold used for testing the vClockCorrectionFailed counter."},
    {0, "gMaxWithoutClockCorrectionPassive", "#", "Threshold used for testing the vClockCorrectionFailed counter."},
    {0, "gNumberOfMinislots", "#", "Number of minislots in the dynamic segment."},
    {0, "gNumberOfStaticSlots", "#", "The number of static slots in the static segment."},
    {0, "gOffsetCorrectionStart", "#", "Start of the offset correction phase within the NIT, expressed as the number of macroticks from the start of cycle."},
    {0, "gPayloadLengthStatic", "#", "Payload length of a static frame (All static frames in a cluster have the same payload length)."},
    {0, "gSyncNodeMax", "#", "Maximum number of nodes that may send frames with the sync frame indicator bit set."},
    {0, "gNetworkManagementVectorLength", "#", ""},
    //g_frNodeItemInfos
    {0, "pAllowHaltDueToClock", "", "Boolean flag that controls the transition to the POC:halt state due to a clock synchronization errors."},
    {0, "pAllowPassiveToActive", "#", "Number of consecutive even/odd cycle pairs that must have valid clock correction terms before the CC will be allowed to transition from the POC:normal passive state to POC:normal active state."},
    {0, "pdAcceptedStartupRange", "uT", "Expanded range of measured clock deviation allowed for startup frames during integration."},
    {0, "pClusterDriftDamping", "uT", "Local cluster drift damping factor used for rate correction."},
    {0, "pDecodingCorrection", "uT", "Value used by the receiver to calculate the difference between primary time reference point and secondary time reference point."},
    {0, "pDelayCompensation_A", "uT", "Value used to compensate for reception delays on channel A."},
    {0, "pDelayCompensation_B", "uT", "Value used to compensate for reception delays on channel B."},
    {0, "pdListenTimeout", "uT", "Upper limit for the start up listen timeout and wake up listen timeout."},
    //{0, "pdMaxDrift", "uT", "Maximum drift offset between two nodes that operate with unsynchronized clocks over one communication cycle."},
    {0, "pExternOffsetCorrection", "uT", "Number of microticks added or subtracted to the NIT to carry out a host-requested external offset correction."},
    {0, "pExternRateCorrection", "uT", "Number of microticks added or subtracted to the cycle to carry out a host-requested external rate correction."},
    {0, "pKeySlotId", "", ""},
    {0, "pKeySlotUsedForStartup", "", "The Key Slot is used to transmit a startup frame."},
    {0, "pKeySlotUsedForSync", "", "The Key Slot is used to transmit a sync frame."},
    {0, "pLatestTx", "#", "Number of the last minislot in which a frame transmission can start in the dynamic segment."},
    {0, "pMacroInitialOffset_A", "MT", "Integer number of macroticks between the static slot boundary and the closest macrotick boundary of the secondary time reference point based on the nominal macrotick duration."},
    {0, "pMacroInitialOffset_B", "MT", "Integer number of macroticks between the static slot boundary and the closest macrotick boundary of the secondary time reference point based on the nominal macrotick duration."},
    {0, "pMicroInitialOffset_A", "uT", "Number of microticks between the closest macrotick boundary described by gMacroInitialOffset and the secondary time reference point."},
    {0, "pMicroInitialOffset_B", "uT", "Number of microticks between the closest macrotick boundary described by gMacroInitialOffset and the secondary time reference point."},
    {0, "pMicroPerCycle", "uT", "Nominal number of microticks in the communication cycle of the local node."},
    {0, "pOffsetCorrectionOut", "uT", "Magnitude of the maximum permissible offset correction value."},
    {0, "pRateCorrectionOut", "uT", "Magnitude of the maximum permissible rate correction value."},
    {0, "pSingleSlotEnabled", "", "Flag indicating whether or not the node shall enter single slot mode following startup."},
    {0, "pWakeupChannel", "", ""},
    {0, "pWakeupPattern", "#", "Number of repetitions of the wakeup symbol that are combined to form a wakeup pattern when the node enters the POC:wakeup send state."},
    {0, "pPayloadLengthDynMax", "#", ""},
};

enum TreeWidgetRow {
    kDeviceInfo,
    kIpSettings,
    kCyclicMessage,
    kCanSettings,
    kLinSettings,
    kFxrSettings,
    kManagement
};

/// @date: 2024.02.25 change by whm
/// 因为布局中会用到widget添加layout再添加checkbox让checkbox居中
/// 以下提供两个函数，用于方便的操作checkbox
static QWidget *packageCb(QCheckBox *cb)
{
    cb->setObjectName("cb");
    QWidget *w = new QWidget;
    QLayout *layout = new QHBoxLayout(w);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->setAlignment(Qt::AlignCenter);
    layout->addWidget(cb);
    return w;
}

static QCheckBox *getPackageCb(QWidget *w)
{
    for(auto child : w->children())
    {
        if(child->objectName() == "cb")
        {
            return static_cast<QCheckBox*>(child);
        }
    }
    Q_ASSERT(false);
    return nullptr;
}

DeviceConfig::DeviceConfig( QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DeviceConfig)
{
    ui->setupUi(this);
    setWindowFlags(Qt::Drawer);
    aSamplePoint.resize(24);
    dSamplePoint.resize(24);
    for (int i = 0;i<ui->treeWidget->topLevelItemCount();i++)
    {
        QTreeWidgetItem *item = ui->treeWidget->topLevelItem(i);
        item->setIcon(0,QIcon(":/resource/mainwindow/expand.png"));
        ui->treeWidget->setIconSize(QSize(16,16));
    }

    ui->linSpeed1->setAttribute(Qt::WA_InputMethodEnabled, false);
    //ui->tblPeriodicMsg->setAttribute(Qt::WA_InputMethodEnabled, false);

    //ui->tblPeriodicMsg->setInputMethodHints(Qt::ImhHiddenText);
    ui->tblLIN1SST->setInputMethodHints(Qt::ImhHiddenText);

    connect(ui->leCan1BtSpt, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DeviceConfig::on_cansamplepoint);

    connect(ui->leCan1FDBtSpt, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DeviceConfig::on_canfdsamplepoint);

    connect(this,&DeviceConfig::sendCurname,
            &AppSingleton<ConnObject>::instance(),&ConnObject::curname);

    initIpPage();
    initCycMsgPage();
    initCanPage();
    initLinPage();
    initFxrPage();
    queryParentItemData(kDeviceInfo);
    initChannelModule();
}

void DeviceConfig::presentDataInitialize()
{
    bool isConnected = true;
	for (int i = WGTIDX_BEGIN; i < WGTIDX_END; i++) {
        ui->stackedWidget->widget(i)->setEnabled(isConnected);
	}
    // not support now
    //ui->ckFR1Enable->setChecked(true);
    //ui->ckFR1Enable->setDisabled(true);
    //resetPeriodicMessageTable();

    resetSSTTable();
    resetFR1ProtocolTable();

    //queryDeviceConfig();
}

/*!
 * \brief DeviceConfig::initAndShow
 * Init widgets which maybe change when connect to different device
 */
//void DeviceConfig::initPage()
//{
//    ui->rbCan1StdRatePdv->setEnabled(true);
//    ui->rbCan1FDRatePdv->setEnabled(true);
//    ui->rbCan1StdRateCtv->setEnabled(true);
//    ui->rbCan1FDRateCtv->setEnabled(true);
//    ui->gbTrafficControlCAN1->show();

//    //ui->gpFdEnable1->show();

//    ui->canFreq1->clear();

//    typedef QPair<QString,CanBaudrate> StrRate;
//    QList<StrRate> listStrRate;
//    listStrRate<<qMakePair(QString("100K"),BAUDRATE_100000)
//                <<qMakePair(QString("125K"),BAUDRATE_125000)
//                <<qMakePair(QString("160K"),BAUDRATE_160000)
//                <<qMakePair(QString("200K"),BAUDRATE_200000)
//                <<qMakePair(QString("250K"),BAUDRATE_250000)
//                <<qMakePair(QString("400K"),BAUDRATE_400000)
//                <<qMakePair(QString("500K"),BAUDRATE_500000)
//                <<qMakePair(QString("800K"),BAUDRATE_800000)
//                <<qMakePair(QString("1M"),BAUDRATE_1000000);
//    for(auto& pair:listStrRate)
//    {
//        ui->cbCan1BtRate->addItem(pair.first,pair.second);
//        ui->canFreq1->addItem(pair.first,pair.second);
//    }

//    listStrRate<<qMakePair(QString("1.25M"),BAUDRATE_1250000)
//               <<qMakePair(QString("1.6M"),BAUDRATE_1600000)
//                <<qMakePair(QString("2M"),BAUDRATE_2000000)
//                <<qMakePair(QString("2.5M"),BAUDRATE_2500000)
//                <<qMakePair(QString("4M"),BAUDRATE_4000000)
//                <<qMakePair(QString("5M"),BAUDRATE_5000000);

//    for (auto& pair : listStrRate) {
//        ui->fdDataFreq1->addItem(pair.first,pair.second);
//        ui->cbCan1FDBtRate->addItem(pair.first,pair.second);
//    }

//    ui->canFreq1->setCurrentIndex(0);
//    ui->fdDataFreq1->setCurrentIndex(0);
//    ui->cbCan1BtRate->setCurrentIndex(0);

//    ui->gpEthIPSettings->setEnabled(true);
//    ui->linVersion1->setCurrentIndex(1);

//    presentDataInitialize();
//}


/// @date: 2023.09.18 change by ly
/// @brief:update available device name
//void DeviceConfig::on_availableDeviceChanged()
//{
//    QString curDevName = ui->availableDevice->currentText();

//    wbGetLibVersion(softversion,length);
//    unsigned short len = 1024;
//    char firmwareVersion[1024]= {'\0'};
//    wbGetDevFirmware((wb_int8_t *)curDevName.toUtf8().constData(),(wb_int8_t *)firmwareVersion,len);

//    QByteArray curversion = QByteArray::fromRawData((char*)softversion, length);

//    QByteArray res1 = QByteArray::fromRawData((char*)firmwareVersion, len);

//    ui->lblSoftwareVersion->setText(QString::fromUtf8(res1));
//    ui->lblDeviceName->setText(curDevName);
//    ui->lblSerialNumber->setText(curversion);
//    emit sendCurname(curDevName);
//}

//void DeviceConfig::queryDeviceConfig()
//{
//    ConnObject &conobject= AppSingleton<ConnObject>::instance();


//    if (curindex == 3)
//    {

//        if (curchn == "CAN Settings"|| curchn == "CAN设置")//can位置默认显示can1
//        {
//            return;
//        }
//        QString m_chnname = conobject.getRealName(curchn);//同步修改
//        if (m_chnname.isEmpty())
//        {
//            return;
//        }
//        //获取可变波特率 brs
//        unsigned char fdenable;
//        unsigned char brsenable;
//        wbGetCanfdOption((const wb_int8_t *)m_chnname.toLatin1().data(),
//                        &fdenable,
//                        &brsenable);
//        //ui->gpFdEnable1->setChecked(fdenable);
//        ui->fdBrsEnable1->setChecked(brsenable);

//        /// @date: 2023.08.30 change by ly
//        /// @brief:
//        /// 该接口用于外部使用，只获取波特率，内部操作需要获取所有参数

//        unsigned char transMode;
//        wbGetCanTxQueueType((const wb_int8_t *)m_chnname.toLatin1().data(),&transMode);
//        if (transMode)
//        {
//            ui->rbCan1FIFOMode->setChecked(true);

//        }
//        else
//        {
//            ui->rbCan1TurBoMode->setChecked(true);
//        }


//        //终端电阻
//        unsigned char terminalres;
//        wbGetCanResistorState((const wb_int8_t *)m_chnname.toLatin1().data(),&terminalres);
//        ui->terminalresistance->setChecked(terminalres);

//        //获取当前采样点配置
//        unsigned char preandcus = 0;

//        SamplePoint_T m_samplepoint = {};
//        int ret=wbGetCanSamplePoint(m_chnname.toLatin1().data(),
//                                  &preandcus,
//                                  &m_samplepoint,
//                                  0
//                                );

//        if (preandcus)
//        {
//            ui->rbCan1StdRateCtv->setChecked(true);
//            ui->canFreq1->setEnabled(false);
//        }
//        else
//        {
//            ui->rbCan1StdRatePdv->setChecked(true);
//            ui->canFreq1->setEnabled(true);
//            ui->canFreq1->setCurrentIndex(ui->canFreq1->findData(m_samplepoint.baudrate));
//        }

//        ui->cbCan1BtRate->setCurrentIndex(ui->cbCan1BtRate->findData(m_samplepoint.baudrate));
//        int num=getSampleList(m_samplepoint.baudrate,false);
//        if(num)
//        {
//            ui->leCan1BtSpt->clear();
//            for(int i=0;i<num;i++){
//                ui->leCan1BtSpt->addItem(QString::number(aSamplePoint[i].sample,'f',2),aSamplePoint[i].sample);
//            }
//            ui->leCan1BtSpt->setCurrentIndex(ui->leCan1BtSpt->findData(m_samplepoint.sample));
//        }
//        ui->leCan1BtPrs->setText(QString::number(m_samplepoint.pro_seg,10));
//        ui->leCan1BtPs1->setText(QString::number(m_samplepoint.phase_seg1,10));
//        ui->leCan1BtPs2->setText(QString::number(m_samplepoint.phase_seg2,10));
//        ui->leCan1BtSjw->setText(QString::number(m_samplepoint.rJumpwidth,10));
//        ui->leCan1BtBrp->setText(QString::number(m_samplepoint.preDivider,10));


//        unsigned char fdpreandcus = 0;

//        SamplePoint_T datasamplepoint1= {};

//        wbGetCanSamplePoint(m_chnname.toLatin1().data(),
//                                  &fdpreandcus,
//                                  &datasamplepoint1,
//                                  1
//                                );
//        if (fdpreandcus)
//        {
//            ui->rbCan1FDRateCtv->setChecked(true);
//            ui->fdDataFreq1->setEnabled(false);

//        }
//        else
//        {
//            ui->rbCan1FDRatePdv->setChecked(true);
//            ui->fdDataFreq1->setEnabled(true);
//            ui->fdDataFreq1->setCurrentIndex(ui->fdDataFreq1->findData(datasamplepoint1.baudrate));
//        }

//        ui->cbCan1FDBtRate->setCurrentIndex(ui->cbCan1FDBtRate->findData(datasamplepoint1.baudrate));
//        num=getSampleList(datasamplepoint1.baudrate,true);
//        if(num)
//        {
//            ui->leCan1FDBtSpt->clear();
//            for(int i=0;i<num;i++){
//                ui->leCan1FDBtSpt->addItem(QString::number(dSamplePoint[i].sample,'f',2),dSamplePoint[i].sample);
//            }
//            ui->leCan1FDBtSpt->setCurrentIndex(ui->leCan1FDBtSpt->findData(datasamplepoint1.sample));
//        }

//        ui->leCan1FDBtPrs->setText(QString::number(datasamplepoint1.pro_seg,10));
//        ui->leCan1FDBtPs1->setText(QString::number(datasamplepoint1.phase_seg1,10));
//        ui->leCan1FDBtPs2->setText(QString::number(datasamplepoint1.phase_seg2,10));
//        ui->leCan1FDBtSjw->setText(QString::number(datasamplepoint1.rJumpwidth,10));
//        ui->leCan1FDBtBrp->setText(QString::number(datasamplepoint1.preDivider,10));

//    }

//    if (curindex == 4)
//    {

//        resetSSTTable();
//        QString m_chnname1 = conobject.getRealName(curchn);//名称修改
//        if (m_chnname1 == ""|| curchn.mid(0,3) !="LIN")
//        {
//            return;
//        }

//        if (curchn == "LIN Settings" ||curchn ==  "LIN设置")
//        {
//            return;
//        }
//        //获取lin波特率
//        unsigned short linrate;
//        wbGetLinBaudrate((wb_int8_t *)m_chnname1.toLatin1().data(),&linrate);
//        ui->linSpeed1->setText(QString("%1").arg(linrate));

//        //获取lin版本
//        unsigned char linver;
//        wbGetLinVersion((const wb_int8_t *)m_chnname1.toLatin1().constData(),&linver);
//        ui->linVersion1->setCurrentIndex(static_cast<int>(linver));

//        //获取已配置的slave消息的ID
//        unsigned char linid[100] = {0};
//        unsigned char linidnums = 16;
//        wbGetSlaveIds((const wb_int8_t *)m_chnname1.toLatin1().constData(),linid,&linidnums,1);

//        //根据ID获取已配置slave消息的具体参数
//        unsigned char linenable = 0;
//        unsigned char linckm = 0;
//        unsigned char lindata[100] = {0};
//        unsigned char linlen = 10;
//        QTableWidget *tableWidget = ui->tblLIN1SST;
//        for (int i = 0;i<int(linidnums);i++)
//        {
//            linlen = 10;
//            if (tableWidget->item(i,1) == nullptr)
//            {
//                addRow1(tableWidget,LIN_SST_ST::COL_COUNT);
//                resetSSTTableRow(0);
//            }
//            wbGetSlaveDataById((const wb_int8_t *)m_chnname1.toLatin1().data(),
//                                    linid[i],
//                                    &linenable,
//                                    &linckm,
//                                    lindata,
//                                    &linlen,
//                                       1);
//            setTableCheckBoxStatus(i, 0, tableWidget,static_cast<bool>(linenable));//多余代码删除
//            tableWidget->item(i,1)->setText(QString::number(linid[i],16));
//            setTableCheckBoxStatus(i, 2, tableWidget,static_cast<bool>(linckm));

//            QString rData = QByteArray((char *)lindata,linlen).toHex();
//            tableWidget->item(i,3)->setText(rData);

//        }
//    }

////    if (curindex == 2)
////    {
////        fillPeriodicMessageTable();
////    }
//}


//void DeviceConfig::initPMSGTable()
//{
//	QStringList tblHeader;
//    tblHeader<<"Enable"<<"Delay"<<"Period"<<"Frame Type"<<"BRS"<<"ID"<<"Data";
//    ui->tblPeriodicMsg->horizontalHeader()->setMinimumSectionSize(20);
//	ui->tblPeriodicMsg->setColumnCount(PERIOD_CONF_ST::COL_COUNT);
//	ui->tblPeriodicMsg->setHorizontalHeaderLabels(tblHeader);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_ENABLE, 60);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_DELAY, 60);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_PERIOD, 60);
////    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_BUS, 55);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_FORMAT, 85);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_BRS, 40);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_ID, 70);
//    ui->tblPeriodicMsg->setColumnWidth(PERIOD_CONF_ST::COL_DATA, 220);
//    setTableStyle(ui->tblPeriodicMsg);
//    QFont font;
//    font.setFamily("等线");
//    font.setPointSize(9);
//    ui->tblPeriodicMsg->setFont(font);
//    ui->tblPeriodicMsg->horizontalHeader()->setStyleSheet("font-family:等线; font:9pt;");
//    ui->tblPeriodicMsg->verticalHeader()->setStyleSheet("font-family:等线; font:9pt;");

//}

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
    }

    tableWidget->setCurrentItem(tableWidget->item(0, 0));
}


//void DeviceConfig::resetPMSGTblRow(int row)
//{
//	if (row >= ui->tblPeriodicMsg->rowCount()) //{
//		return;
//    setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, false);
//	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->setText("0");
//    QComboBox *combox = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_FORMAT));
//    combox->setCurrentIndex(0);
//    setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg, false);
//	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText("");
//	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->setText("");
//	ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->setText("0");
//}

//void DeviceConfig::resetPeriodicMessageTable()
//{
//	ui->tblPeriodicMsg->setRowCount(0);
//	ui->tblPeriodicMsg->clearContents();
//}

//读取下位机数据显示
//void DeviceConfig::fillPeriodicMessageTable()
//{
//    /// @date: 2023.10.24 change by ly
//    /// @brief:wizbus4 changed
//    QString m_curVirtulChannel = "";// =  ui->curchannel->currentText();
//    ConnObject &con = AppSingleton<ConnObject>::instance();
//    QString m_curChannel = con.getRealName(m_curVirtulChannel);

//    PROTOCOL_T m_curProtocal ;
//    wbGetProtocolByChnName(m_curChannel.toLatin1().data(),(wb_uint8_t*)&m_curProtocal);
//    RxDataMessage m_rxData;
//    m_rxData.m_Id.canId = 0;


//    unsigned char m_enable = 0;
//    unsigned short m_cycle = 0;
//    unsigned short m_delay = 0;
//    unsigned char m_brs  = 0;

//    for (int row = 0; row < PERIOD_MSG_NUM; row++)
//    {
//        int m_result = wbGetCycleMsgInHw((const wb_int8_t *)m_curChannel.toUtf8().constData(),
//                                row,
//                                &m_enable,
//                                &m_cycle,
//                                &m_delay,
//                                &m_rxData
//                                );
//        if (m_result != 0)
//        {
//            m_rxData.m_Id.canId = 0;
//            m_enable = 0;
//            m_cycle = 0;
//            m_delay = 0;
//            m_rxData.dataLeng=0;
//            m_rxData.option.CanOption.option=0;
//        }

//        qDebug()<<"resilt:"<<m_result;
//        if (ui->tblPeriodicMsg->rowCount() <16)
//        {
//            addRow(ui->tblPeriodicMsg, PERIOD_CONF_ST::COL_COUNT);
//        }

//        createTableCheckBox(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, m_enable);
//        ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->setText(QString::number(m_cycle));
//        ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->setText(QString::number(m_delay));

//        QFont font;
//        font.setFamily("等线");
//        font.setPointSize(8);

//        QComboBox *combox = new QComboBox();
//        QStringList l;
//        if(m_curProtocal==BusCAN)
//            l<<"CAN"<<"CANFD";
//        else
//            if(m_curProtocal==BusLIN)
//                l<<"LINSTD";

//        foreach (const QString s, l) {
//            combox->addItem(s);
//        }

//        combox->setFont(font);
//        combox->view()->setFont(font);
//        int m_type = (m_rxData.option.CanOption.option & 0x80)>>7;
//        combox->setCurrentIndex(m_type);
//        ui->tblPeriodicMsg->setCellWidget(row, PERIOD_CONF_ST::COL_FORMAT, (QWidget *)combox);

//        m_brs = (m_rxData.option.CanOption.option & 0x40)>>6;
//        if (combox->currentIndex() == 1)
//        {
//            createTableCheckBox(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg, m_brs);
//            qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(row,4)->children().at(0))->setEnabled(true);
//        }
//        else
//        {
//            createTableCheckBox(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg, false);
//            qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(row,4)->children().at(0))->setEnabled(false);
//        }

//        connect(combox, QOverload<int>::of(&QComboBox::currentIndexChanged),//只执行一次
//                        this, &DeviceConfig::onComboBoxIndexChanged);
//        if (m_curProtocal==BusCAN)
//        {

//            ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText(QString::number(m_rxData.m_Id.canId,16));
//        }
//        if (m_curProtocal==BusLIN)
//        {
//            ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->setText(QString::number(m_rxData.m_Id.linId.linId,16));
//        }

//        int m_len = m_rxData.dataLeng;
//        QString m_data = QByteArray((char *)m_rxData.data,m_len).toHex();

//        ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->setText(m_data);
//	}
//}


//写入下位机
//void DeviceConfig::writePmsgToDev()
//{
//    QString m_curVirtulChannel = "";// =  ui->curchannel->currentText();
//    ConnObject &con = AppSingleton<ConnObject>::instance();
//    QString m_curChannel = con.getRealName(m_curVirtulChannel);

//    TxDataMessage m_message;
//    unsigned char m_bool;
//    unsigned short m_cycle;
//    unsigned short m_delay = 0;
//    unsigned char m_brs;

//    for (int row = 0; row < PERIOD_MSG_NUM; row++)
//    {

//        m_bool = getTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg)?1:0;

//        m_cycle = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_PERIOD)->text().toInt();

//        m_delay = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DELAY)->text().toInt();


//        QComboBox *cb1 = qobject_cast<QComboBox *>(ui->tblPeriodicMsg->cellWidget(row, PERIOD_CONF_ST::COL_FORMAT));


//        m_brs = getTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_BRS, ui->tblPeriodicMsg)?1:0;

//        if (cb1->currentIndex() == 1 && m_brs)  //can默认不带brs   改三目运算
//        {
//            m_message.option.CanOption.option = 0xC0;
//        }
//        else if (cb1->currentIndex() ==0  && m_brs)
//        {
//             m_message.option.CanOption.option = 0x40;
//        }
//        else if (cb1->currentIndex() == 1 && !m_brs)
//        {
//            m_message.option.CanOption.option = 0x80;
//        }
//        else
//        {
//            m_message.option.CanOption.option = 0;
//        }
//        bool o =true;
//        PROTOCOL_T m_curProtocal ;
//        wbGetProtocolByChnName(m_curChannel.toLatin1().data(),(wb_uint8_t*)&m_curProtocal);
//        if (m_curProtocal==BusCAN)
//        {
//            m_message.m_Id.canId = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text().mid(2,-1).toUInt(&o,16);
//        }
//        if (m_curProtocal==BusLIN)
//        {
//            m_message.m_Id.linId.linId = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_ID)->text().mid(2,-1).toUInt(&o,16);
//        }


//        QString da = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text().replace(" ","");
//        QByteArray dataStr = QByteArray::fromHex(da.toLatin1());
//        m_message.data = (unsigned char*)(dataStr.data());
//        QString m_data = QString((char *)m_message.data);// 重复

//        m_message.dataLen = dataStr.size();
//        if(cb1->currentIndex() == 0 && m_data.size()>8)
//        {
//            if (isChinese)
//            {
//               AppMessageBox::warning(this,"长度错误","输入长度超过8字节",{"确定"});
//            }
//            else
//            {
//               AppMessageBox::warning(this,"Lenght Error","The data lenght is not valid while exceeding 8 bytes.");
//            }
//            continue;
//        }
//        if(cb1->currentIndex() == 1 )
//        {
//            int m_dataLen = m_data.size();
//            QVector<int> a = {0,1,2,3,4,5,6,7,8,12,16,24,32,48,64};

//            if (!a.contains(m_dataLen))
//            {
//                if (isChinese)
//                {
//                   AppMessageBox::warning(this,"长度错误","输入长度不符合CAN FD标准。",{"确定"});
//                }
//                else
//                {
//                   AppMessageBox::warning(this,"Lenght Error","The data lenght is not valid while using CAN FD.");
//                }
//                continue;
//            }
//        }

//        //设定周期性消息
//        wbSetCycleMsgInHw(m_curChannel.toUtf8().constData(),
//                                row,  //index
//                                m_cycle,//消息周期，ms，flexray消息此参数无用
//                                m_delay,//消息延迟，ms，flexray消息此参数无用
//                                &m_message//消息内容
//                             );

//        //使能周期性消息
//        wbEnableCycleMsgInHw(m_curChannel.toUtf8().constData(),
//                            row,
//                            m_bool
//                            );
//	}
//}

//void DeviceConfig::initSSTTable()
//{
//    QTableWidget *tableWidget = ui->tblLIN1SST;

//	QStringList tblHeader;
//    tblHeader<<"Enable"<<"ID"<<"Checksum"<<"Data";
//    tableWidget->setColumnCount(LIN_SST_ST::COL_COUNT);
//    tableWidget->setHorizontalHeaderLabels(tblHeader);
//    tableWidget->setColumnCount(4);
//    tableWidget->setRowCount(16);
//    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_ENABLE, 80);
//    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_ID, 50);
//    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_CKSUM, 90);
//    ui->tblLIN1SST->setColumnWidth(LIN_SST_ST::COL_DATA, 220);
//    setTableStyle(tableWidget);
//    for (int i =0;i<16;i++)
//    {
//        addRow1(tableWidget,LIN_SST_ST::COL_COUNT);
//    }

//}

void DeviceConfig::resetSSTTableRow(int row)
{
    QTableWidget *tableWidget = ui->tblLIN1SST;
    createTableCheckBox(row,LIN_SST_ST::COL_ENABLE, tableWidget, false);

    tableWidget->item(row, LIN_SST_ST::COL_ID)->setText("");

    createTableCheckBox(row, LIN_SST_ST::COL_CKSUM, tableWidget, false);

    tableWidget->item(row, LIN_SST_ST::COL_DATA)->setText("");
}

void DeviceConfig::resetSSTTable()
{
    QTableWidget *tableWidget =ui->tblLIN1SST;

    tableWidget->setRowCount(0);
    tableWidget->clearContents();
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

void DeviceConfig::delcanChildeItem(QTreeWidgetItem *item)
{
    while(item->child(0))
    {
        QTreeWidgetItem *tmp = item->child(0);
        item->removeChild(tmp);
        delete tmp;
    }
}

void DeviceConfig::showEvent(QShowEvent *event)
{
    on_btnRefresh_clicked();
    return QDialog::showEvent(event);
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



DeviceConfig::~DeviceConfig()
{
	delete ui;
}

//void DeviceConfig::createHelper()
//{

//	for(int i = 0; i < pageLabel.size(); i++)
//		stackWidgetHelp.insert(pageLabel[i], i);
//}

void DeviceConfig::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
{
    if(column!=0) return;
    if(item->parent()) //点击到子节点
    {
        int idx = ui->treeWidget->indexOfTopLevelItem(item->parent());
        Q_ASSERT(kCanSettings <= idx && idx <= kFxrSettings);
        int chnIdx = item->parent()->indexOfChild(item);
        queryChildItemData(idx,chnIdx+1);
    }
    else //点击到父节点
    {
        int idx = ui->treeWidget->indexOfTopLevelItem(item);
        if(kCanSettings <= idx && idx <= kFxrSettings) return;
        queryParentItemData(idx);
    }

//    QString inf = item->text(0);

//        if (inf == "设备信息")
//        {
//            ui->stackedWidget->setCurrentIndex(0);
//            curindex =0;
//        }
//        else if (inf == "IP设置")
//        {
//            ui->stackedWidget->setCurrentIndex(1);
//            curindex =1;
//        }
//        else if (inf == "周期性消息")
//        {
//            ui->stackedWidget->setCurrentIndex(2);
//            curindex =2;
//        }
//        else if (inf == "设备管理")
//        {
//            ui->stackedWidget->setCurrentIndex(5);
//            curindex =5;
//        }
//        else if (inf == "CAN设置")
//        {
//            ui->stackedWidget->setCurrentIndex(3);
//            curindex =3;
//        }
//        else if (inf == "LIN设置")
//        {
//            ui->stackedWidget->setCurrentIndex(4);
//            curindex =4;
//        }
//        else
//        {
//            const QString text = item->text(0);

//            if(item->parent())
//            {
//                int pIndex = ui->treeWidget->indexOfTopLevelItem(item->parent());
//                curindex = pIndex;
//                ui->stackedWidget->setCurrentIndex(pIndex);
//                curchn = text;
//                if (pIndex ==3)
//                {
//                    ui->CANsetting->setTitle("Enable "+text);
//                    ui->CANsetting->setEnabled(true);
//                }
//                if (pIndex == 4)
//                {
//                    ui->LINsetting->setTitle("Enable "+text);
//                    ui->LINsetting->setEnabled(true);
//                }

//            }
//            else
//            {
//                curindex = stackWidgetHelp[text];
//                ui->stackedWidget->setCurrentIndex(stackWidgetHelp[text]);
//                curchn = text;

//            }

//        }
//        const QString text = item->text(0);
//        if (curindex ==3 && text == "CAN Settings")
//        {
//            ui->CANsetting->setTitle("Enable");
//            ui->CANsetting->setEnabled(false);
//            return;
//        }
//        else if(curindex ==4 && text == "LIN Settings")
//        {
//            ui->LINsetting->setTitle("Enable");
//            ui->LINsetting->setEnabled(false);
//            return;
//        }
//        else
//        {
//            queryDeviceConfig();
//        }
}


void DeviceConfig::on_cansamplepoint(int index)
{
    ui->leCan1BtPrs->setText(QString::number(aSamplePoint[index].pro_seg,10));
    ui->leCan1BtPs1->setText(QString::number(aSamplePoint[index].phase_seg1,10));
    ui->leCan1BtPs2->setText(QString::number(aSamplePoint[index].phase_seg2,10));
    ui->leCan1BtSjw->setText(QString::number(aSamplePoint[index].rJumpwidth,10));
    ui->leCan1BtBrp->setText(QString::number(aSamplePoint[index].preDivider,10));
}

void DeviceConfig::on_canfdsamplepoint(int index)
{
    ui->leCan1FDBtPrs->setText(QString::number(dSamplePoint[index].pro_seg,10));
    ui->leCan1FDBtPs1->setText(QString::number(dSamplePoint[index].phase_seg1,10));
    ui->leCan1FDBtPs2->setText(QString::number(dSamplePoint[index].phase_seg2,10));
    ui->leCan1FDBtSjw->setText(QString::number(dSamplePoint[index].rJumpwidth,10));
    ui->leCan1FDBtBrp->setText(QString::number(dSamplePoint[index].preDivider,10));
}

void DeviceConfig::feedbackCAN()
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
    ConnObject &conobject= AppSingleton<ConnObject>::instance();
    QString curDevName = conobject.getRealName(curchn);//curchn;

    /// @date: 2023.08.30 change by ly
    /// @brief:
    /// 启用brs是否
    bool o = true;
    //是否启用canfd brs
    //wbSetCanfdOption(curDevName.toLatin1().data(),ui->gpFdEnable1->isChecked(),ui->fdBrsEnable1->isChecked());
    if (ui->rbCan1StdRatePdv->isChecked())
    {
        //can 波特率
        wbSetCanBaudrate(curDevName.toLatin1().data(),ui->canFreq1->currentData().toULongLong());
    }
    else
    {
        SamplePoint m_samplepoint;
        m_samplepoint.baudrate = ui->cbCan1BtRate->currentData().toLongLong();
        m_samplepoint.sample = ui->leCan1BtSpt->currentData().toFloat();
        m_samplepoint.pro_seg = ui->leCan1BtPrs->text().toUInt(&o,10);
        m_samplepoint.phase_seg1 = ui->leCan1BtPs1->text().toUInt(&o,10);
        m_samplepoint.phase_seg2 = ui->leCan1BtPs2->text().toUInt(&o,10);
        m_samplepoint.preDivider = ui->leCan1BtBrp->text().toUInt(&o,10);
        m_samplepoint.rJumpwidth = ui->leCan1BtSjw->text().toUInt(&o,10);

        wbSetCanSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
                            &m_samplepoint,
                            1,
                            0);
    }
    if (ui->rbCan1FDRatePdv->isChecked())
    {
        //canfd 波特率
        wbSetCanDataBaudrate((const wb_int8_t *)curDevName.toLatin1().data(),ui->fdDataFreq1->currentData().toULongLong());
    }
    else
    {

        SamplePoint m_samplepoint1;
        m_samplepoint1.baudrate = ui->cbCan1FDBtRate->currentData().toULongLong();
        m_samplepoint1.sample =ui->leCan1FDBtSpt->currentData().toFloat();
        m_samplepoint1.pro_seg = ui->leCan1FDBtPrs->text().toUInt(&o,10);
        m_samplepoint1.phase_seg1 =ui->leCan1FDBtPs1->text().toUInt(&o,10);
        m_samplepoint1.phase_seg2 =ui->leCan1FDBtPs2->text().toUInt(&o,10);
        m_samplepoint1.preDivider =ui->leCan1FDBtBrp->text().toUInt(&o,10);
        m_samplepoint1.rJumpwidth =ui->leCan1FDBtSjw->text().toUInt(&o,10);

        wbSetCanSamplePoint((const wb_int8_t *)curDevName.toLatin1().data(),
                            &m_samplepoint1,
                            1,
                            1);
    }

    //traffic mode
    bool transmode = ui->rbCan1FIFOMode->isChecked();
    wbSetCanTxQueueType((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)transmode);

    //终端电阻
    wbEnableCanResistor((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t)ui->terminalresistance->isChecked());

}

void DeviceConfig::feedbackLIN()
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed

    ConnObject &con = AppSingleton<ConnObject>::instance();
    QString curDevName = con.getRealName(curchn);

    if (curDevName == "")
    {
        return;
    }

    bool o = true;

    unsigned short curda = QByteArray(ui->linSpeed1->text().toUtf8()).toUInt();


    //lin 波特率
    wbSetLinBaudrate((wb_int8_t *)curDevName.toLatin1().data(),curda);

    //lin 下位机版本 version，0：lin1.3 1:lin2.0
    wbSetLinVersion((const wb_int8_t *)curDevName.toLatin1().data(),ui->linVersion1->currentIndex());

    //lin 添加消息
    QTableWidget *tableWidget = ui->tblLIN1SST;
    int row = tableWidget->rowCount();
    for (int raw = 0; raw < row; raw++)
    {
        QString m_id = tableWidget->item(raw,1)->text().mid(2,-1);
        bool m_ckm = getTableCheckBoxStatus(raw, LIN_SST_ST::COL_CKSUM, tableWidget)?1:0;

        unsigned char *m_data;
//        int m_data = tableWidget->item(raw,3)->text().toUInt(&o,16);
        QString temp_data = tableWidget->item(raw,3)->text().trimmed().replace(" ", "");
        if (temp_data.size()%2 != 0)
        {
            temp_data = "0"+temp_data;
        }
        QByteArray dataStr = QByteArray::fromHex(temp_data.toLatin1());
        m_data = (unsigned char*)(dataStr.data());



        int Bytesize = qCeil(temp_data.size()/2);


        bool enable = getTableCheckBoxStatus(raw, LIN_SST_ST::COL_ENABLE, tableWidget)?1:0;
        wbSetLinSlaveData((const wb_int8_t *)curDevName.toLatin1().data(),
                            (wb_uint8_t) m_id.toUInt(&o,16) /*ID范围为 0x00-0x3f*/,
                            m_data,
                            (wb_uint8_t)Bytesize,
                            (wb_uint8_t)m_ckm,
                                  1);

        wbEnableLinSlaveData((const wb_int8_t *)curDevName.toLatin1().data(),
                            (wb_uint8_t)m_id.toUInt(&o,16), /*当id==0xff时，操作所有已配置消息，id在[0x00,0x3f]之间时，操作单个id*/
                            (wb_uint8_t)enable,
                                     1);

    }

}

//void DeviceConfig::initFR1ProtocolTable()
//{
//    QStringList tblHeader;
//    tblHeader<<"Parameter"<<"Custom"<<"Database"<<"Unit"<<"Description";
//    ui->tblFR1Protocol->setColumnCount(FR_CONF_ST::COL_COUNT);
//    ui->tblFR1Protocol->setHorizontalHeaderLabels(tblHeader);

//    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_NAME, 180);
//    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_CUSTOM, 70);
//    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_DATABASE, 70);
//    ui->tblFR1Protocol->setColumnWidth(FR_CONF_ST::COL_DESCRIPTION, 260);

//    QFont font("Lucida Console", 8, QFont::Normal, false);
//    ui->tblFR1Protocol->setFont(font);
//    //setTableStyle(ui->tblFR1Protocol);
//}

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


void DeviceConfig::resetFR1ProtocolTable()
{
    ui->tblFR1Protocol->setRowCount(0);
    ui->tblFR1Protocol->clearContents();
}



void DeviceConfig::feedbackConfig()
{
//    /// @date: 2023.09.19 change by ly
//    /// @brief:wizbus4 function changed
//    if (curindex == 2)
//    {

//        if (m_index == -1)
//        {
//            ConnObject &conobject= AppSingleton<ConnObject>::instance();
//            QString m_chnname = conobject.getRealName(ui->curchannel->currentText());//同步修改
//            //移除周期性消息
//            wbDelCycleMsgInHw(m_chnname.toUtf8().constData(),m_index);
//            m_index =0;

//        }
//        else
//        {
//            writePmsgToDev();
//        }
//    }
//    if (curindex == 3)
//    {
//        feedbackCAN();
//    }

//    if (curindex == 4)
//    {
//        feedbackLIN();
//    }


////    feedbackFr(0);
////    feedBackFR1ProtocolTable();
	
//    if (curindex == 1)
//    {
//        feedbackIpSettings();

//    }
}

quint32 DeviceConfig::constructUint32FromUint8(quint8 seg0, quint8 seg1, quint8 seg2, quint8 seg3)
{
    quint32 num = 0;
    num = (seg3 << (3 * 8)) | (seg2 << (2 * 8)) | (seg1 << (1 * 8)) | (seg0 << (0 * 8));
    return num;
}



void DeviceConfig::on_btnCancel_clicked()
{
    QWidget::hide();
}

void DeviceConfig::on_btnApply_clicked()
{
    if(0) feedbackConfig(); //方便查看以前的代码，写完后删除改行

    switch (ui->stackedWidget->currentIndex())
    {
        case kDeviceInfo:
            break;
        case kIpSettings:
            configureIpSetting();
            break;
        case kCyclicMessage:
            configureCyclicMessage();
            break;
        case kCanSettings:
            configureCanSettings();
            break;
        case kLinSettings:
            configureLinSettings();
            break;
        case kFxrSettings:
            configureFxrSettings();
            break;
        case kManagement:
            break;
        default:
            Q_ASSERT(false);
            break;
    }
}

void DeviceConfig::on_btnRefresh_clicked()
{
    int idx = ui->stackedWidget->currentIndex();
    Q_ASSERT(kDeviceInfo <= idx && idx <= kManagement);

    if(kCanSettings <= idx && idx <= kFxrSettings)
    {
        int chnIdx = 0;
        if(idx == kCanSettings) chnIdx = ui->canGroupBox->title().split("-").at(1).toInt();
        else if(idx == kLinSettings) chnIdx = ui->linGroupBox->title().split("-").at(1).toInt();
        else if(idx == kFxrSettings) chnIdx = ui->fxrGroupBox->title().split("-").at(1).toInt();
        else Q_ASSERT(false);
        queryChildItemData(idx,chnIdx);
    }
    else
    {
        queryParentItemData(idx);
    }
}

//void DeviceConfig::on_btnPmTblClear_clicked()
//{
//    QString title = "Delete All";
//    QString content = "All messages will be deleted.Continue?";
//    QStringList btnNames = {"Yes","Cancel"};
//    if(isChinese)
//    {
//        title = "全部删除";
//        content = "消息将全部删除，是否继续？";
//        btnNames = (QStringList() << "确定" << "取消");
//    }
//    QString ret = AppMessageBox::warning(this,title,content,btnNames);
//    if(ret != btnNames[0]) return;

//    for(int i=0;i<PERIOD_MSG_NUM ;i++)
//    {
//        setTableCheckBoxStatus(i, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, false);

//        ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_ID)->setText("");
//        ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_DELAY)->setText("0");
//        ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_PERIOD)->setText("0");
//        ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_FORMAT)->setText("");
//        ui->tblPeriodicMsg->item(i,PERIOD_CONF_ST::COL_DATA)->setText("");
//    }

//    m_index = -1;
//}

//void DeviceConfig::on_btnPmTblEnAll_clicked()
//{
//	for (int row = 0; row < PERIOD_MSG_NUM; row++) {
//		QString s = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text();
//		if (!s.isEmpty()) {
//            setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, true);
//		}
//	}
//}

//void DeviceConfig::on_btnPmTblDisAll_clicked()
//{
//	for (int row = 0; row < PERIOD_MSG_NUM; row++) {
//		QString s = ui->tblPeriodicMsg->item(row, PERIOD_CONF_ST::COL_DATA)->text();
//		if (!s.isEmpty()) {
//            setTableCheckBoxStatus(row, PERIOD_CONF_ST::COL_ENABLE, ui->tblPeriodicMsg, false);
//		}
//	}
//}

void DeviceConfig::handle_pbSSTAdd_clicked(int busIndex)
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed
    QTableWidget *tableWidget = ui->tblLIN1SST;//busIndex?ui->tblLIN2SST:ui->tblLIN1SST;

    if (tableWidget->rowCount() >= LIN_SST_NUM) {
		return;
	}

    addRow1(tableWidget, LIN_SST_ST::COL_COUNT);
    resetSSTTableRow(tableWidget->rowCount()-1);
}

void DeviceConfig::handle_pbSSTDelete_clicked(int)
{
    /// @date: 2023.09.19 change by ly
    /// @brief:wizbus4 function changed    
    QString title = "Delete Message";
    QString content = "Messages will be deleted.Continue?";
    QStringList btnNames = {"Yes","Cancel"};
    if(isChinese)
    {
        title = "删除";
        content = "消息将删除，是否继续？";
        btnNames = (QStringList() << "确定" << "取消");
    }
    QString ret = AppMessageBox::warning(this,title,content,btnNames);
    if(ret != btnNames[0]) return;

    QTableWidget *tableWidget = ui->tblLIN1SST;//busIndex?ui->tblLIN2SST:ui->tblLIN1SST;
    ConnObject &con = AppSingleton<ConnObject>::instance();
    QString curDevName = con.getRealName(curchn);
    int rowIndex = tableWidget->currentRow();
    QString curId = tableWidget->item(rowIndex,1)->text();
    bool o = true;
    if (rowIndex != -1) {
        int cc = wbClearLinSlaveData(curDevName.toUtf8().constData(),(unsigned char)curId.toUtf8().toUInt(&o,16),1 );
        tableWidget->removeRow(rowIndex);
        qInfo()<<"outr"<< cc;

    }
}

//void DeviceConfig::handle_tblLIN1SST_itemChanged(QTableWidgetItem *item)
//{
//	if (item == NULL)
//    {
//        return;
//    }

//    if (item->text() == "")
//    {
//        return;
//    }

//    if (item->column() == 1)
//    {
//        QRegExp rx_dec ("[1-3][a-fA-F0-9]{0,1}|[a-fA-F0-9]{0,1}");
//        if(!rx_dec.exactMatch(item->text()))
//        {
//            if (isChinese)
//            {
//               AppMessageBox::warning(this,"输入类型错误","输入包含非法字符。",{"确定"});
//            }
//            else
//            {
//               AppMessageBox::warning(this,"Input Type Error","Input words have invalid character.");
//            }
//            item->setText("");
//            return;
//        }
//        ui->tblLIN1SST->blockSignals(true);
//        QString text = item->text();
//        if (text.mid(0,2) == "0x" || text.mid(0,2) =="0X")
//        {
//            text = text.mid(2,-1);
//        }
//        text = text.toUpper();
//        item->setText("0x"+text);
//    }

//    if (item->column() == 3)
//    {
//        ui->tblLIN1SST->blockSignals(true);
//        QString str = item->text();
//        bool isCkm =  getTableCheckBoxStatus(item->row(), LIN_SST_ST::COL_CKSUM, ui->tblLIN1SST)?1:0;

//        if (isCkm)
//        {
//            if(str.size()>18)
//            {
//                if (isChinese)
//                {
//                    AppMessageBox::warning(this,"长度错误","输入数据长度超过9字节，只保留前9字节。",{"确定"});
//                }
//                else
//                {
//                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 9 bytes,the first 9 bytes will be preserved.");
//                }
//                str = str.mid(0,18);
//            }
//        }
//        else
//        {
//            if (str.size()>16)
//            {
//                if (isChinese)
//                {
//                    AppMessageBox::warning(this,"长度错误","输入数据长度超过8字节，只保留前8字节。",{"确定"});
//                }
//                else
//                {
//                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 8 bytes,the first 8 bytes will be preserved.");
//                }
//                str = str.mid(0,16);
//            }
//        }

//        int insertCount = (str.count() / 2) + ((str.count() % 2) ? 1 : 0);  // 计算需插入空格的数量
//        for (int i = 1; i < insertCount; i++)
//        {                             // 遍历插入空格
//            str.insert(3 * i - 1, " ");
//        }
//        str = str.toUpper();
//        item->setText(str);

//    }
//    ui->tblLIN1SST->blockSignals(false);

////	int row = item->row();
////	int column = item->column();

////	if (column != LIN_SST_ST::COL_ID)
////		return;

////	QString s = item->text();
////	quint8 id, pid;
////	QTableWidget *table = item->tableWidget();
////	if (!s.isEmpty()) {
////		quint64 v = Utils::Base::parseHexStringToNum(s);
////		id = v;
////		if (v < 64) {
////			pid = XBusFrame::linCalculateIdParity(id);
////			table->item(row, LIN_SST_ST::COL_PID)->setText(Utils::Base::formatHexNum(pid));
////		} else {
////			table->item(row, LIN_SST_ST::COL_PID)->setText("Invalid");
////		}
////	} else {
////		if (table->item(row, LIN_SST_ST::COL_PID))
////			table->item(row, LIN_SST_ST::COL_PID)->setText("");
////    }

//}

//void DeviceConfig::on_cbLIN1Enable_toggled(bool checked)
//{
//    if (checked) {
//        ui->widgetLIN1->setEnabled(true);
//    } else {
//        ui->widgetLIN1->setEnabled(false);
//    }
//}


//void DeviceConfig::on_pbLIN1SSTAdd_clicked()
//{
//    handle_pbSSTAdd_clicked(0);
//}

//void DeviceConfig::on_pbLIN1SSTDelete_clicked()
//{
//    handle_pbSSTDelete_clicked(0);
//}

//void DeviceConfig::on_tblLIN1SST_itemChanged(QTableWidgetItem *item)
//{
//    handle_tblLIN1SST_itemChanged(item);
//}


void DeviceConfig::on_btnSave_clicked()
{
    QString curDevName = ui->availableDevice->currentText();
    wbSaveUserConfig((char *)curDevName.toUtf8().constData());
}

void DeviceConfig::on_btnRestore_clicked()
{

    QString curDevName = ui->availableDevice->currentText();

    wbRestoreToDefault((char*)curDevName.toUtf8().constData());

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

    TProgressDialog dialog(1000, this);
    dialog.exec();

    QTimer::singleShot(500, this, [=](){
            presentDataInitialize();
            });
}


//void DeviceConfig::uploadCAN(int i, QString str, QCheckBox *en, QRadioButton *ht, QRadioButton *ft, QRadioButton *st, QRadioButton *mnm, QRadioButton *msy, QRadioButton *mhs,QRadioButton *msl, QRadioButton *mhv, QComboBox *cf)
//{
//	QStringList list = str.split(',');

//	en->setChecked((list[0] == "1")? true:false);

//	if(list[1] == "0") {
//		ht->setChecked(true);
//	}

//	if(list[1] == "1") {
//		ft->setChecked(true);
//	}
//	if(list[1] == "2") {
//		st->setChecked(true);

//	}

//	if(list[2] == "0")
//		mnm->setChecked(true);
//	if(list[2] == "1")
//		msy->setChecked(true);
//	if(list[2] == "2")
//		mhs->setChecked(true);
//	if(list[2] == "3")
//		msl->setChecked(true);
//	if(list[2] == "4")
//		mhv->setChecked(true);

//	qDebug()<<list[3];
//	cf->setCurrentIndex(list[3].toInt());

//}

//int DeviceConfig::uploadLIN1(QString str)
//{
//	QStringList list = str.split(',');
//    //ui->LINsetting->setChecked(((list[0] == "1") ? true:false));
//	ui->linVersion1->setCurrentIndex(list[1].toInt());
//	ui->linSpeed1->setText(list[2]);
//    //ui->ckAutoCksum->setChecked((list[3] == "1")?true:false);

//	return list[4].toInt();
//}

void DeviceConfig::on_btnLoadConfig_clicked()
{
    // QString fileName = QFileDialog::getOpenFileName(this, tr("Open Config File"), QDir::currentPath(), tr("Document files (*.cfg);;All files(*.*)"));
    // if (fileName.isEmpty())
    //     return;
    // downloadThread=QThread::create(&DeviceConfig::sendcm,this,fileName);
    // connect(downloadThread,&QThread::finished,downloadThread,&QThread::deleteLater);
    // downloadThread->start();
}


void DeviceConfig::SlotQMessageBox(QString _title, QString _text)
{
    QMessageBox::information(this, _title, _text);
}

//QString DeviceConfig::downloadcan(int i, QCheckBox *en, QRadioButton*ht, QRadioButton*ft, QRadioButton*st, QRadioButton*mnm, QRadioButton*msy, QRadioButton*mhs, QRadioButton*msl, QRadioButton*mhv, QComboBox *cf)
//{
//	QString line = "";

//	if(en->isChecked())
//		line+="1,";
//	else
//		line+="0,";

//	if(ht->isChecked())
//		line+="0,";
//	else if(ft->isChecked())
//		line+="1,";
//	else if(st->isChecked())
//		line+="2,";

//	if(mnm->isChecked())
//		line+="0,";
//	if(msy->isChecked())
//		line+="1,";
//	if(mhs->isChecked())
//		line+="2,";
//	if(msl->isChecked())
//		line+="3,";
//	if(mhv->isChecked())
//		line+="4,";

//	line+=QString::number(cf->currentIndex());

//	line+="\n";
//	return line;
//}

//QString DeviceConfig::downloadLIN1()
//{
//	QString line = "";

//    //line+=((ui->LINsetting->isChecked()) ? "1,":"0,");
//	line+=QString::number(ui->linVersion1->currentIndex());
//	line+=",";
//	line+=ui->linSpeed1->text();
//	line+=",";
//    //line+=((ui->ckAutoCksum->isChecked())?"1,":"0,");
//    line+= QString::number(ui->tblLIN1SST->rowCount());
//	line+="\n";

//	return line;
//}

void DeviceConfig::on_btnSaveConfig_clicked()
{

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




void DeviceConfig::on_leCan1BtPrs_editingFinished()
{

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
    QCheckBox *checkBox = qobject_cast<QCheckBox*>(w->children().at(0));
    checkBox->setChecked(checkStatus);
}

bool DeviceConfig::getTableCheckBoxStatus(int row, int column, QTableWidget *table)
{
    QWidget *w = table->cellWidget(row, column);
    QCheckBox *checkBox = qobject_cast<QCheckBox*>(w->children().at(0));
    return checkBox->isChecked();
}

//void DeviceConfig::setTableStyle(QTableWidget *table)
//{
//    table->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
//                         "QTableCornerButton::section{background:#C6C6C6;}");
//    table->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
//}



void DeviceConfig::sendHexStrCmd(const QString &hexStr)
{
    QString baHexStr = hexStr.simplified().replace(" ", "");

    if (baHexStr.isEmpty()) {
        return;
    }
    QString curDevName = ui->availableDevice->currentText();
    wbSendRawDataStrToDev((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t*)baHexStr.toLatin1().data());
}


//void DeviceConfig::on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item)
//{
//    if (item->text() == "")
//    {
//        return;
//    }

//    if (item->column() ==1 || item->column() ==2)
//    {
//        QRegExp rx("^([0-9]|[1-9]\\d|[1-9]\\d{2}|[1-9]\\d{3}"
//                   "|[1-5]\\d{4}|6[0-4]\\d{3}|65[0-4]\\d{2}"
//                   "|655[0-2]\\d|6553[0-5])$");
//        if(!rx.exactMatch(item->text()))
//        {
//            if (isChinese)
//            {
//               AppMessageBox::warning(this,"输入类型错误","输入包含非法字符。",{"确定"});
//            }
//            else
//            {
//               AppMessageBox::warning(this,"Input Type Error","Input words have invalid character.");的范围
//            }
//            item->setText("");
//            return;
//        }
//    }
//    if (item->column() == 5)
//    {

//        QRegExp rx_dec ("1[a-fA-F0-9]{0,7}|[a-fA-F0-9]{0,7}");
//        if(!rx_dec.exactMatch(item->text()))
//        {
//            if (isChinese)
//            {
//                AppMessageBox::warning(this,"输入类型错误","输入字符应该在0-1FFFFFFF之间。",{"确定"});
//            }
//            else
//            {
//                AppMessageBox::warning(this,"Input Type Error","Input words should between 0-1FFFFFFF.");
//            }
//            item->setText("");
//            return;
//        }
//        ui->tblPeriodicMsg->blockSignals(true);
//        QString text = item->text();
//        if (text.mid(0,2) == "0x" || text.mid(0,2) =="0X")
//        {
//            text = text.mid(2,-1);
//        }
//        text = text.toUpper();
//        item->setText("0x"+text);
//        ui->tblPeriodicMsg->resizeRowsToContents();
//        ui->tblPeriodicMsg->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
//    }
//    if (item->column() == 6)
//    {
//        ui->tblPeriodicMsg->resizeRowsToContents();
//        ui->tblPeriodicMsg->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
//        if (item->text() =="")
//        {
//            return;
//        }
//        QRegExp dec("^[0-9A-Fa-f]+$");

//        if(!dec.exactMatch(item->text()))
//        {
//            if (isChinese)
//            {
//               AppMessageBox::warning(this,"输入类型错误","输入包含非法字符。",{"确定"});
//            }
//            else
//            {
//               AppMessageBox::warning(this,"Input Type Error","Input words have invalid character.");
//            }
//            item->setText("");
//            return;
//        }
//        ui->tblPeriodicMsg->blockSignals(true);
//        QString str = item->text();
//        int a = ui->tblPeriodicMsg->currentRow();
//        if (qobject_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(a,3))->currentIndex() ==0)//->children().at(0))->setEnabled(false);)
//        {
//            if (str.size()>16)
//            {
//                if (isChinese)
//                {
//                    AppMessageBox::warning(this,"长度错误","输入数据长度超过8字节，只保留前8字节。",{"确定"});
//                }
//                else
//                {
//                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 8 bytes,the first 8 bytes will be preserved.");
//                }
//                str = str.mid(0,16);
//            }

//        }
//        else
//        {
//            if (str.size()>128)
//            {
//                if (isChinese)
//                {
//                    AppMessageBox::warning(this,"长度错误","输入数据长度超过64字节，只保留前64字节。",{"确定"});
//                }
//                else
//                {
//                    AppMessageBox::warning(this,"Length Error","The data lenght is not valid while exceeding 64 bytes,the first 64 bytes will be preserved.");
//                }

//                str = str.mid(0,128);
//            }
//        }

//        if (str.count()%2 != 0)
//        {
//            str = "0"+str;
//        }

//        int insertCount = (str.count() / 2) + ((str.count() % 2) ? 1 : 0);  // 计算需插入空格的数量
//        for (int i = 1; i < insertCount; i++) {                             // 遍历插入空格
//            str.insert(3 * i - 1, " ");
//        }
//        str = str.toUpper();
//        item->setText(str);
//    }
//    ui->tblPeriodicMsg->blockSignals(false);
//}


//void DeviceConfig::onComboBoxIndexChanged(int index)
//{
//    int a = ui->tblPeriodicMsg->currentRow();
//    if (index == 0)
//    {
//        qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(a,4)->children().at(0))->setEnabled(false);
//    }
//    else
//    {
//        qobject_cast<QCheckBox*>(ui->tblPeriodicMsg->cellWidget(a,4)->children().at(0))->setEnabled(true);
//    }
//}


void DeviceConfig::on_fdBrsEnable1_stateChanged(int state)
{
    if(state)
    {
        //ui->groupBox_2->setEnabled(true);
    }
    else
    {
        //ui->groupBox_2->setEnabled(false);
    }
}

//void DeviceConfig::on_rbCan1StdRateCtv_toggled(bool checked)
//{
//    ui->gpCan1BtConfig->setEnabled(checked);
//    ui->canFreq1->setEnabled(!checked);
//}


//void DeviceConfig::on_rbCan1FDRateCtv_toggled(bool checked)
//{
//    ui->gpCan1FDBtConfig->setEnabled(checked);
//    ui->fdDataFreq1->setEnabled(!checked);
//}

int DeviceConfig::getSampleList(const QString &rChnName,wb_uint64_t rate, bool isDataField)
{
    wb_uint16_t sz=  isDataField?dSamplePoint.size():aSamplePoint.size();
    auto ptr=isDataField?dSamplePoint.data():aSamplePoint.data();

    int ret=wbGetCanSamplePointList(rChnName.toLatin1().data(),rate,ptr,&sz,isDataField);

    if(ret==SUCCESS)
        return sz;
    else
        return 0;
}


//void DeviceConfig::on_btnCan1BtList_clicked()
//{
//    auto rate=ui->cbCan1BtRate->currentData().toULongLong();
//    int ret=getSampleList(rate,false);

//    auto sample=ui->leCan1BtSpt->currentData().toFloat();
//    ui->leCan1BtSpt->clear();

//    for(int i=0;i<ret;i++)
//    {
//        ui->leCan1BtSpt->addItem(QString::number(aSamplePoint[i].sample,'f',2),aSamplePoint[i].sample);
//    }

//    int index=ui->leCan1BtSpt->findData(sample);
//    if(index<0)
//        index=0;
//    ui->leCan1BtSpt->setCurrentIndex(index);

//    ui->leCan1BtPrs->setText(QString::number(aSamplePoint[index].pro_seg,10));
//    ui->leCan1BtPs1->setText(QString::number(aSamplePoint[index].phase_seg1,10));
//    ui->leCan1BtPs2->setText(QString::number(aSamplePoint[index].phase_seg2,10));
//    ui->leCan1BtSjw->setText(QString::number(aSamplePoint[index].rJumpwidth,10));
//    ui->leCan1BtBrp->setText(QString::number(aSamplePoint[index].preDivider,10));
//}


//void DeviceConfig::on_btnCan1FDBtList_clicked()
//{
//    auto rate=ui->cbCan1FDBtRate->currentData().toULongLong();
//    int ret=getSampleList(rate,true);

//    auto sample=ui->leCan1FDBtSpt->currentData().toFloat();
//    ui->leCan1FDBtSpt->clear();

//    for(int i=0;i<ret;i++)
//    {
//        ui->leCan1FDBtSpt->addItem(QString::number(dSamplePoint[i].sample,'f',2),dSamplePoint[i].sample);
//    }

//    int index=ui->leCan1FDBtSpt->findData(sample);
//    if(index<0)
//        index=0;
//    ui->leCan1FDBtSpt->setCurrentIndex(index);

//    ui->leCan1FDBtPrs->setText(QString::number(dSamplePoint[index].pro_seg,10));
//    ui->leCan1FDBtPs1->setText(QString::number(dSamplePoint[index].phase_seg1,10));
//    ui->leCan1FDBtPs2->setText(QString::number(dSamplePoint[index].phase_seg2,10));
//    ui->leCan1FDBtSjw->setText(QString::number(dSamplePoint[index].rJumpwidth,10));
//    ui->leCan1FDBtBrp->setText(QString::number(dSamplePoint[index].preDivider,10));
//}

void DeviceConfig::initChannelModule()
{
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&DeviceConfig::onCanNumChange);
    connect(&obj,&ProjectObject::linNumChange,this,&DeviceConfig::onLinNumChange);
    connect(&obj,&ProjectObject::fxrNumChange,this,&DeviceConfig::onFxrNumChange);

    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
    onLinNumChange(obj.getChannelNum(Channel::LinChannel));
    onFxrNumChange(obj.getChannelNum(Channel::FxrChannel));
}

void DeviceConfig::setRowItemCount(QTreeWidgetItem *item,int count, const QString &prefix)
{
    int row = item->childCount();
    if(count >= row)
    {
        for(int i =row;i<count;++i)
        {
            QString itemname = QString("%1-%2").arg(prefix).arg(i+1);
            new QTreeWidgetItem(item,QStringList()<<itemname);
        }
    }
    else
    {
        while((row = item->childCount()) != count)
        {
            QTreeWidgetItem *childitem = item->takeChild(row-1);
            item->removeChild(childitem);
            delete  childitem;
        }
    }
    ui->treeWidget->expandAll();
}

void DeviceConfig::queryParentItemData(int pageIdx)
{
    switch (pageIdx)
    {
        case kDeviceInfo:
            queryDeviceInfo();
            break;
        case kIpSettings:
            queryIpSetting();
            break;
        case kCyclicMessage:
            queryCyclicMesssage();
            break;
        case kManagement:
            //queryManagement(); 该页面没有数据不需要请求
            break;
        default:
            Q_ASSERT(false);
            break;
    }
    ui->stackedWidget->setCurrentIndex(pageIdx);
}

void DeviceConfig::queryChildItemData(int pageIdx, int chnIdx)
{
    switch (pageIdx)
    {
        case kCanSettings:
            queryCanSettings(chnIdx);
            break;
        case kLinSettings:
            queryLinSettings(chnIdx);
            break;
        case kFxrSettings:
            queryFxrSettings(chnIdx);
            break;
        default:
            Q_ASSERT(false);
            break;
    }
    ui->stackedWidget->setCurrentIndex(pageIdx);
}

void DeviceConfig::queryDeviceInfo()
{
    char chnNameList[1024] = {0};
    int ret = wbGetDevNames(chnNameList,sizeof(chnNameList));
    qDebug() << __LINE__ << ret;

    const QString lastDevName = ui->availableDevice->currentText();
    ui->availableDevice->clear();
    ui->availableDevice->addItems(QString(chnNameList).split(","));
    ui->availableDevice->setCurrentText(lastDevName);
}

void DeviceConfig::queryIpSetting()
{
    ui->gpEthIPSettings->setEnabled(false);
    QString curDevName = ui->availableDevice->currentText();
    if (curDevName.isEmpty()) return;

    wb_uint32_t ip = 0;
    wb_uint32_t mask = 0;
    wb_uint32_t gatework = 0;
    int ret = 0;
    ret = wbGetIpSettings((char *)curDevName.toUtf8().constData(),&ip,&mask,&gatework);
    if(ret != SUCCESS) { qDebug() << __LINE__ << ret; return;}
    ui->le_ipSeg3->setText(QString::number((ip & 0xff000000) >> 24));
    ui->le_ipSeg2->setText(QString::number((ip & 0x00ff0000) >> 16));
    ui->le_ipSeg1->setText(QString::number((ip & 0x0000ff00) >> 8));
    ui->le_ipSeg0->setText(QString::number((ip & 0x000000ff)));

    ui->le_subMaskSeg3->setText(QString::number((mask & 0xff000000) >> 24));
    ui->le_subMaskSeg2->setText(QString::number((mask & 0x00ff0000) >> 16));
    ui->le_subMaskSeg1->setText(QString::number((mask & 0x0000ff00) >> 8));
    ui->le_subMaskSeg0->setText(QString::number((mask & 0x000000ff)));

    ui->le_defGateSeg3->setText(QString::number((gatework & 0xff000000) >> 24));
    ui->le_defGateSeg2->setText(QString::number((gatework & 0x00ff0000) >> 16));
    ui->le_defGateSeg1->setText(QString::number((gatework & 0x0000ff00) >> 8));
    ui->le_defGateSeg0->setText(QString::number((gatework & 0x000000ff)));

    unsigned short port = 0;
    ret = wbGetUdpPort((const wb_int8_t *)curDevName.toUtf8().constData(),&port);
    if(ret != SUCCESS) { qDebug() << __LINE__ << ret; return;}
    ui->le_port->setText(QString::number(port));

    ui->gpEthIPSettings->setEnabled(true);
}

void DeviceConfig::configureIpSetting()
{
    if(!ui->gpEthIPSettings->isEnabled()) return;
    const QString devName = ui->availableDevice->currentText();
    if(devName.isEmpty()) return;

    int ip3 = ui->le_ipSeg3->text().toInt();
    int ip2 = ui->le_ipSeg2->text().toInt();
    int ip1 = ui->le_ipSeg1->text().toInt();
    int ip0 = ui->le_ipSeg0->text().toInt();
    quint32 ip = ((ip3 << 24) + (ip2 << 16) + (ip1 << 8) + ip0);

    int mask3 = ui->le_subMaskSeg3->text().toInt();
    int mask2 = ui->le_subMaskSeg2->text().toInt();
    int mask1 = ui->le_subMaskSeg1->text().toInt();
    int mask0 = ui->le_subMaskSeg0->text().toInt();
    quint32 mask = ((mask3 << 24) + (mask2 << 16) + (mask1 << 8) + mask0);

    int gateway3 = ui->le_defGateSeg3->text().toInt();
    int gateway2 = ui->le_defGateSeg2->text().toInt();
    int gateway1 = ui->le_defGateSeg1->text().toInt();
    int gateway0 = ui->le_defGateSeg0->text().toInt();
    quint32 gateway = ((gateway3 << 24) + (gateway2 << 16) + (gateway1 << 8) + gateway0);

    int ret = 0;
    ret = wbSetIpAddress(devName.toLatin1().data(),
                         ip,
                         mask,
                         gateway);
    qDebug() << "setIp:" << ret;
    quint16 port = ui->le_port->text().toUShort();
    ret = wbSetUdpPort(devName.toLatin1().data(),
                       port);
    qDebug() << "setPort:" << ret;
}

void DeviceConfig::initIpPage()
{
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

void DeviceConfig::queryCyclicMesssage()
{
    resetCycMsgPage();
    ui->tblPeriodicMsg->setEnabled(false);
    const QString vChnName = ui->cycChnNameCb->currentText();
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    for(int i =0;i<PERIOD_MSG_NUM;++i)
    {
        quint8 enable = 0;
        quint16 cycle = 0;
        quint16 delay = 0;
        RxDataMessage rxMsg;
        memset(&rxMsg,0,sizeof(rxMsg));
        int ret = wbGetCycleMsgInHw(rChnName.toLatin1().data(),
                                    i,
                                    &enable,
                                    &cycle,
                                    &delay,
                                    &rxMsg);
        qDebug() << __LINE__ << ret;
        if(ret != SUCCESS) continue;

        //填充每一列
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,0))->setChecked(enable);
        ui->tblPeriodicMsg->item(i,1)->setText(QString::number(delay));
        ui->tblPeriodicMsg->item(i,2)->setText(QString::number(cycle));
        ui->tblPeriodicMsg->item(i,6)->setText(QByteArray((char*)rxMsg.data,rxMsg.dataLeng).toHex());
        Channel::ChannelType type = Channel::getTypeByStr(vChnName);
        if(type == Channel::CanChannel)
        {
            bool isFd = rxMsg.option.CanOption.option & 0x80;
            bool isBrs = rxMsg.option.CanOption.option & 0x40;
            quint32 id = rxMsg.m_Id.canId;
            static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3))->setCurrentIndex(isFd?1:0);
            getPackageCb(ui->tblPeriodicMsg->cellWidget(i,4))->setChecked(isBrs);
            ui->tblPeriodicMsg->item(i,5)->setText(Utils::Base::formatHexNum(id));
        }
        else if(type == Channel::LinChannel)
        {
            getPackageCb(ui->tblPeriodicMsg->cellWidget(i,4))->setChecked(false);
            ui->tblPeriodicMsg->item(i,5)->setText(Utils::Base::formatHexNum(rxMsg.m_Id.linId.linId));
        }
    }
    ui->tblPeriodicMsg->setEnabled(true);
}

void DeviceConfig::configureCyclicMessage()
{
    if(!ui->tblPeriodicMsg->isEnabled()) return;
    const QString vChnName = ui->cycChnNameCb->currentText();
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    int ret = 0;
    for(int i =0;i<PERIOD_MSG_NUM;++i)
    {
        QString idStr = ui->tblPeriodicMsg->item(i,5)->text();
        if(idStr.isEmpty())
        {
            ret = wbDelCycleMsgInHw(rChnName.toLatin1().data(),i);
            qDebug() << ret;
            continue;
        }

        quint8 enable = getPackageCb(ui->tblPeriodicMsg->cellWidget(i,0))->isChecked();
        quint16 delay = ui->tblPeriodicMsg->item(i,1)->text().toUShort();
        quint16 cycle = ui->tblPeriodicMsg->item(i,2)->text().toUShort();
        TxDataMessage txMsg;
        memset(&txMsg,0,sizeof(txMsg));
        Channel::ChannelType type = Channel::getTypeByStr(vChnName);
        if(type == Channel::CanChannel)
        {
            int idx = static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3))->currentIndex();
            if(idx==1) txMsg.option.CanOption.option |= 0x80;
            if(getPackageCb(ui->tblPeriodicMsg->cellWidget(i,4))->isChecked()) txMsg.option.CanOption.option |= 0x40;
            txMsg.m_Id.canId = ui->tblPeriodicMsg->item(i,5)->text().toUInt(nullptr,16);
        }
        else if(type == Channel::LinChannel)
        {
            txMsg.m_Id.linId.linId = ui->tblPeriodicMsg->item(i,5)->text().toUInt(nullptr,16);
        }
        QString dataStr = ui->tblPeriodicMsg->item(i,6)->text();
        dataStr.remove(' ');
        QByteArray dataBa = QByteArray::fromHex(dataStr.toUtf8());
        txMsg.dataLen = dataBa.size();
        txMsg.data = (quint8*)dataBa.data();

        ret = wbSetCycleMsgInHw(rChnName.toLatin1().data(),
                                i,
                                cycle,
                                delay,
                                &txMsg);
        qDebug() << __LINE__ << ret;
        ret = wbEnableCycleMsgInHw(rChnName.toLatin1().data(),
                                   i,
                                   enable);
        qDebug() << __LINE__ << ret;
    }
}

void DeviceConfig::initCycMsgPage()
{
    ui->tblPeriodicMsg->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                      "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tblPeriodicMsg->setRowCount(PERIOD_MSG_NUM);
    QVector<int> widths = {
        56,56,56,100,50,70
    };
    for(int i =0;i<widths.size();++i)
    {
        ui->tblPeriodicMsg->setColumnWidth(i,widths[i]);
    }

    for(int i =0;i<PERIOD_MSG_NUM;++i)
    {
        QCheckBox *enableCb = new QCheckBox;
        QTableWidgetItem *delayItem = new QTableWidgetItem;
        delayItem->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem *periodItem = new QTableWidgetItem;
        periodItem->setTextAlignment(Qt::AlignCenter);
        QComboBox *typeCb = new QComboBox;
        QCheckBox *brsCb = new QCheckBox;
        QTableWidgetItem *idItem = new QTableWidgetItem;
        idItem->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem *dataItem = new QTableWidgetItem;

        ui->tblPeriodicMsg->setCellWidget(i,0,packageCb(enableCb));
        ui->tblPeriodicMsg->setItem(i,1,delayItem);
        ui->tblPeriodicMsg->setItem(i,2,periodItem);
        ui->tblPeriodicMsg->setCellWidget(i,3,typeCb);
        ui->tblPeriodicMsg->setCellWidget(i,4,packageCb(brsCb));
        ui->tblPeriodicMsg->setItem(i,5,idItem);
        ui->tblPeriodicMsg->setItem(i,6,dataItem);
    }
}

void DeviceConfig::resetCycMsgPage()
{
    for(int i=0;i<ui->tblPeriodicMsg->rowCount();++i)
    {
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,0))->setChecked(false);
        ui->tblPeriodicMsg->item(i,1)->setText("");
        ui->tblPeriodicMsg->item(i,2)->setText("");
        static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3))->setCurrentIndex(0);
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,4))->setChecked(false);
        ui->tblPeriodicMsg->item(i,5)->setText("");
        ui->tblPeriodicMsg->item(i,6)->setText("");
    }
}

void DeviceConfig::setCycChnNameCb()
{
    const QString oldText = ui->cycChnNameCb->currentText();
    const int canNum = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::CanChannel);
    const int linNum = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::LinChannel);
    QStringList itemList;
    for(int i =0;i<canNum;++i) itemList << QString("CAN-%1").arg(i+1);
    for(int i =0;i<linNum;++i) itemList << QString("LIN-%1").arg(i+1);
    ui->cycChnNameCb->clear();
    ui->cycChnNameCb->addItems(itemList);
    ui->cycChnNameCb->setCurrentText(oldText);
}

void DeviceConfig::queryCanSettings(int chnIdx)
{
    ui->canGroupBox->setEnabled(false);
    const QString vChnName = QString("CAN-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    ui->canGroupBox->setTitle(vChnName);
    if(rChnName.isEmpty()) return;
    ui->canGroupBox->setEnabled(true);

    int ret = 0;
    //1.获取终端电阻是否enable
    {
        quint8 enable = 0;
        ret = wbGetCanResistorState(rChnName.toLatin1().data(),
                                    &enable);
        qDebug() << __LINE__ << ret;
        ui->terminalresistance->setChecked(enable);
    }
    //2.获取传输模式Turbo或FIFO
    {
        quint8 mode = 0;
        ret = wbGetCanTxQueueType(rChnName.toLatin1().data(),
                                  &mode);
        qDebug() << __LINE__ << ret;
        QRadioButton *rb = mode ? ui->rbCan1FIFOMode : ui->rbCan1TurBoMode;
        rb->setChecked(true);
    }
    //3.获取CAN STD的波特率和采样点参数
    {
        quint8 option = 0;
        SamplePoint sample;
        memset(&sample,0,sizeof(sample));
        ret = wbGetCanSamplePoint(rChnName.toLatin1().data(),
                            &option,
                            &sample,
                            0);
        qDebug() << __LINE__ << ret;
        if(option)
        {
            ui->rbCan1StdRateCtv->click();
        }
        else
        {
            ui->rbCan1StdRatePdv->click();
            ui->canFreq1->setCurrentIndex(ui->canFreq1->findData(sample.baudrate));
        }

        ui->cbCan1BtRate->setCurrentIndex(ui->cbCan1BtRate->findData(sample.baudrate));
        int num=getSampleList(rChnName,sample.baudrate,false);
        if(num)
        {
            ui->leCan1BtSpt->clear();
            for(int i=0;i<num;i++){
                ui->leCan1BtSpt->addItem(QString::number(aSamplePoint[i].sample,'f',2),aSamplePoint[i].sample);
            }
            ui->leCan1BtSpt->setCurrentIndex(ui->leCan1BtSpt->findData(sample.sample));
        }
        ui->leCan1BtPrs->setText(QString::number(sample.pro_seg));
        ui->leCan1BtPs1->setText(QString::number(sample.phase_seg1));
        ui->leCan1BtPs2->setText(QString::number(sample.phase_seg2));
        ui->leCan1BtSjw->setText(QString::number(sample.rJumpwidth));
        ui->leCan1BtBrp->setText(QString::number(sample.preDivider));
    }
    //4.获取fd和brs是否使能
    {
        quint8 fdEnable = 0;
        quint8 brsEnable = 0;
        ret = wbGetCanfdOption(rChnName.toLatin1().data(),
                               &fdEnable,
                               &brsEnable);
        qDebug() << __LINE__ << ret;
        ui->gpFdEnable->setChecked(fdEnable);
        ui->fdBrsEnable1->setChecked(brsEnable);
    }
    //5.获取CAN FD的波特率和采样点参数
    if(ui->gpFdEnable->isChecked())
    {
        quint8 option = 0;
        SamplePoint sample;
        memset(&sample,0,sizeof(sample));
        ret = wbGetCanSamplePoint(rChnName.toLatin1().data(),
                                  &option,
                                  &sample,
                                  1);
        qDebug() << __LINE__ << ret;
        if(option)
        {
            ui->rbCan1FDRateCtv->click();
        }
        else
        {
            ui->rbCan1FDRatePdv->click();
            ui->fdDataFreq1->setCurrentIndex(ui->fdDataFreq1->findData(sample.baudrate));
        }

        ui->cbCan1FDBtRate->setCurrentIndex(ui->cbCan1FDBtRate->findData(sample.baudrate));
        int num=getSampleList(rChnName,sample.baudrate,true);
        if(num)
        {
            ui->leCan1FDBtSpt->clear();
            for(int i=0;i<num;i++){
                ui->leCan1FDBtSpt->addItem(QString::number(dSamplePoint[i].sample,'f',2),dSamplePoint[i].sample);
            }
            ui->leCan1FDBtSpt->setCurrentIndex(ui->leCan1FDBtSpt->findData(sample.sample));
        }
        ui->leCan1FDBtPrs->setText(QString::number(sample.pro_seg));
        ui->leCan1FDBtPs1->setText(QString::number(sample.phase_seg1));
        ui->leCan1FDBtPs2->setText(QString::number(sample.phase_seg2));
        ui->leCan1FDBtSjw->setText(QString::number(sample.rJumpwidth));
        ui->leCan1FDBtBrp->setText(QString::number(sample.preDivider));
    }
}

void DeviceConfig::configureCanSettings()
{
    if(!ui->canGroupBox->isEnabled()) return;
    const QString vChnName = ui->canGroupBox->title();
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    int ret = 0;
    //1.设置终端电阻
    {
        quint8 enable = ui->terminalresistance->isChecked();
        ret = wbEnableCanResistor(rChnName.toLatin1().data(),enable);
        qDebug() << __LINE__ << ret;
    }
    //2.设置传输模式
    {
        quint8 mode = ui->rbCan1TurBoMode->isChecked() ? 0 : 1;
        ret = wbSetCanTxQueueType(rChnName.toLatin1().data(),mode);
        qDebug() << __LINE__ << ret;
    }
    //3.设置CAN STD的波特率和采样点参数
    {
        if(ui->rbCan1StdRatePdv->isChecked()) //pre-define
        {
            quint64 baudrate = ui->canFreq1->currentData().toULongLong();
            ret = wbSetCanBaudrate(rChnName.toLatin1().data(),baudrate);
            qDebug() << __LINE__ << ret;
        }
        else
        {
            SamplePoint sample;
            memset(&sample,0,sizeof(sample));
            sample.baudrate = ui->cbCan1BtRate->currentData().toLongLong();
            sample.sample = ui->leCan1BtSpt->currentData().toFloat();
            sample.pro_seg = ui->leCan1BtPrs->text().toUInt();
            sample.phase_seg1 = ui->leCan1BtPs1->text().toUInt();
            sample.phase_seg2 = ui->leCan1BtPs2->text().toUInt();
            sample.preDivider = ui->leCan1BtBrp->text().toUInt();
            sample.rJumpwidth = ui->leCan1BtSjw->text().toUInt();
            ret = wbSetCanSamplePoint(rChnName.toLatin1().data(),
                                      &sample,
                                      1,
                                      0);
            qDebug() << __LINE__ << ret;
        }
    }
    //4.设置fd和brs的enable
    {
        quint8 fdEnable = ui->gpFdEnable->isChecked();
        quint8 brsEnable = ui->fdBrsEnable1->isChecked();
        ret = wbSetCanfdOption(rChnName.toLatin1().data(),fdEnable,brsEnable);
        qDebug() << __LINE__ << ret;
    }
    //5.设置CAN FD的波特率和采样点参数
    if(ui->gpFdEnable->isChecked())
    {
        if(ui->rbCan1FDRatePdv->isChecked()) //pre-define
        {
            quint64 baudrate = ui->fdDataFreq1->currentData().toULongLong();
            ret = wbSetCanDataBaudrate(rChnName.toLatin1().data(),
                                       baudrate);
            qDebug() << __LINE__ << ret;
        }
        else
        {
            SamplePoint sample;
            memset(&sample,0,sizeof(sample));
            sample.baudrate = ui->cbCan1FDBtRate->currentData().toULongLong();
            sample.sample = ui->leCan1FDBtSpt->currentData().toFloat();
            sample.pro_seg = ui->leCan1FDBtPrs->text().toUInt();
            sample.phase_seg1 = ui->leCan1FDBtPs1->text().toUInt();
            sample.phase_seg2 = ui->leCan1FDBtPs2->text().toUInt();
            sample.preDivider = ui->leCan1FDBtBrp->text().toUInt();
            sample.rJumpwidth = ui->leCan1FDBtSjw->text().toUInt();
            ret = wbSetCanSamplePoint(rChnName.toLatin1().data(),
                                      &sample,
                                      1,
                                      1);
            qDebug() << __LINE__ << ret;
        }
    }
}

void DeviceConfig::initCanPage()
{
    QList<QPair<QString,CanBaudrate>> listStrRate;
    listStrRate << qMakePair(QString("100K"),BAUDRATE_100000)
                << qMakePair(QString("125K"),BAUDRATE_125000)
                << qMakePair(QString("160K"),BAUDRATE_160000)
                << qMakePair(QString("200K"),BAUDRATE_200000)
                << qMakePair(QString("250K"),BAUDRATE_250000)
                << qMakePair(QString("400K"),BAUDRATE_400000)
                << qMakePair(QString("500K"),BAUDRATE_500000)
                << qMakePair(QString("800K"),BAUDRATE_800000)
                << qMakePair(QString("1M"),BAUDRATE_1000000);
    for(auto& pair:listStrRate)
    {
        ui->cbCan1BtRate->addItem(pair.first,pair.second);
        ui->canFreq1->addItem(pair.first,pair.second);
    }

    listStrRate << qMakePair(QString("1.25M"),BAUDRATE_1250000)
                << qMakePair(QString("1.6M"),BAUDRATE_1600000)
                << qMakePair(QString("2M"),BAUDRATE_2000000)
                << qMakePair(QString("2.5M"),BAUDRATE_2500000)
                << qMakePair(QString("4M"),BAUDRATE_4000000)
                << qMakePair(QString("5M"),BAUDRATE_5000000);
    for (auto& pair : listStrRate)
    {
        ui->fdDataFreq1->addItem(pair.first,pair.second);
        ui->cbCan1FDBtRate->addItem(pair.first,pair.second);
    }

    QButtonGroup *stdBtnGroup = new QButtonGroup(this);
    stdBtnGroup->addButton(ui->rbCan1StdRatePdv, RATE_BY_PREDEFINED);
    stdBtnGroup->addButton(ui->rbCan1StdRateCtv, RATE_BY_CUSTOMIZED);
    connect(stdBtnGroup,QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),[&](QAbstractButton *btn){
        bool enable = (ui->rbCan1StdRateCtv == btn);
        ui->canFreq1->setEnabled(!enable);
        ui->gpCan1BtConfig->setEnabled(enable);
    });
    ui->rbCan1StdRatePdv->click();

    QButtonGroup *fdBtnGroup = new QButtonGroup(this);
    fdBtnGroup->addButton(ui->rbCan1FDRatePdv, RATE_BY_PREDEFINED);
    fdBtnGroup->addButton(ui->rbCan1FDRateCtv, RATE_BY_CUSTOMIZED);
    connect(fdBtnGroup,QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),[&](QAbstractButton *btn){
        bool enable = (ui->rbCan1FDRateCtv == btn);
        ui->fdDataFreq1->setEnabled(!enable);
        ui->gpCan1FDBtConfig->setEnabled(enable);
    });
    ui->rbCan1FDRatePdv->click();
}

void DeviceConfig::queryLinSettings(int chnIdx)
{
    ui->linGroupBox->setEnabled(false);
    const QString vChnName = QString("LIN-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    ui->linGroupBox->setTitle(vChnName);
    if(rChnName.isEmpty()) return;
    ui->linGroupBox->setEnabled(true);

    int ret = 0;
    //1.获取lin版本
    {
        quint8 version = 0;
        ret = wbGetLinVersion(rChnName.toLatin1().data(),&version);
        qDebug() << __LINE__ << ret;
        ui->linVersion1->setCurrentIndex(static_cast<int>(version));
    }
    //2.获取波特率
    {
        quint16 rate = 0;
        ret = wbGetLinBaudrate(rChnName.toLatin1().data(),&rate);
        qDebug() << __LINE__ << ret;
        ui->linSpeed1->setText(QString::number(rate));
    }
    //3.获取slave的配置
    {
        quint8 ids[LIN_SST_NUM] = {0};
        quint8 idNum = LIN_SST_NUM;
        ret = wbGetSlaveIds(rChnName.toLatin1().data(),
                            ids,
                            &idNum,
                            1);
        qDebug() << __LINE__ << ret;
        for(int i =0;i<idNum;++i)
        {
            quint8 id = ids[i];
            quint8 enable = 0;
            quint8 autoChecksum = 0;
            quint8 data[16] = {0};
            quint8 dataLen = 16;
            ret = wbGetSlaveDataById(rChnName.toLatin1().data(),
                                     id,
                                     &enable,
                                     &autoChecksum,
                                     data,
                                     &dataLen,
                                     1);
            qDebug() << __LINE__ << ret;
            getPackageCb(ui->tblLIN1SST->cellWidget(i,0))->setChecked(enable);
            ui->tblLIN1SST->item(i,1)->setText(QString::number(id,16));
            getPackageCb(ui->tblLIN1SST->cellWidget(i,2))->setChecked(autoChecksum);
            ui->tblLIN1SST->item(i,3)->setText(QByteArray((char*)data,dataLen).toHex());
        }
    }
}

void DeviceConfig::configureLinSettings()
{
    if(!ui->linGroupBox->isEnabled()) return;
    const QString vChnName = ui->linGroupBox->title();
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    int ret = 0;
    //1.设置lin版本
    {
        quint8 version = ui->linVersion1->currentIndex();
        ret = wbSetLinVersion(rChnName.toLatin1().data(),version);
        qDebug() << __LINE__ << ret;
    }
    //2.设置波特率
    {
        quint16 rate = 0;
        ret = wbSetLinBaudrate(rChnName.toLatin1().data(),rate);
        qDebug() << __LINE__ << ret;
    }
    //3.设置slave的配置
    {
        ret = wbClearLinSlaveData(rChnName.toLatin1().data(),0xff,1);
        qDebug() << __LINE__ <<ret;
        for(int i =0;i<LIN_SST_NUM;++i)
        {
            //需要修改，全行都不能为空
            QString idStr = ui->tblLIN1SST->item(i,1)->text();
            if(idStr.isEmpty()) continue;

            QString dataStr = ui->tblLIN1SST->item(i,3)->text();
            dataStr.remove(' ');
            QByteArray dataBa = QByteArray::fromHex(dataStr.toUtf8());

            quint8 id = ui->tblLIN1SST->item(i,1)->text().toUInt(nullptr,16);
            quint8 dataLen = dataBa.size();
            quint8 autoCheckSum = getPackageCb(ui->tblLIN1SST->cellWidget(i,2))->isChecked();
            quint8 enable = getPackageCb(ui->tblLIN1SST->cellWidget(i,0))->isChecked();

            ret = wbSetLinSlaveData(rChnName.toLatin1().data(),
                                    id,
                                    (quint8*)dataBa.data(),
                                    dataLen,
                                    autoCheckSum,
                                    1);
            qDebug() << __LINE__ << ret;

            ret = wbEnableLinSlaveData(rChnName.toLatin1().data(),
                                       id,
                                       enable,
                                       1);
            qDebug() << __LINE__ << ret;
        }
    }
}

void DeviceConfig::initLinPage()
{
    ui->tblLIN1SST->setRowCount(LIN_SST_NUM);
    QVector<int> widths = { 56,56,80 };
    for(int i =0;i<widths.size();++i)
    {
        ui->tblLIN1SST->setColumnWidth(i,widths[i]);
    }
    ui->tblLIN1SST->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                  "QTableCornerButton::section{background:#C6C6C6;}");

    for(int i =0;i<LIN_SST_NUM;++i)
    {
        QCheckBox *enableCb = new QCheckBox;
        QTableWidgetItem *idItem = new QTableWidgetItem;
        idItem->setTextAlignment(Qt::AlignCenter);
        QCheckBox *checksumCb = new QCheckBox;
        QTableWidgetItem *dataItem = new QTableWidgetItem;

        ui->tblLIN1SST->setCellWidget(i,0,packageCb(enableCb));
        ui->tblLIN1SST->setItem(i,1,idItem);
        ui->tblLIN1SST->setCellWidget(i,2,packageCb(checksumCb));
        ui->tblLIN1SST->setItem(i,3,dataItem);
    }
}

void DeviceConfig::queryFxrSettings(int chnIdx)
{
    //init
    ui->fxrGroupBox->setTitle(QString("FlexRay-%1").arg(chnIdx));
    ui->fxrGroupBox->setEnabled(false);
    ui->cbFR1DbName->clear();
    ui->cbFR1Controller->clear();

    const QString vChnName = ui->fxrGroupBox->title();
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    //加载下位机49个参数
    auto parameterVec = queryFxrCfHelper(rChnName);
    if(parameterVec.size() == 49)
    {
        for(int i =0;i<parameterVec.size();++i)
        {
            ui->tblFR1Protocol->item(i,1)->setText(parameterVec[i]);
        }
    }

    //加载ComboBox(Database和Controll)
    auto *fxrFile = AppSingleton<DataBaseManager>::instance().getFibexHandle(vChnName);
    if(fxrFile)
    {
        ui->ckIsFR1DbUsed->setEnabled(true);
        auto *fxrCluster = fxrFile->fibex()->getFirstCluster();
        if(fxrCluster)
        {
            ui->cbFR1DbName->addItem(fxrCluster->name());
            auto *fxrChannel = fxrFile->fibex()->getChannelByName();
            if(fxrChannel)
            {
                for(auto *ecu : fxrChannel->m_ecus)
                {
                    ui->cbFR1Controller->addItem(ecu->name());
                }
                //此处还需要设置下标，值由下位机提供
                //ui->cbFR1Controller->setCurrentIndex();
            }

            //加载数据库49个参数
            parameterVec = queryFxrDbHelper(fxrCluster,vChnName);
            for(int i =0;i<parameterVec.size();++i)
            {
                ui->tblFR1Protocol->item(i,2)->setText(parameterVec[i]);
            }
        }
    }
    else
    {
        ui->ckIsFR1DbUsed->setEnabled(false);
    }

    ui->fxrGroupBox->setEnabled(true);
}

void DeviceConfig::configureFxrSettings()
{
}

void DeviceConfig::initFxrPage()
{
    QVector<int> colWidths = {180,70,70,125};
    for(int i =0;i<colWidths.size();++i)
    {
        ui->tblFR1Protocol->setColumnWidth(i,colWidths[i]);
    }
    ui->tblFR1Protocol->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                      "QTableCornerButton::section{background:#C6C6C6;}");

    const int rowCount = g_frClusterItemInfos.size();
    const int colCount = 5;
    ui->tblFR1Protocol->setRowCount(rowCount);
    ui->tblFR1Protocol->setColumnCount(colCount);

    for(int i =0;i<rowCount;++i)
    {
        //parameter,custom,database,unit,description
        QStringList list;
        list << g_frClusterItemInfos[i].name << "0" << "" << g_frClusterItemInfos[i].unit << g_frClusterItemInfos[i].description;

        for(int j=0;j<colCount;++j)
        {
            auto item = new QTableWidgetItem(list[j]);
            item->setFlags(item->flags() & (~Qt::ItemIsEditable));
            ui->tblFR1Protocol->setItem(i,j,item);
        }
    }
}

//用于请求下位机配置的49个参数
QVector<QString> DeviceConfig::queryFxrCfHelper(const QString &rChnName)
{
    QVector<QString> parameterVec;
    quint8 cmd1[2] = {0x03,0x00};
    quint8 cmd2[2] = {0x03,0x01};
    quint8 response[1024] = {0};
    quint16 responseLen = 1024;
    int ret = 0;
    //两次分别返回长度：33和41,两次的参数分别24，25
    ret = wbSendChnSetCmdWaitResponse(rChnName.toLatin1().data(),
                                      cmd1,
                                      sizeof(cmd1),
                                      response,
                                      &responseLen,
                                      1000);
    if(ret != SUCCESS) qDebug() << __LINE__ << ret << "," << responseLen;
    if(responseLen!=33) {qDebug() << __FILE__ << __LINE__; return parameterVec;}
    QMap<int,int> map1 {{7,2},{13,2},{23,2},{25,2},{27,2},{29,2}};
    for(int i =1;i<33-2;)//1 byte category + 30 bytes data + 2 bytes reserved
    {
        if(map1.contains(i))
        {
            int len = map1[i];
            QByteArray ba((char*)response,len);
            parameterVec.push_back(QString::number(Utils::Base::byteArray2Ux(ba,len)));
            i+=len;
        }
        else
        {
            parameterVec.push_back(QString::number(response[i]));
            ++i;
        }
    }

    responseLen = 1024;
    ret = wbSendChnSetCmdWaitResponse(rChnName.toLatin1().data(),
                                      cmd2,
                                      sizeof(cmd2),
                                      response,
                                      &responseLen,
                                      1000);
    if(ret != SUCCESS) qDebug() << __LINE__ << ret << "," << responseLen;
    if(responseLen!=41) {qDebug() << __FILE__ << __LINE__; return parameterVec;}
    QMap<int,int> map2 {{3,2},{9,4},{15,2},{19,2},{25,4},{29,2},{31,2}};
    for(int i =1;i<41-4;) //1 byte category + 36 bytes data + 4 bytes reserved
    {
        if(map2.contains(i))
        {
            int len = map2[i];
            QByteArray ba((char*)response,len);
            parameterVec.push_back(QString::number(Utils::Base::byteArray2Ux(ba,len)));
            i+=len;
        }
        else
        {
            parameterVec.push_back(QString::number(response[i]));
            ++i;
        }
    }
    return parameterVec;
}

//用于请求数据库的49个参数
QVector<QString> DeviceConfig::queryFxrDbHelper(const ASAM::FIBEX::FBCluster *cluster,const QString &vChnName)
{
    QVector<QString> parameterVec(49);
    if(!cluster || !cluster->m_frCluster) return parameterVec;

    const ASAM::FIBEX::FRClusterType *type = cluster->m_frCluster;
    ASAM::FIBEX::FRWakeUp *wu = type->m_wakeUp;
    parameterVec[0] = QString::number(type->m_coldStartAttempts);
    parameterVec[1] = QString::number(type->m_actionPointOffset);
    parameterVec[2] = QString::number(type->m_casRxLowMax);
    parameterVec[3] = QString::number(type->m_dynamicSlotIdlePhase);
    parameterVec[4] = QString::number(type->m_miniSlot);
    parameterVec[5] = QString::number(type->m_minislotActionPointOffset);
    parameterVec[6] = QString::number(type->m_staticSlot);
    parameterVec[7] = QString::number(type->m_symbolWindow);
    parameterVec[8] = QString::number(type->m_TSSTransmitter);
    if(wu) parameterVec[9] = QString::number(wu->m_wakeUpSymbolRxIdle);
    if(wu) parameterVec[10] = QString::number(wu->m_wakeUpSymbolRxLow);
    if(wu) parameterVec[11] = QString::number(wu->m_wakeUpSymbolRxWindow);
    if(wu && wu->m_wakeUpSymbolTxIdle) parameterVec[12] = QString::number(*wu->m_wakeUpSymbolTxIdle);
    if(wu && wu->m_wakeUpSymbolTxLow) parameterVec[13] = QString::number(*wu->m_wakeUpSymbolTxLow);
    parameterVec[14] = QString::number(type->m_listenNoise);
    parameterVec[15] = QString::number(type->m_macroPerCycle);
    parameterVec[16] = QString::number(type->m_maxWithoutClockCorrectionFatal);
    parameterVec[17] = QString::number(type->m_maxWithoutClockCorrectionPassive);
    parameterVec[18] = QString::number(type->m_numberOfMinislots);
    parameterVec[19] = QString::number(type->m_numberOfStaticSlots);
    parameterVec[20] = QString::number(type->m_offsetCorrectionStart);
    parameterVec[21] = QString::number(type->m_payloadLengthStatic);
    parameterVec[22] = QString::number(type->m_syncNodeMax);
    parameterVec[23] = QString::number(type->m_networkManagementVectorLength);

    //parameterVec[24] =
    return parameterVec;
}

void DeviceConfig::onCanNumChange(int num)
{
    setRowItemCount(ui->treeWidget->topLevelItem(kCanSettings),num,"CAN");
    setCycChnNameCb();
}

void DeviceConfig::onLinNumChange(int num)
{
    setRowItemCount(ui->treeWidget->topLevelItem(kLinSettings),num,"LIN");
    setCycChnNameCb();
}

void DeviceConfig::onFxrNumChange(int num)
{
    setRowItemCount(ui->treeWidget->topLevelItem(kFxrSettings),num,"FlexRay");
}

void DeviceConfig::onDevCbIdxChange()
{

}

void DeviceConfig::on_availableDevice_currentIndexChanged(int index)
{
    if(index == -1)
    {
        ui->lblSoftwareVersion->clear();
        ui->lblSerialNumber->clear();
        emit sendCurname(QString());
        return;
    }

    const QString devName = ui->availableDevice->currentText();
    char firmwareVersion[1024] = {0};
    wbGetDevFirmware(devName.toLatin1().data(),firmwareVersion,sizeof(firmwareVersion));

    ui->lblSoftwareVersion->setText(QString(firmwareVersion));
    ui->lblSerialNumber->setText(devName);
    //ui->lblReleaseDate; 没有命令获取，待补充
    emit sendCurname(devName);
}

void DeviceConfig::on_cycChnNameCb_currentTextChanged(const QString &text)
{
    if(!text.isEmpty())
    {
        Channel::ChannelType type = Channel::getTypeByStr(text);
        QStringList itemList;
        if(type == Channel::CanChannel)
        {
            itemList << "CAN STD" << "CAN FD";
        }
        else if(type == Channel::LinChannel)
        {
            itemList << "LIN STD";
        }
        for(int i =0;i<ui->tblPeriodicMsg->rowCount();++i)
        {
            QComboBox *cb = static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3));
            cb->clear();
            cb->addItems(itemList);
        }
    }
    queryCyclicMesssage();
}

void DeviceConfig::on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item)
{
    QSignalBlocker blocker(ui->tblPeriodicMsg);
    const QString text = item->text();
    if(text.isEmpty()) return;

    const int col = item->column();
    if(col == 1 || col == 2) //delay period
    {
        QRegExp rx("^[0-9]{0,5}$");
        if(!rx.exactMatch(text))
        {
            item->setText("");
        }
    }
    else if(col == 5) //id
    {
        QRegExp rx("^(0x)?[0-9a-fA-F]{0,8}$");
        if(rx.exactMatch(text))
        {
            QString idStr = text.toUpper();
            if(idStr.startsWith("0X"))
            {
                idStr[1] = 'x';
                item->setText(idStr);
            }
            else item->setText("0x"+idStr);
        }
        else
        {
            item->setText("");
        }
    }
    else if(col == 6) //data
    {
        QString dataStr = text.simplified();
        dataStr.replace(" ","");
        QRegExp rx("^[0-9a-fA-F]+$");
        QString showStr;
        if(rx.exactMatch(dataStr))
        {
            const int size = dataStr.size();
            for(int i =0;i<size;i+=2)
            {
                showStr += dataStr[i];
                showStr += i+1<size ? dataStr[i+1] : QChar('0');
                if(i+2<size) showStr += " ";
            }
        }
        item->setText(showStr);
    }
}

void DeviceConfig::on_tblLIN1SST_itemChanged(QTableWidgetItem *item)
{
    QSignalBlocker blocker(ui->tblLIN1SST);
    const QString text = item->text();
    if(text.isEmpty()) return;

    const int col = item->column();
    if(col==1) //id
    {
        bool ok = false;
        quint8 linId = text.toUInt(&ok,16);
        if(linId<0x3F)
        {
            item->setText(Utils::Base::formatHexNum(linId));
        }
        else
        {
            item->setText("");
        }
    }
    else if(col==3) //data
    {
        QString dataStr = text.simplified();
        dataStr.replace(" ","");
        QRegExp rx("^[0-9A-Fa-f]{0,16}$");
        QString showStr;
        if(rx.exactMatch(dataStr))
        {
            const int size = dataStr.size();
            for(int i =0;i<size;i+=2)
            {
                showStr += dataStr[i];
                showStr += i+1<size ? dataStr[i+1] : QChar('0');
                if(i+2<size) showStr += " ";
            }
        }
        item->setText(showStr);
    }
}

void DeviceConfig::on_btnPmTblEnAll_clicked()
{
    if(!ui->tblPeriodicMsg->isEnabled()) return;
    for(int i =0;i<ui->tblPeriodicMsg->rowCount();++i)
    {
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,0))->setChecked(true);
    }
}

void DeviceConfig::on_btnPmTblDisAll_clicked()
{
    if(!ui->tblPeriodicMsg->isEnabled()) return;
    for(int i =0;i<ui->tblPeriodicMsg->rowCount();++i)
    {
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,0))->setChecked(false);
    }
}

void DeviceConfig::on_btnPmTblClear_clicked()
{
    if(!ui->tblPeriodicMsg->isEnabled()) return;
    resetCycMsgPage();
}

//清空所有的lin的slave配置信息
void DeviceConfig::on_pbLIN1SSTDeleteAll_clicked()
{
    if(!ui->tblLIN1SST->isEnabled()) return;
    for(int i =0;i<ui->tblLIN1SST->rowCount();++i)
    {
        getPackageCb(ui->tblLIN1SST->cellWidget(i,0))->setChecked(false);
        ui->tblLIN1SST->item(i,1)->setText("");
        getPackageCb(ui->tblLIN1SST->cellWidget(i,2))->setChecked(false);
        ui->tblLIN1SST->item(i,3)->setText("");
    }
}
