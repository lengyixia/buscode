#include "deviceconfig.h"
#include "ui_deviceconfig.h"
#include "tprogressdialog.h"
#include "projectobject.h"
#include "devicelinkmanager.h"
#include "databasemanager.h"
#include "appmessagebox.h"
#include "utils.h"
#include "fxrparameterinfo.h"
#include "hexeditdialog.h"
#include "lasaLog.h"

#include <QDir>
#include <QShortcut>
#include <QInputDialog>
#include <QFileDialog>
#include <QGroupBox>
#include <QIntValidator>
#include <QMessageBox>
#include <QSignalMapper>
#include <QtMath>
#include <QButtonGroup>
#include<vector>
#include "qendian.h"
#include "Debus_Common.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include "Debus_FLEXRAY.h"
#include "Debus_DeviceSetting.h"
#include "Debus_Common_CPP.h"
#include "Debus_Types.h"
#include "Debus_ETHERNET.h"
#include "Debus_A2B.h"
#include "autosararxmllib.h"
#include "autosarArxmlHandle.h"
#include "settingsmanager.h"
#include <QHostInfo>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <QRegularExpression>
#include <algorithm>
#include "Debus_Someip.h"
#include <someipmanager.h>
#include "getselectslotsdialog.h"

struct FrItemInfo {
    FrItemInfo()
        : sn(0)
        , name()
        , unit()
        , description()
    {}

    FrItemInfo(int r, QString n, QString u, QString d)
        : sn(r)
        , name(n)
        , unit(u)
        , description(d)
    {}

    quint8 sn;
    QString name;
    QString unit;
    QString description;
};

static QVector<FrItemInfo> g_frClusterItemInfos = {
    {0x00, "gColdstartAttempts", "#", "The maximum number of times that a node in this cluster is permitted to attempt to start the cluster by initiating schedule synchronization."},
    {0x01, "gdActionPointOffset", "MT", "Number of macroticks the action point is offset from the beginning of a static slots or symbol window."},
    {0x02, "gdCASRxLowMax", "gdBit", ""},
    {0x03, "gdDynamicSlotIdlePhase", "Minislots", "The duration of the dynamic slot idle phase in minislots."},
    {0x04, "gdMinislot", "MT", "The duration of a minislot in macroticks."},
    {0x05, "gdMinislotActionPointOffset", "MT", "Number of macroticks the minislot action point is offset from the beginning of a minislot."},
    {0x06, "gdStaticSlot", "MT", "The duration of a slot in the static segment."},
    {0x07, "gdSymbolWindow", "MT", "The duration of the symbol window."},
    {0x08, "gdTSSTransmitter", "gdBit", "Number of bits in the Transmission Start Sequence."},
    {0x09, "gdWakeupSymbolRxIdle", "gdBit", "Number of bits used by the node to test the duration of the \"idle\" portion of a received wakeup symbol."},
    {0x10, "gdWakeupSymbolRxLow", "gdBit", "Number of bits used by the node to test the LOW portion of a received wakeup symbol."},
    {0x11, "gdWakeupSymbolRxWindow", "gdBit", "Number of bits used by a node to test the overall duration of a received wakeup symbol."},
    {0x12, "gdWakeupSymbolTxIdle", "gdBit", "Number of bits used by the node to transmit the idle phase between two low phases inside a wakeup pattern."},
    {0x13, "gdWakeupSymbolTxLow", "gdBit", "Number of bits used by the node to transmit the low phase of a transmitted wakeup symbol."},
    {0x14, "gListenNoise", "#", ""},
    {0x15, "gMacroPerCycle", "#", "The number of macroticks in a communication cycle"},
    {0x16, "gMaxWithoutClockCorrectionFatal", "#", "Threshold used for testing the vClockCorrectionFailed counter."},
    {0x17, "gMaxWithoutClockCorrectionPassive", "#", "Threshold used for testing the vClockCorrectionFailed counter."},
    {0x18, "gNumberOfMinislots", "#", "Number of minislots in the dynamic segment."},
    {0x19, "gNumberOfStaticSlots", "#", "The number of static slots in the static segment."},
    {0x20, "gOffsetCorrectionStart", "#", "Start of the offset correction phase within the NIT, expressed as the number of macroticks from the start of cycle."},
    {0x21, "gPayloadLengthStatic", "#", "Payload length of a static frame (All static frames in a cluster have the same payload length)."},
    {0x22, "gSyncNodeMax", "#", "Maximum number of nodes that may send frames with the sync frame indicator bit set."},
    {0x23, "gNetworkManagementVectorLength", "#", ""},
    //g_frNodeItemInfos
    {0x00, "pAllowHaltDueToClock", "", "Boolean flag that controls the transition to the POC:halt state due to a clock synchronization errors."},
    {0x01, "pAllowPassiveToActive", "#", "Number of consecutive even/odd cycle pairs that must have valid clock correction terms before the CC will be allowed to transition from the POC:normal passive state to POC:normal active state."},
    {0x02, "pdAcceptedStartupRange", "uT", "Expanded range of measured clock deviation allowed for startup frames during integration."},
    {0x03, "pClusterDriftDamping", "uT", "Local cluster drift damping factor used for rate correction."},
    {0x04, "pDecodingCorrection", "uT", "Value used by the receiver to calculate the difference between primary time reference point and secondary time reference point."},
    {0x05, "pDelayCompensation_A", "uT", "Value used to compensate for reception delays on channel A."},
    {0x06, "pDelayCompensation_B", "uT", "Value used to compensate for reception delays on channel B."},
    {0x07, "pdListenTimeout", "uT", "Upper limit for the start up listen timeout and wake up listen timeout."},
    //{0, "pdMaxDrift", "uT", "Maximum drift offset between two nodes that operate with unsynchronized clocks over one communication cycle."},
    {0x09, "pExternOffsetCorrection", "uT", "Number of microticks added or subtracted to the NIT to carry out a host-requested external offset correction."},
    {0x10, "pExternRateCorrection", "uT", "Number of microticks added or subtracted to the cycle to carry out a host-requested external rate correction."},
    {0x11, "pKeySlotId", "", ""},
    {0x12, "pKeySlotUsedForStartup", "", "The Key Slot is used to transmit a startup frame."},
    {0x13, "pKeySlotUsedForSync", "", "The Key Slot is used to transmit a sync frame."},
    {0x14, "pLatestTx", "#", "Number of the last minislot in which a frame transmission can start in the dynamic segment."},
    {0x15, "pMacroInitialOffset_A", "MT", "Integer number of macroticks between the static slot boundary and the closest macrotick boundary of the secondary time reference point based on the nominal macrotick duration."},
    {0x16, "pMacroInitialOffset_B", "MT", "Integer number of macroticks between the static slot boundary and the closest macrotick boundary of the secondary time reference point based on the nominal macrotick duration."},
    {0x17, "pMicroInitialOffset_A", "uT", "Number of microticks between the closest macrotick boundary described by gMacroInitialOffset and the secondary time reference point."},
    {0x18, "pMicroInitialOffset_B", "uT", "Number of microticks between the closest macrotick boundary described by gMacroInitialOffset and the secondary time reference point."},
    {0x19, "pMicroPerCycle", "uT", "Nominal number of microticks in the communication cycle of the local node."},
    {0x20, "pOffsetCorrectionOut", "uT", "Magnitude of the maximum permissible offset correction value."},
    {0x21, "pRateCorrectionOut", "uT", "Magnitude of the maximum permissible rate correction value."},
    {0x22, "pSingleSlotEnabled", "", "Flag indicating whether or not the node shall enter single slot mode following startup."},
    {0x23, "pWakeupChannel", "", ""},
    {0x24, "pWakeupPattern", "#", "Number of repetitions of the wakeup symbol that are combined to form a wakeup pattern when the node enters the POC:wakeup send state."},
    {0x26, "pPayloadLengthDynMax", "#", ""},
};

enum class TreeWidgetHardwareRow {
    kDeviceList=0,
    kCanSettings,
    kLinSettings,
    kFxrSettings,
    kEthSettings,
    kCanCyclicMessage,
    kLinCyclicMessage,
    kA2BSettings
};

enum class TreeWidgetSoftwareRow
{
     kSomeIpSetting,
};

enum CycMsgColumn {
    kCMEnable=0,
    kCMDelay,
    kCMPeriod,
    kCMFrameType,
    kCMBrs,
    kCMId,
    kCMDlen,
    kCMData,
    kUserChecksum,
    kChecksum,
};

enum LinTableColumn {
    kLTEnable,
    kLTId,
    KLTChecksum,
    KLTLen,
    kLTData,
    kLTCount
};

enum FxrTableColumn {
    kFTParameter,
    kFTCustom,
    kFTDatabase,
    kFTUnit,
    kFTDescription,
    kFTCount
};

enum MainStackedWidgetIndex
{
    IndexDeviceInfo=0,
    IndexCyclicMessage,
    IndexCanSettings,
    IndexLinSettings,
    IndexFxrSettings,
    IndexEthSettings,
    IndexSomeIpSettings,
    IndexA2BSettings
};



const int kCycMsgMaxRow = 16;
const int kLinMsgMaxRow = 16;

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

// 复合正则表达式支持 IPv4 和 IPv6 地址格式，包括 IPv6 缩写形式
static QRegExp ipRegex("^(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$"
                       "|^(([0-9A-Fa-f]{1,4}:){7}([0-9A-Fa-f]{1,4}|:)|"
                       "([0-9A-Fa-f]{1,4}:){1,6}:|"
                       "([0-9A-Fa-f]{1,4}:){1,5}(:[0-9A-Fa-f]{1,4}){1,2}|"
                       "([0-9A-Fa-f]{1,4}:){1,4}(:[0-9A-Fa-f]{1,4}){1,3}|"
                       "([0-9A-Fa-f]{1,4}:){1,3}(:[0-9A-Fa-f]{1,4}){1,4}|"
                       "([0-9A-Fa-f]{1,4}:){1,2}(:[0-9A-Fa-f]{1,4}){1,5}|"
                       "[0-9A-Fa-f]{1,4}:((:[0-9A-Fa-f]{1,4}){1,6})|"
                       ":((:[0-9A-Fa-f]{1,4}){1,7}|:)|"
                       "fe80:(:[0-9A-Fa-f]{0,4}){0,4}%[0-9A-Za-z]{1,}|"
                       "::(ffff(:0{1,4}){0,1}:){0,1}"
                       "((25[0-5]|(2[0-4]|1{0,1}[0-9]|)[0-9])\\."
                       "){3,3}(25[0-5]|(2[0-4]|1{0,1}[0-9]|)[0-9])|"
                       "([0-9A-Fa-f]{1,4}:){1,4}:"
                       "((25[0-5]|(2[0-4]|1{0,1}[0-9]|)[0-9])\\."
                       "){3,3}(25[0-5]|(2[0-4]|1{0,1}[0-9]|)[0-9]))$", Qt::CaseInsensitive);
static QRegExp ipv4Regex("^(0|[1-9]\\d*)$");

static QString HardWareItems[]={"Device List","CAN Settings","LIN Settings",
                               "FlexRay Settings","Ethernet Settings","CAN Cyclic Message",
                               "LIN Cyclic Message", "A2B Settings"};
static QString SoftWareItems[]={"SOME/IP Settings"};

enum itemType{
   TopLevelItem=0,
   FirstLevelItem=1,
   SecondLevelItem=2,
};

DeviceConfig::DeviceConfig( QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DeviceConfig)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    ui->tabWidget->setCurrentIndex(0);
    hideGateWaySettingItem();
    setWindowFlags(Qt::Drawer);
    aSamplePoint.resize(24);
    dSamplePoint.resize(24);

    /// @date: 2024.08.28 change by jyq
    /// @brief:device setting一些combobox安装事件过滤器，禁用鼠标滚轮事件
    filter = new ComboBoxEventFilter(this);
    ui->canFreq1->installEventFilter(filter);
    ui->leCan1BtSpt->installEventFilter(filter);
    ui->fdDataFreq1->installEventFilter(filter);
    ui->leCan1FDBtSpt->installEventFilter(filter);
    ui->CanIdFilterCombox->installEventFilter(filter);
    ui->comboBox_canProtocol->installEventFilter(filter);

    ui->treeWidget->setExpandsOnDoubleClick(false);
    QTreeWidgetItem *hardwareItem=ui->treeWidget->topLevelItem(0);
    hardwareItem->setExpanded(true);
    for(auto& str:HardWareItems)
    {
     auto item= new QTreeWidgetItem(hardwareItem,QStringList()<<str,FirstLevelItem);
     item->setIcon(0,QIcon(":/resource/mainwindow/expand.png"));
     ui->treeWidget->setIconSize(QSize(16,16));
    }
    QTreeWidgetItem *softwareItem=ui->treeWidget->topLevelItem(1);
    softwareItem->setExpanded(true);
    for(auto& str:SoftWareItems)
    {
        new QTreeWidgetItem(softwareItem,QStringList()<<str,FirstLevelItem);
    }
    ui->linSpeed1->setAttribute(Qt::WA_InputMethodEnabled, false);
    ui->tblLIN1SST->setInputMethodHints(Qt::ImhHiddenText);

    connect(ui->leCan1BtSpt, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DeviceConfig::on_cansamplepoint);

    connect(ui->leCan1FDBtSpt, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DeviceConfig::on_canfdsamplepoint);

    connect(this,&DeviceConfig::deviceNumChanged,this,&DeviceConfig::onDeviceNumChange);
    initIpPage();
    initCycMsgPage();
    initCanFilterPage();
    initLinFilterPage();
    initCanPage();
    initLinPage();
    initFxrPage();
    initChannelModule();
    ui->treeWidget->setCurrentItem(ui->treeWidget->topLevelItem(0)->child(0));
    char chnNameList[1024] = {0};
    GetDevNames(chnNameList,sizeof(chnNameList));


    // IPv4 或 IPv6 地址的正则表达式
    QRegExpValidator *ipValidator = new QRegExpValidator(ipRegex, ui->lineEdit_4);
    ui->lineEdit_4->setValidator(ipValidator);
    ui->leDutIpv6_1->setValidator(ipValidator);
    ui->leInterfaceIpv6_1->setValidator(ipValidator);
    ui->lineEdit_7->setValidator(ipValidator);

    QRegExpValidator *ipv4Validator = new QRegExpValidator(ipv4Regex,this);
    ui->lineIp->setValidator(ipv4Validator);
    ui->lineIp_2->setValidator(ipv4Validator);
    ui->lineIp_3->setValidator(ipv4Validator);
    ui->lineIp_4->setValidator(ipv4Validator);
    ui->lineIp_5->setValidator(ipv4Validator);
    ui->lineIp_6->setValidator(ipv4Validator);
    ui->lineIp_7->setValidator(ipv4Validator);
    ui->lineIp_8->setValidator(ipv4Validator);
    ui->lineIp_9->setValidator(ipv4Validator);
    ui->lineIp_10->setValidator(ipv4Validator);
    ui->lineIp_11->setValidator(ipv4Validator);
    ui->lineIp_12->setValidator(ipv4Validator);


    //    ui->ioCtrBox->setVisible(false);
    ui->gateWayIpWidget->setVisible(false);

    //    //pwm上升沿下降沿发送消息默认为不可用状态
    //    ui->comboBox->setEnabled(false);
    //    ui->lineEdit_3->setEnabled(false);
    //    ui->comboBox_3->setEnabled(false);
    //    ui->lineEdit_5->setEnabled(false);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    installLineEditFilter();
}

void DeviceConfig::showEvent(QShowEvent *event)
{
    return QDialog::showEvent(event);
}

DeviceConfig::~DeviceConfig()
{
    delete ui;
}

void DeviceConfig::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
{
    if(item==nullptr)
        return;
    int curTopLevelIndex{-1};
    if(item->type()==TopLevelItem)
    {
        item->setExpanded(true);
        return;
    }
    if(item->type()==SecondLevelItem)
    {
        ui->pushButtonSave->show();
        auto chnIdx=item->parent()->indexOfChild(item);
        auto parent=item->parent();
        curTopLevelIndex = parent->parent()->indexOfChild(parent);
        queryChildItemData(curTopLevelIndex,chnIdx+1);
        return;
    }
    if(item->type()==FirstLevelItem)
    {
        auto topest=item->parent();
        auto num=topest->childCount();
        for(auto i=0;i<num;i++){
         auto itm= topest->child(i);
         if(itm==item)
             itm->setExpanded(true);
         else
             itm->setExpanded(false);
        }
        auto topindex=ui->treeWidget->indexOfTopLevelItem(topest);
        if(topindex==1)//software
        {
          querySomeipSetting();
          ui->stackedWidget->setCurrentIndex(IndexSomeIpSettings);
          ui->pushButtonSave->hide();
        }
        else
        {
            ui->pushButtonSave->show();
            auto cuindex=topest->indexOfChild(item);
            if(cuindex==(int)TreeWidgetHardwareRow::kDeviceList&&item->childCount()==0)
            {
                char chnNameList[1024] = {0};
                GetDevNames(chnNameList,sizeof(chnNameList));
            }
            if(item->childCount()>0){
                ui->treeWidget->setCurrentItem(item->child(0));
                queryChildItemData(cuindex,1);
            }
            else
             queryParentItemData(cuindex);
        }
    }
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

void DeviceConfig::on_btnCancel_clicked()
{
    QWidget::hide();
}

void DeviceConfig::on_btnApply_clicked()
{
    switch (ui->stackedWidget->currentIndex())
    {

    case IndexDeviceInfo:
        configureIpSetting();
        break;
    case IndexCyclicMessage:
        configureCyclicMessage(currentCycleMsgChnType);
        break;

    case IndexCanSettings:
        configureCanSettings();
        configureCanFilter();
        break;
    case IndexLinSettings:
        configureLinSettings();
        configureLinFilter();
        break;
    case IndexFxrSettings:
        configureFxrSettings();
        break;
    case IndexEthSettings:
        configureEthSettings();
        break;
    case IndexSomeIpSettings:
        configSomeipSetting();
        break;
    case IndexA2BSettings:
        configA2BSettings();
        break;
    default:
        Q_ASSERT(false);
        break;
    }
}

void DeviceConfig::on_btnRefresh_clicked()
{
    on_treeWidget_itemClicked(ui->treeWidget->currentItem(),0);
}

void DeviceConfig::saveConfig()
{
    int ret = 0;
    QString curDevName = ui->groupBox_curDevice->title();
    ret = SaveUserConfig((char *)curDevName.toUtf8().constData());
    QString text=ret==SUCCESS?"Save config to device success!":"Save config fail!";
    QMessageBox::information(this,"Info",text);
}

void DeviceConfig::on_btnRestore_clicked()
{
    QString curDevName = ui->groupBox_curDevice->title();
    RestoreToDefault((char*)curDevName.toUtf8().constData());
    TProgressDialog dialog(1000, this);
    dialog.exec();
}

void DeviceConfig::on_btnReboot_clicked()
{
    QString curDevName = ui->groupBox_curDevice->title();
    RebootDevice((char*)curDevName.toUtf8().constData());

    TProgressDialog dialog(1000, this);
    dialog.exec();
}

void DeviceConfig::on_btnLoadConfig_clicked()
{
    QString deviceName{ui->groupBox_curDevice->title()};
    if(deviceName.isEmpty())
        return;

    //获取model
    c_uint8_t getModelCashArr[100]{0};
    c_uint8_t getModelCashLen{100};
    auto ret{GetModelName(deviceName.toLatin1().data(),
                            getModelCashArr,
                            &getModelCashLen)};
    if(ret!=0)
    {
        QMessageBox::information(this,tr("Upload information"),tr("Get device model failed!!!\n%1").arg(getReturnCodeStr(ret)));
        return;
    }
    QByteArray module{(char*)getModelCashArr,getModelCashLen};
    module.append(16-module.size(),0x00);

    //获取custom
    c_uint8_t customCashArr[100]{0};
    c_uint8_t customCashLen{100};
    ret=GetCustomName(deviceName.toLatin1().data(),
                        customCashArr,
                        &customCashLen);
    if(ret!=0)
    {
        QMessageBox::information(this,tr("Upload information"),tr("Get custom failed!!!\n%1").arg(getReturnCodeStr(ret)));
        return;
    }
    QByteArray custom{(char*)customCashArr,customCashLen};
    if(custom.isEmpty())
        return;

    //获取功能配置
    c_uint32_t functionInt{100};
    ret=GetDeviceFunctionFromDevice(deviceName.toLatin1().data(),&functionInt);
    if(ret!=0)
    {
        QMessageBox::information(this,tr("Upload information"),tr("Get device functions failed!!!\n%1").arg(getReturnCodeStr(ret)));
        return;
    }
    QByteArray function{reinterpret_cast<char*>(&functionInt),4};

    //读取本地保存的配置
    QString fileName = QFileDialog::getOpenFileName(this, tr("Save Config File"), QDir::currentPath(), tr("Document files (*.cfg);;All files(*.*)"));
    if (fileName.isEmpty())
        return;

    QFile file{fileName};
    if(!file.open(QIODevice::ReadOnly))
    {
        QMessageBox::information(this,tr("Upload information"),tr("Open file failed!!!\n")+file.errorString());
        return;
    }
    auto data{file.readAll()};
    file.close();
    auto fileModule{data.mid(0,16)};
    auto fileCustom{data.mid(16,4)};
    auto fileFunction{data.mid(20,4)};

    if(fileModule!=module)
    {
        QMessageBox::information(this,tr("Upload information"),tr("File model different from device model!!!"));
        return;
    }
    if(fileCustom!=custom)
    {
        QMessageBox::information(this,tr("Upload information"),tr("File custom different from device custom!!!"));
        return;
    }
    if(fileFunction!=function)
    {

        QMessageBox::information(this,tr("Upload information"),tr("File function different from device function!!!"));
        return;
    }

    QByteArray cmd1;
    cmd1.append(0xaf);
    cmd1.append(0x80);
    cmd1.append(0xcc);
    cmd1.append(data);
    constexpr c_uint32_t ARRAY_LEN{128*1024};
    c_uint8_t callbackArray1[ARRAY_LEN]{0};
    c_uint32_t arrayLen1{ARRAY_LEN};
    auto ret1{SendCommandWaitResponse(deviceName.toLatin1().data(),
                                        (c_uint8_t*)cmd1.data(),
                                        cmd1.size(),
                                        callbackArray1,
                                        &arrayLen1,
                                        2000)};
    if(ret1!=0)
    {
        QMessageBox::information(this,tr("Upload information"),tr("Invoke error!!!\n%1").arg(getReturnCodeStr(ret1)));
        return;
    }
    QByteArray resp1{(char*)callbackArray1,(int)arrayLen1};
    resp1.chop(8);
    auto status{resp1.right(1)};
    if(status[0]!=(char)0x00)
    {
        QMessageBox::information(this,tr("Upload information"),tr("Upload failed,data incorrect.\nError code：")+status.toHex());
    }
    else
    {
        QMessageBox::information(this,tr("Upload information"),tr("Upload success!"));

    }
}


void DeviceConfig::SlotQMessageBox(QString _title, QString _text)
{
    QMessageBox::information(this, _title, _text);
}

void DeviceConfig::on_btnSaveConfig_clicked()
{
    QString deviceName{ui->groupBox_curDevice->title()};
    if(deviceName.isEmpty())
        return;

    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xcb);
    constexpr c_uint32_t ARRAY_LEN{128*1024};
    c_uint8_t callbackArray0[ARRAY_LEN]{0};
    c_uint32_t arrayLen0{ARRAY_LEN};
    auto ret0{SendCommandWaitResponse(deviceName.toLatin1().data(),
                                        (c_uint8_t*)cmd.data(),
                                        cmd.size(),
                                        callbackArray0,
                                        &arrayLen0,
                                        1000)};
    if(ret0!=0)
    {
        QMessageBox::information(this,tr("Download information"),tr("Invoke error！！！\n%1").arg(getReturnCodeStr(ret0)));
        return;
    }
    QByteArray resp0{(char*)callbackArray0,(int)arrayLen0};
    resp0.chop(10);
    resp0.remove(0,3);
    //QString fileName = QFileDialog::getSaveFileName(this, tr("Save Config File"), QDir::currentPath(), tr("配置文件 (*.cfg);;所有文件(*.*)"));
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Config File"), QDir::currentPath(), tr("Document files (*.cfg);;All files(*.*)"));
    if (fileName.isEmpty())
        return;
    QFile file{fileName};
    if(!file.open(QIODevice::WriteOnly))
    {
        qDebug()<<"open file failed.";
    }
    file.write(resp0.data(),resp0.size());
    //qDebug()<<"writtend:"<<writtend;
    file.close();
    QMessageBox::information(this,tr("Download information"),tr("Download paramit to file %1 success!").arg(fileName));

}

void DeviceConfig::on_cbFR1Controller_currentIndexChanged(int index)
{
    if(index==-1) return;
    QString rChnName = ui->fxrGroupBox->title().split(":").last();
    QString vChnName = AppSingleton<DeviceLinkManager>::instance().getVirualName(rChnName);
    queryFxrDbHelper(vChnName);
}

int DeviceConfig::getSampleList(const QString &rChnName,c_uint64_t rate, bool isDataField)
{
    c_uint16_t sz=  isDataField?dSamplePoint.size():aSamplePoint.size();
    auto ptr=isDataField?dSamplePoint.data():aSamplePoint.data();

    int ret=GetCanSamplePointList(rChnName.toLatin1().data(),rate,ptr,&sz,isDataField);

    if(ret==SUCCESS)
        return sz;
    else
        return 0;
}

void DeviceConfig::handleCellDoubleClicked(int row, int column)
{
    if (column == 7)  // 检查是否双击了 dataItem 所在的列
    {
        QTableWidgetItem *dataItem = ui->tblPeriodicMsg->item(row, column);
        if (dataItem)
        {
            if(ui->cycMsgListGb->title().split(":").size()<2)
                return;
            const QString vChnName = ui->cycMsgListGb->title().split(":")[1];
            ChannelType type = Channel::getTypeByStr(vChnName);
            bool isFd{false};
            if(type==CAN)
            {
                QWidget *typeWidget{ui->tblPeriodicMsg->cellWidget(row,3)};
                if(typeWidget==nullptr) return;
                QComboBox *combox{dynamic_cast<QComboBox*>(typeWidget)};
                if(combox==nullptr) return;
                isFd=combox->currentText()=="CAN STD"?false:true;
            }
            QByteArray byteArray = QByteArray::fromHex(dataItem->text().remove(' ').toUtf8());
            HexEditDialog dialog(&byteArray,(ChannelType)type,isFd,this);
            connect(&dialog,&HexEditDialog::modelSourceArraySizeChanged,[=](int size){
                QWidget *dataLenWidget{ui->tblPeriodicMsg->cellWidget(row,6)};
                if(dataLenWidget==nullptr) return;
                QComboBox *combox{dynamic_cast<QComboBox*>(dataLenWidget)};
                if(combox==nullptr) return;
                combox->setCurrentText(QString::number(size));
            });
            dialog.setWindowTitle(tr("Data Setting"));

            if (dialog.exec() == QDialog::Rejected) {
                QString editedText = QString::fromUtf8(byteArray.toHex().toUpper());
                dataItem->setText(editedText);
            }
        }
    }
}

void DeviceConfig::initChannelModule()
{
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&DeviceConfig::onCanNumChange);
    connect(&obj,&ProjectObject::linNumChange,this,&DeviceConfig::onLinNumChange);
    connect(&obj,&ProjectObject::fxrNumChange,this,&DeviceConfig::onFxrNumChange);
    connect(&obj,&ProjectObject::ethNumChange,this,&DeviceConfig::onEthNumChange);
    connect(&obj, &ProjectObject::a2bNumChange, this, &DeviceConfig::onA2BNumChange);

    onCanNumChange(obj.getChannelNum(CAN));
    onLinNumChange(obj.getChannelNum(LIN));
    onFxrNumChange(obj.getChannelNum(FLEXRAY));
    onEthNumChange(obj.getChannelNum(ETHERNET));
    onA2BNumChange(obj.getChannelNum(A2B));

    auto ret{SetDevChangeCallBackOBj([&](const char* deviceNames){
            QString names{deviceNames};
            emit deviceNumChanged(names);})};
    if(ret!=0)

    {
        QMessageBox::warning(this,tr("Hardware Setting"),tr("Debus_SetDevChangeCallBackOBj failed.\nError code:%1").arg(ret));
        return;
    }

}

void DeviceConfig::setRowItemCount(QTreeWidgetItem *item,int count, const QString &prefix)
{
    int row = item->childCount();
    if(count >= row)
    {
        for(int i =row;i<count;++i)
        {
            QString itemname = QString("%1-%2").arg(prefix).arg(i+1);
            new QTreeWidgetItem(item,QStringList()<<itemname,SecondLevelItem);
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
}

void DeviceConfig::queryParentItemData(int pageIdx)
{
    switch (TreeWidgetHardwareRow(pageIdx))
    {
    case TreeWidgetHardwareRow::kDeviceList:
    {
        ui->stackedWidget->setCurrentIndex(IndexDeviceInfo);
        ui->groupBox_curDevice->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kCanCyclicMessage:
    {
        queryCanCyclicMesssage(1);
        ui->stackedWidget->setCurrentIndex(IndexCyclicMessage);
        ui->cycMsgListGb->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kLinCyclicMessage:
    {
        queryLinCyclicMesssage(1);
        ui->stackedWidget->setCurrentIndex(IndexCyclicMessage);
        ui->cycMsgListGb->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kCanSettings:
    {
        ui->stackedWidget->setCurrentIndex(IndexCanSettings);
        ui->canGroupBox->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kLinSettings:
    {
        ui->stackedWidget->setCurrentIndex(IndexLinSettings);
        ui->linGroupBox->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kFxrSettings:
    {
        ui->stackedWidget->setCurrentIndex(IndexFxrSettings);
        ui->fxrGroupBox->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kEthSettings:
    {
        ui->stackedWidget->setCurrentIndex(IndexEthSettings);
        ui->ethnetSet->setEnabled(false);
        break;
    }
    case TreeWidgetHardwareRow::kA2BSettings:
    {
        ui->stackedWidget->setCurrentIndex(IndexA2BSettings);
        ui->gb_A2b->setEnabled(true);
        break;
    }
    }
}

void DeviceConfig::queryChildItemData(int pageIdx, int chnIdx)
{
    switch (TreeWidgetHardwareRow(pageIdx))
    {
    case TreeWidgetHardwareRow::kDeviceList:
        queryDeviceInfo();
        ui->stackedWidget->setCurrentIndex(IndexDeviceInfo);
        break;
    case TreeWidgetHardwareRow::kCanCyclicMessage:
        queryCanCyclicMesssage(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexCyclicMessage);
        break;
    case TreeWidgetHardwareRow::kLinCyclicMessage:
        queryLinCyclicMesssage(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexCyclicMessage);
        break;
    case TreeWidgetHardwareRow::kCanSettings:
        queryCanSettings(chnIdx);
        queryCanFilter(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexCanSettings);
        break;
    case TreeWidgetHardwareRow::kLinSettings:
        queryLinSettings(chnIdx);
        queryLinFilter(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexLinSettings);
        break;
    case TreeWidgetHardwareRow::kFxrSettings:
        queryFxrSettings(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexFxrSettings);
        break;
    case TreeWidgetHardwareRow::kEthSettings:
        queryEthSettings(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexEthSettings);
        break;
    case TreeWidgetHardwareRow::kA2BSettings:
        queryA2BSettings(chnIdx);
        ui->stackedWidget->setCurrentIndex(IndexA2BSettings);
        break;
    default:
        Q_ASSERT(false);
        break;
    }
}

void DeviceConfig::queryDeviceInfo()
{
    ui->groupBox_curDevice->setEnabled(false);
    ui->groupBox_curDevice->setTitle(ui->treeWidget->currentItem()->text(0));

    ui->lblSoftwareVersion->clear();
    ui->lblSerialNumber->clear();

    const QString devName =ui->groupBox_curDevice->title();
    char firmwareVersion[1024] = {0};
    auto ret{GetDevFirmware(devName.toLatin1().data(),firmwareVersion,sizeof(firmwareVersion))};
    ui->lblSoftwareVersion->setText(QString(firmwareVersion));
    ui->lblSerialNumber->setText(devName);

    queryIpSetting();
    ui->groupBox_curDevice->setEnabled(true);

}

void DeviceConfig::queryIpSetting()
{
    QString curDevName = ui->groupBox_curDevice->title();
    if (curDevName.isEmpty()) return;

    c_uint32_t ip = 0;
    c_uint32_t mask = 0;
    c_uint32_t gatework = 0;
    int ret = 0;
    ret = GetIpSettings((char *)curDevName.toUtf8().constData(),&ip,&mask,&gatework);
    if(ret != SUCCESS) { if(ret != SUCCESS) qDebug() << __LINE__ << ret; return;}
    ui->le_ipSeg3->setText(QString::number((ip & 0xff000000) >> 24));
    ui->le_ipSeg2->setText(QString::number((ip & 0x00ff0000) >> 16));
    ui->le_ipSeg1->setText(QString::number((ip & 0x0000ff00) >> 8));
    ui->le_ipSeg0->setText(QString::number((ip & 0x000000ff)));

    ui->le_subMaskSeg3->setText(QString::number((mask & 0xff000000) >> 24));
    ui->le_subMaskSeg2->setText(QString::number((mask & 0x00ff0000) >> 16));
    ui->le_subMaskSeg1->setText(QString::number((mask & 0x0000ff00) >> 8));
    ui->le_subMaskSeg0->setText(QString::number((mask & 0x000000ff)));

    ui->le_gateway3->setText(QString::number((gatework & 0xff000000) >> 24));
    ui->le_gateway2->setText(QString::number((gatework & 0x00ff0000) >> 16));
    ui->le_gateway1->setText(QString::number((gatework & 0x0000ff00) >> 8));
    ui->le_gateway0->setText(QString::number((gatework & 0x000000ff)));

    c_int8_t tp;
    ret =GetDevType((char*)curDevName.toUtf8().constData(),&tp);
    if((TagDeviceType)tp==EthGateWay){
        showGateWaySettingItem();
        //获取网关IPV6地址和网络位长度
        char ipv6[256]={0};
        char ipv6Mask=0;
        ret=GetIPV6Address(curDevName.toUtf8().constData(),ipv6,256,&ipv6Mask);
        if(ret==SUCCESS)
        {
            ui->lineEdit_4->setText(QString(ipv6));
            ui->spinBox_3->setValue(ipv6Mask);
        }
    }
    else
    {
        hideGateWaySettingItem();
    }
    char workMode;
    ret = GetEthDeviceWorkMode((char*)curDevName.toUtf8().constData(), &workMode);
    if(ret==SUCCESS)
    {
        m_WorkMode = workMode;
    }

    if(m_WorkMode == 0)
    {
        ui->gateWayMode->setChecked(true);
    }
    else if(m_WorkMode == 1)
    {
        ui->switchMode->setChecked(true);
    }
    else
    {
        ui->routerMode->setChecked(true);
    }
    c_uint16_t vlanid=0;
    ret=GetVlanSettings((char*)curDevName.toUtf8().constData(),&vlanid);
    if(ret==SUCCESS)
    {
        ui->sp_Vlan->setValue(vlanid&(~(0x1<<15)));
        if(vlanid&(0x1<<15))
        {
            ui->checkBox->setChecked(true);
            on_checkBox_stateChanged(true);
        }
        else
        {
            ui->checkBox->setChecked(false);
            on_checkBox_stateChanged(false);
        }
    }

}

void DeviceConfig::configureIpSetting()
{
    const QString devName = ui->groupBox_curDevice->title();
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

    int gateway3=ui->le_gateway3->text().toInt();
    int gateway2=ui->le_gateway2->text().toInt();
    int gateway1=ui->le_gateway1->text().toInt();
    int gateway0=ui->le_gateway0->text().toInt();
    quint32 gateway = ((gateway3 << 24) + (gateway2 << 16) + (gateway1 << 8) + gateway0);
    SetIpAddress(devName.toLatin1().data(),
                   ip,
                   mask,
                   gateway);
    //设置待测网关地址
    c_int8_t tp;
    GetDevType(devName.toUtf8().constData(),&tp);
    if((TagDeviceType)tp==EthGateWay){
        //设置网关的IPV6地址
        SetIPV6Address(devName.toLatin1().data(),ui->lineEdit_4->text().toLatin1().data(),ui->spinBox_3->value());
    }
    if(ui->gateWayMode->isChecked())
    {
        m_WorkMode = 0;
    }
    else if(ui->switchMode->isChecked())
    {
        m_WorkMode = 1;
    }
    else if(ui->routerMode->isChecked())
    {
        m_WorkMode = 2;
    }
    QString curDevName = ui->groupBox_curDevice->title();
    SetEthDeviceWorkMode(curDevName.toUtf8().constData(), m_WorkMode);
    uint16_t vlanid=ui->sp_Vlan->value();
    qDebug()<<ui->checkBox->checkState();
    if(ui->checkBox->isChecked())
    {
        qDebug()<<"dsakjdaslk";
        vlanid|=(0x1<<15);
    }
    SetVlanSettings(curDevName.toUtf8().constData(),vlanid);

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
}

void DeviceConfig::queryLinCyclicMesssage(int index)
{
    resetCycMsgPage();
    currentCycleMsgChnType=LIN;
    const QString vChnName = QString("LIN-%1").arg(index);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if (rChnName.isEmpty()) return;
    // 提前获取需要频繁访问的UI元素
    auto cycMsgListGb = ui->cycMsgListGb;
    auto tblPeriodicMsg = ui->tblPeriodicMsg;

    cycMsgListGb->setEnabled(false);
    char devNames[255];
    int ret=GetDeviceNameByChn(rChnName.toLatin1().data(),devNames,255);
    QString deviceName(devNames);
    if(!ret)
        cycMsgListGb->setTitle(deviceName+":"+rChnName);
    else
    {
        cycMsgListGb->setTitle(vChnName);
        return;
    }
    onPortNameChanged(vChnName);

    for (int i = 0; i < kCycMsgMaxRow; ++i) {
        quint8 enable = 0;
        quint16 cycle = 0;
        quint16 delay = 0;
        RxDataMessage rxMsg;
        memset(&rxMsg, 0, sizeof(rxMsg));

        int ret = GetCycleMsgInHw(rChnName.toLatin1().data(), i, &enable, &cycle, &delay, &rxMsg);
        if (ret != SUCCESS) {
            continue;
        }

        // 预先获取table cell widget和item，减少多次调用cellWidget()和item()
        QWidget* enableWidget = tblPeriodicMsg->cellWidget(i, 0);
        QWidget* checksumWidget = tblPeriodicMsg->cellWidget(i, 8);
        QWidget* dataLenWidget = tblPeriodicMsg->cellWidget(i, 6);
        QTableWidgetItem* idItem = tblPeriodicMsg->item(i, 5);
        QTableWidgetItem* delayItem = tblPeriodicMsg->item(i, 1);
        QTableWidgetItem* cycleItem = tblPeriodicMsg->item(i, 2);
        QTableWidgetItem* dataItem = tblPeriodicMsg->item(i, 7);
        auto checksumDataLineEdit{(QLineEdit*) tblPeriodicMsg->cellWidget(i, 9)};

        // 填充每一列
        getPackageCb(enableWidget)->setChecked(enable);

        bool isEnableAutoCheckSum = rxMsg.option.LinOption.needAddChecksum & 0x80;
        getPackageCb(checksumWidget)->setChecked(!isEnableAutoCheckSum);

        idItem->setText(Utils::Base::formatHexNum(rxMsg.m_Id.linId.linId));


        delayItem->setText(QString::number(delay));
        cycleItem->setText(QString::number(cycle));
        QByteArray cycleMessageData((char*)rxMsg.data.normalLenData, rxMsg.dataLeng);
        if(!isEnableAutoCheckSum)
        {
            auto userChecksum{cycleMessageData.right(1)};
            cycleMessageData.chop(1);
            checksumDataLineEdit->setText(userChecksum.toHex());
            static_cast<QComboBox*>(dataLenWidget)->setCurrentIndex(rxMsg.dataLeng-1);
        }
        else
        {
            static_cast<QComboBox*>(dataLenWidget)->setCurrentIndex(rxMsg.dataLeng);
        }
        dataItem->setText(cycleMessageData.toHex());

    }
    cycMsgListGb->setEnabled(true);
}

void DeviceConfig::queryCanCyclicMesssage(int index)
{
    resetCycMsgPage();
    currentCycleMsgChnType=CAN;
    const QString vChnName = QString("CAN-%1").arg(index);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if (rChnName.isEmpty()) return;
    auto cycMsgListGb = ui->cycMsgListGb;
    auto tblPeriodicMsg = ui->tblPeriodicMsg;

    char deviceNames[255];
    int ret=GetDeviceNameByChn(rChnName.toLatin1().data(),deviceNames,255);
    cycMsgListGb->setEnabled(false);
    QString deviceName(deviceNames);
    if(!ret)
        cycMsgListGb->setTitle(deviceName+":"+rChnName);
    else
    {
        cycMsgListGb->setTitle(vChnName);
        return;
    }
    onPortNameChanged(vChnName);

    for (int i = 0; i < kCycMsgMaxRow; ++i) {
        quint8 enable = 0;
        quint16 cycle = 0;
        quint16 delay = 0;
        RxDataMessage rxMsg;
        memset(&rxMsg, 0, sizeof(rxMsg));

        int ret = GetCycleMsgInHw(rChnName.toLatin1().data(), i, &enable, &cycle, &delay, &rxMsg);
        if (ret != SUCCESS) {
            qDebug() << "query fail!!!" << ret;
            continue;
        }

        // 减少对UI元素的频繁访问，使用局部变量保存
        QWidget* enableWidget = tblPeriodicMsg->cellWidget(i, 0);
        QComboBox* frameTypeCombo = static_cast<QComboBox*>(tblPeriodicMsg->cellWidget(i, 3));
        QComboBox* dataLenCombo = static_cast<QComboBox*>(tblPeriodicMsg->cellWidget(i, 6));
        QTableWidgetItem* idItem = tblPeriodicMsg->item(i, 5);
        QTableWidgetItem* dataItem = tblPeriodicMsg->item(i, 7);
        QTableWidgetItem* delayItem = tblPeriodicMsg->item(i, 1);
        QTableWidgetItem* cycleItem = tblPeriodicMsg->item(i, 2);
        QWidget* brsWidget = tblPeriodicMsg->cellWidget(i, 4);

        // 填充每一列
        getPackageCb(enableWidget)->setChecked(enable);

        bool isFd = rxMsg.option.CanOption.option & 0x80;
        bool isBrs = rxMsg.option.CanOption.option & 0x40;
        quint32 id = rxMsg.m_Id.canId;

        frameTypeCombo->setCurrentIndex(isFd ? 1 : 0);
        getPackageCb(brsWidget)->setChecked(isBrs);
        idItem->setText(Utils::Base::formatHexNum(id));

        dataLenCombo->setCurrentText(QString::number(rxMsg.dataLeng));
        dataItem->setText(QByteArray((char*)rxMsg.data.normalLenData, rxMsg.dataLeng).toHex());

        delayItem->setText(QString::number(delay));
        cycleItem->setText(QString::number(cycle));
    }

    cycMsgListGb->setEnabled(true);
}

void DeviceConfig::configureCyclicMessage(ChannelType type)
{
    if(!ui->tblPeriodicMsg->isEnabled()) return;
    if(ui->cycMsgListGb->title().split(":").size()<2)
        return;
    const QString rChnName = ui->cycMsgListGb->title().split(":")[1];
    if(rChnName.isEmpty()) return;

    int ret = 0;
    for(int i =0;i<kCycMsgMaxRow;++i)
    {
        QString idStr = ui->tblPeriodicMsg->item(i,5)->text();
        if(idStr.isEmpty())
        {
            ret = DelCycleMsgInHw(rChnName.toLatin1().data(),i);
            continue;
        }

        quint8 enable = getPackageCb(ui->tblPeriodicMsg->cellWidget(i,0))->isChecked();
        quint16 delay = ui->tblPeriodicMsg->item(i,1)->text().toUShort();
        quint16 cycle = ui->tblPeriodicMsg->item(i,2)->text().toUShort();
        TxDataMessage txMsg;
        memset(&txMsg,0,sizeof(txMsg));
        QString dataStr;
        if(type == CAN)
        {
            int idx = static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3))->currentIndex();
            if(idx==1) txMsg.option.CanOption.option |= 0x80;
            if(getPackageCb(ui->tblPeriodicMsg->cellWidget(i,4))->isChecked()) txMsg.option.CanOption.option |= 0x40;
            txMsg.m_Id.canId = ui->tblPeriodicMsg->item(i,5)->text().toUInt(nullptr,16);
            dataStr = ui->tblPeriodicMsg->item(i,7)->text();
        }
        else if(type == LIN)
        {
            txMsg.m_Id.linId.linId = ui->tblPeriodicMsg->item(i,5)->text().toUInt(nullptr,16);
            dataStr = ui->tblPeriodicMsg->item(i,7)->text();
            if(getPackageCb(ui->tblPeriodicMsg->cellWidget(i,8))->isChecked())
            {
                txMsg.option.LinOption.needAddChecksum=0;
                dataStr.append(((QLineEdit*)ui->tblPeriodicMsg->cellWidget(i,9))->text());
            }
            else
            {
                txMsg.option.LinOption.needAddChecksum=1;
            }
        }
        //        QString dataStr = ui->tblPeriodicMsg->item(i,6)->text();
        dataStr.remove(' ');
        QByteArray dataBa = QByteArray::fromHex(dataStr.toUtf8());
        txMsg.dataLen = dataBa.size();
        txMsg.data = (quint8*)dataBa.data();
        ret = SetCycleMsgInHw(rChnName.toLatin1().data(),
                                i,
                                cycle,
                                delay,
                                &txMsg);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        ret = EnableCycleMsgInHw(rChnName.toLatin1().data(),
                                   i,
                                   enable);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;

    }
}


void DeviceConfig::initCycMsgPage()
{
    ui->tblPeriodicMsg->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                      "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tblPeriodicMsg->setRowCount(kCycMsgMaxRow);
    QVector<int> widths = {
        56, 56, 56, 90, 65, 70, 60, 200,100,70
    };

    for (int i = 0; i < widths.size(); ++i)
    {
        ui->tblPeriodicMsg->setColumnWidth(i, widths[i]);
    }
    // 通用的信号连接逻辑，减少重复代码 (jyq)
    auto connectTypeCb = [](QComboBox *typeCb, QCheckBox *brsCb, QComboBox *dataLen, QTableWidgetItem *dataItem)
    {
        connect(brsCb,&QCheckBox::clicked,[typeCb,brsCb](){
            if(typeCb->currentText()=="CAN STD")
            {
                brsCb->setChecked(false);
            }
        });

        QObject::connect(typeCb, &QComboBox::currentTextChanged, [brsCb](const QString &text) {
            if (text == "CAN STD")
            {
                brsCb->setChecked(false);
            }
        });

        QObject::connect(typeCb, QOverload<const QString &>::of(&QComboBox::currentTextChanged), [dataLen](const QString &text) {
            dataLen->clear();
            for (int i = 0; i <= 8; ++i) {
                dataLen->addItem(QString::number(i));
            }
            if (text == "CAN FD") {
                QList<int> additionalOptions = {12, 16, 20, 24, 32, 48, 64};
                for (int option : additionalOptions) {
                    dataLen->addItem(QString::number(option));
                }
            }
        });

        QObject::connect(dataLen, QOverload<const QString &>::of(&QComboBox::currentTextChanged), [dataItem](const QString &text) {
            int length = text.toInt();
            QString newText;
            for (int i = 0; i < length; ++i) {
                newText.append("00 ");
            }
            dataItem->setText(newText.trimmed());
        });
    };

    for (int i = 0; i < kCycMsgMaxRow; ++i)
    {
        QCheckBox *enableCb = new QCheckBox;
        QTableWidgetItem *delayItem = new QTableWidgetItem;
        delayItem->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem *periodItem = new QTableWidgetItem;
        periodItem->setTextAlignment(Qt::AlignCenter);

        /// @date: 2024.08.28 change by jyq
        /// @brief:安装事件过滤器，禁用滚轮事件
        QComboBox *typeCb = new QComboBox;
        QComboBox *dataLen = new QComboBox;
        typeCb->installEventFilter(filter);
        dataLen->installEventFilter(filter);

        QCheckBox *brsCb = new QCheckBox;
        QTableWidgetItem *idItem = new QTableWidgetItem;
        idItem->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem *dataItem = new QTableWidgetItem;

        auto userChecksum{new QCheckBox};
        auto checksumData{new QLineEdit};
        checksumData->setEnabled(false);
        // 创建正则表达式，匹配两位的十六进制数
        QRegExp hexRx("^[0-9A-Fa-f]{0,2}$");
        QRegExpValidator *validator = new QRegExpValidator(hexRx, checksumData);
        checksumData->setValidator(validator);
        connect(userChecksum,&QCheckBox::stateChanged,[checksumData](int state){
            if(state==(int)Qt::Unchecked)
            {
                checksumData->setEnabled(false);
            }
            else if(state==(int)Qt::Checked)
            {
                checksumData->setEnabled(true);
                if(checksumData->text().isEmpty())
                {
                    checksumData->setText("00");
                }
            }
        });
        ui->tblPeriodicMsg->setCellWidget(i, 0, packageCb(enableCb));
        ui->tblPeriodicMsg->setItem(i, 1, delayItem);
        ui->tblPeriodicMsg->setItem(i, 2, periodItem);
        ui->tblPeriodicMsg->setCellWidget(i, 3, typeCb);
        ui->tblPeriodicMsg->setCellWidget(i, 4, packageCb(brsCb));
        ui->tblPeriodicMsg->setItem(i, 5, idItem);
        ui->tblPeriodicMsg->setCellWidget(i, 6, dataLen);
        ui->tblPeriodicMsg->setItem(i, 7, dataItem);
        ui->tblPeriodicMsg->setCellWidget(i, 8, packageCb(userChecksum));
        ui->tblPeriodicMsg->setCellWidget(i, 9, checksumData);


        dataItem->setFlags(dataItem->flags() & ~Qt::ItemIsEditable);  // 设置为不可编辑
        // 连接信号槽
        connectTypeCb(typeCb, brsCb, dataLen, dataItem);
    }
    // 连接双击事件到槽函数
    connect(ui->tblPeriodicMsg, &QTableWidget::cellDoubleClicked, this, &DeviceConfig::handleCellDoubleClicked);
}

void DeviceConfig::initCanFilterPage()
{
    ui->tableWidget_canIdList->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);
    ui->tableWidget_canIdList->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Fixed);
    ui->tableWidget_canIdList->horizontalHeader()->hide();
    ui->tableWidget_canIdList->setContextMenuPolicy(Qt::CustomContextMenu);
}

void DeviceConfig::initLinFilterPage()
{
    ui->tableWidget_linIdList->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);
    ui->tableWidget_linIdList->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Fixed);
    ui->tableWidget_linIdList->horizontalHeader()->hide();
    ui->tableWidget_linIdList->setContextMenuPolicy(Qt::CustomContextMenu);
}

void DeviceConfig::resetCycMsgPage()
{
    for(int i=0;i<ui->tblPeriodicMsg->rowCount();++i)
    {
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,kCMEnable))->setChecked(false);
        ui->tblPeriodicMsg->item(i,kCMDelay)->setText("");
        ui->tblPeriodicMsg->item(i,kCMPeriod)->setText("");
        static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,kCMFrameType))->setCurrentIndex(0);
        getPackageCb(ui->tblPeriodicMsg->cellWidget(i,kCMBrs))->setChecked(false);
        ui->tblPeriodicMsg->item(i,kCMId)->setText("");
        static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,kCMDlen))->setCurrentIndex(0);
        ui->tblPeriodicMsg->item(i,kCMData)->setText("");
    }
}

void DeviceConfig::queryCanFilter(int index)
{
    const QString vChnName = QString("CAN-%1").arg(index);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    ui->groupBox_canMain->setChecked(false);
    if(rChnName.isEmpty())
        return;

    auto ret{OpenChn(rChnName.toLatin1().data(),1000)};
    tagMessageFilter filter;
    ret=GetRecvFilter(rChnName.toLatin1().data(),&filter);
    if(ret!=0)
    {
        ui->groupBox_canMain->setChecked(false);
        ui->CanIdFilterCombox->setCurrentIndex(0);
        ui->lineEdit_beginID->clear();//未配置的初始化为空
        ui->lineEdit_endID->clear();
        return;
    }
    ui->groupBox_canMain->setChecked(true);
    ui->comboBox_canDirection->setCurrentIndex(filter.directionFilter);
    ui->comboBox_canMode->setCurrentIndex(filter.idFilterMode);
    ui->comboBox_canProtocol->setCurrentIndex(filter.protocol);
    ui->CanIdFilterCombox->setCurrentIndex(filter.idFilterType);

    ui->label_10->setEnabled(filter.idFilterType!=DeBusDevice::NoIdFilter);
    ui->comboBox_canMode->setEnabled(filter.idFilterType!=DeBusDevice::NoIdFilter);
    ui->stackedWidget_2->setEnabled(filter.idFilterType!=NoIdFilter);

    if(filter.idFilterType==IdList)
    {
        clearIdListTable(ui->tableWidget_canIdList);
        for(c_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_canIdList->insertRow(ui->tableWidget_canIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].canId,16)}};
            ui->tableWidget_canIdList->setItem(ui->tableWidget_canIdList->rowCount()-1,0,newItem);
            auto deleteItem{new QPushButton{tr("Delete")}};
            connect(deleteItem,&QPushButton::clicked,[&](){
                ui->tableWidget_canIdList->removeRow(ui->tableWidget_canIdList->currentRow());
            });
            ui->tableWidget_canIdList->setCellWidget(ui->tableWidget_canIdList->rowCount()-1,1,deleteItem);
        }
    }
    else if(filter.idFilterType==IdMask)
    {
        ui->lineEdit_idMask->setText(QString::number(filter.idList[1].canId,16));
        ui->lineEdit_idTemplate->setText(QString::number(filter.idList[0].canId,16));
    }
    else if(filter.idFilterType==IdSegment)
    {
        ui->lineEdit_beginID->setText(QString::number(filter.idList[0].canId,16));
        ui->lineEdit_endID->setText(QString::number(filter.idList[1].canId,16));
    }
}

void DeviceConfig::clearIdListTable(QTableWidget *idListTable)
{
    const auto&& rowCount{idListTable->rowCount()};
    for(int i{rowCount};i>=0;--i)
    {
        idListTable->removeRow(i);
    }
}

void DeviceConfig::configureCanFilter()
{
    if(!ui->canGroupBox->isEnabled()) return;
    QStringList strList=ui->canGroupBox->title().split(":");
    if(strList.size()<2)
        return;
    QString rChnName=strList.at(1);
    if(rChnName.isEmpty()) return;
    const auto&& curPortName{rChnName.toLatin1()};

    if(!ui->groupBox_canMain->isChecked())
    {
        ClearRecvFilter(curPortName.data());
        return;
    };

    if(ui->comboBox_canDirection->currentText().isEmpty())
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Direction Filter can't empty."));
        return;
    }
    if(ui->comboBox_canMode->currentText().isEmpty())
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Filter Mode can't empty."));
        return;
    }
    if(ui->comboBox_canProtocol->currentText().isEmpty())
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Protocol can't empty."));
        return;
    }

    tagMessageFilter filter;
    std::vector<MessageID> filterIDList;
    //direction filter
    filter.directionFilter=(FilterDirection)ui->comboBox_canDirection->currentIndex();
    //filter mode
    filter.idFilterMode=(IdFilterMode)ui->comboBox_canMode->currentIndex();
    //protocol
    filter.protocol=(FilterProtocol)ui->comboBox_canProtocol->currentIndex();
    //filter type
    filter.idFilterType=(IdFilterType)(ui->CanIdFilterCombox->currentIndex());
    if(filter.idFilterType==DeBusDevice::IdList)
    {
        const auto&& idLen{ui->tableWidget_canIdList->rowCount()};
        if(idLen==0)
        {
            filter.idLeng=0;
            //return;
        }
        filterIDList.resize(idLen);
        bool castOK{false};
        for(int i{0};i!=idLen;++i)
        {
            //qDebug()<<"i:"<<i;
            filterIDList[i].canId=ui->tableWidget_canIdList->item(i,0)->text().toUInt(&castOK,16);
            if(castOK==false)
            {
                QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid ID:")+ui->tableWidget_canIdList->item(i,0)->text());
                return;
            }
            castOK=false;
        }
        filter.idLeng=idLen;
        filter.idList=filterIDList.data();
    }
    else if(filter.idFilterType==DeBusDevice::IdMask)
    {
        // auto filterIDList{new MessageID[2]};
        filterIDList.resize(2);

        bool castOK{false};
        filterIDList[0].canId=ui->lineEdit_idTemplate->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid ID Template:")+ui->lineEdit_idTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].canId=ui->lineEdit_idMask->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid Mask:")+ui->lineEdit_idTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList.data();
    }

    else if(filter.idFilterType==DeBusDevice::IdSegment)
    {
        // auto filterIDList{new MessageID[2]};
        filterIDList.resize(2);
        bool castOK{false};
        filterIDList[0].canId=ui->lineEdit_beginID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid start ID:")+ui->lineEdit_idTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].canId=ui->lineEdit_endID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid end ID:")+ui->lineEdit_idTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList.data();
    }

    //    auto ret{wbOpenChn(curPortName.data(),1000)};

    auto ret{SetRecvFilter(curPortName.data(),&filter)};
    if(ret!=0)
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Set filter failed:%1").arg(ret));
    }
}

void DeviceConfig::queryLinFilter(int index)
{
    //resetCycMsgPage();
    const QString vChnName = QString("LIN-%1").arg(index);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    ui->groupBox_linMain->setChecked(false);
    //ui->groupBox_linMain->setTitle(vChnName);
    if(rChnName.isEmpty())
        return;

    auto ret{OpenChn(rChnName.toLatin1().data(),1000)};
    tagMessageFilter filter;
    ret=GetRecvFilter(rChnName.toLatin1().data(),&filter);//***
    if(ret!=0)//没找到配置的
    {
        ui->LinidFilterCobox->setCurrentIndex(0);
        ui->lineEdit_linBeginID->clear();
        ui->lineEdit_linEndID->clear();
        return;
    }

    //direction
    ui->groupBox_linMain->setChecked(true);
    ui->comboBox_linDirection->setCurrentIndex(filter.directionFilter);
    ui->comboBox_linMode->setCurrentIndex(filter.idFilterMode);
    ui->LinidFilterCobox->setCurrentIndex(filter.idFilterType);

    ui->label_19->setEnabled(filter.idFilterType!=DeBusDevice::NoIdFilter);
    ui->comboBox_linMode->setEnabled(filter.idFilterType!=DeBusDevice::NoIdFilter);
    ui->stackedWidget_3->setEnabled(filter.idFilterType!=DeBusDevice::NoIdFilter);

    if(filter.idFilterType==DeBusDevice::IdList)
    {
        clearIdListTable(ui->tableWidget_linIdList);
        for(c_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_linIdList->insertRow(ui->tableWidget_linIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].linId.linId,16)}};
            ui->tableWidget_linIdList->setItem(ui->tableWidget_linIdList->rowCount()-1,0,newItem);
            auto deleteItem{new QPushButton{tr("Delete")}};
            connect(deleteItem,&QPushButton::clicked,[&](){
                ui->tableWidget_linIdList->removeRow(ui->tableWidget_linIdList->currentRow());
            });
            ui->tableWidget_linIdList->setCellWidget(ui->tableWidget_linIdList->rowCount()-1,1,deleteItem);
        }
    }
    else if(filter.idFilterType==DeBusDevice::IdMask)
    {
        ui->lineEdit_linIdMask->setText(QString::number(filter.idList[1].linId.linId,16));
        ui->lineEdit_linIdTemplate->setText(QString::number(filter.idList[0].linId.linId,16));
    }
    else if(filter.idFilterType==DeBusDevice::IdSegment)
    {
        ui->lineEdit_linBeginID->setText(QString::number(filter.idList[0].linId.linId,16));
        ui->lineEdit_linEndID->setText(QString::number(filter.idList[1].linId.linId,16));
    }

}

void DeviceConfig::configureLinFilter()
{
    if(!ui->linGroupBox->isEnabled()) return;
    auto list=ui->linGroupBox->title().split(":");
    if(list.size()<2)
        return;
    const QString rChnName = list.at(1);
    if(rChnName.isEmpty()) return;

    const auto&& curPortName{rChnName.toLatin1()};
    if(!ui->groupBox_linMain->isChecked())
    {
        ClearRecvFilter(curPortName.data());
        return;
    }

    if(ui->comboBox_linDirection->currentText().isEmpty())
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Direction Filter can't empty."));
        return;
    }

    if(ui->comboBox_linMode->currentText().isEmpty())
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Filter Mode can't empty."));
        return;
    }
    if(ui->LinidFilterCobox->currentText().isEmpty())
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Filter Type can't empty."));
        return;
    }

    tagMessageFilter filter;
    std::vector<MessageID> filterIDList;
    //direction filter
    filter.directionFilter=(FilterDirection)ui->comboBox_linDirection->currentIndex();
    //filter mode
    filter.idFilterMode=(IdFilterMode)ui->comboBox_linMode->currentIndex();
    //filter type
    filter.idFilterType=IdFilterType(ui->LinidFilterCobox->currentIndex());

    if(filter.idFilterType==DeBusDevice::IdList)
    {
        const auto&& idLen{ui->tableWidget_linIdList->rowCount()};
        if(idLen==0)
        {
            filter.idLeng=0;
            //return;
        }
        filterIDList.resize(idLen);

        bool castOK{false};
        for(int i{0};i!=idLen;++i)
        {
            filterIDList[i].linId.linId=ui->tableWidget_linIdList->item(i,0)->text().toUInt(&castOK,16);
            if(castOK==false)
            {
                QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid ID:")+ui->tableWidget_linIdList->item(i,0)->text());
                return;
            }
            castOK=false;
        }
        filter.idLeng=idLen;
        filter.idList=filterIDList.data();
    }
    else if(filter.idFilterType==DeBusDevice::IdMask)
    {
        filterIDList.resize(2);
        bool castOK{false};
        filterIDList[0].linId.linId=ui->lineEdit_linIdTemplate->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid ID Template:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].linId.linId=ui->lineEdit_linIdMask->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid Mask:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList.data();
    }
    else if(filter.idFilterType==DeBusDevice::IdSegment)
    {
        filterIDList.resize(2);

        bool castOK{false};
        filterIDList[0].linId.linId=ui->lineEdit_linBeginID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid start ID:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].linId.linId=ui->lineEdit_linEndID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Apply Warning"),tr("Invalid end ID:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList.data();
    }
    auto ret{SetRecvFilter(curPortName.data(),&filter)};
    if(ret!=0)
    {
        QMessageBox::warning(this,tr("Apply Warning"),tr("Set filter failed:%1").arg(ret));
    }

}


QPair<QRegExp, QString> DeviceConfig::getCycMsgIdReAndTip(const QString &typeStr)
{

    QRegExp idRegExp;
    QString errorTip;
    if(typeStr == "CAN STD"||typeStr == "CAN FD")
    {
        idRegExp.setPattern("^(0x|0X)?[0-1]?[0-9A-Fa-f]{0,7}$");
        errorTip = "The id range of CAN should be in range[0x00,0x1FFFFFFF].";
    }
    else if(typeStr == "LIN STD")
    {
        idRegExp.setPattern("^(0x|0X)?[0-3]?[0-9A-Fa-f]$");
        errorTip = "The id range of LIN should be in range [0x00,0x3F].";
    }
    else
    {
        Q_ASSERT(false);
    }
    return qMakePair(idRegExp,errorTip);
}

QPair<QRegExp, QString> DeviceConfig::getCycMsgDataReAndTip(const QString &typeStr,bool useChecksum)
{
    //qDebug()<<"typeStr:"<<typeStr;
    QRegExp dataRegExp;
    QString errorTip;
    if(typeStr == "CAN STD")
    {
        dataRegExp.setPattern("^[0-9A-Fa-f]{0,16}$");
        errorTip = "The data length of a CAN STD frame should be 0-8.";
    }
    else if(typeStr == "CAN FD")
    {
        dataRegExp.setPattern("^[0-9A-Fa-f]{0,128}$");
        errorTip = "The data length of a CAN FD frame should be 0-64.";
    }
    else if(typeStr == "LIN STD")
    {
        if(useChecksum)
        {
            dataRegExp.setPattern("^[0-9A-Fa-f]{0,16}$");
            errorTip = "The data length of a LIN STD frame should be 0-8.";
        }
        else
        {
            dataRegExp.setPattern("^[0-9A-Fa-f]{0,18}$");
            errorTip = "The data length of a LIN STD frame without checksum should be 1-9.";
        }
    }
    else
    {
        Q_ASSERT(false);
    }
    return qMakePair(dataRegExp,errorTip);
}

void DeviceConfig::queryCanSettings(int chnIdx)
{
    ui->canGroupBox->setEnabled(false);
    const QString vChnName = QString("CAN-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;
    char devNames[255];
    int ret=GetDeviceNameByChn(rChnName.toLatin1().data(),devNames,255);
    if(!ret)
        ui->canGroupBox->setTitle(QString(devNames)+":"+rChnName);
    else
    {
        ui->canGroupBox->setTitle(vChnName);
        return;
    }

    ui->canGroupBox->setEnabled(true);

    //0.获取CAN 工作模式
    {
        quint8 enable = 0;
        ret = GetCanTxQueueType(rChnName.toLatin1().data(),
                                    &enable);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        ui->radioButton->setChecked(!enable);
        ui->radioButton_2->setChecked(enable);
    }
    //1.获取终端电阻是否enable
    {
        quint8 enable = 0;
        ret = GetCanResistorState(rChnName.toLatin1().data(),
                                  &enable);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        ui->terminalresistance->setChecked(enable);
    }
    //2.获取传输模式Turbo或FIFO
    {
        quint8 mode = 0;
        ret = GetCanTxQueueType(rChnName.toLatin1().data(),
                                  &mode);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        QRadioButton *rb = mode ? ui->rbCan1FIFOMode : ui->rbCan1TurBoMode;
        rb->setChecked(true);
    }
    //3.获取CAN STD的波特率和采样点参数
    {
        quint8 option = 0;
        SamplePoint sample;
        memset(&sample,0,sizeof(sample));
        ret = GetCanSamplePoint(rChnName.toLatin1().data(),
                                  &option,
                                  &sample,
                                  0);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        /// @date: 2024.05.20 change by mahg
        /// @brief:写的不好，改为
        // if(option&0x01)
        // {
        //     ui->rbCan1StdRateCtv->click();
        //     ui->canFreq1->setCurrentIndex(ui->canFreq1->findData(sample.baudrate));
        // }
        // else
        // {
        //     ui->rbCan1StdRatePdv->click();
        //     ui->canFreq1->setCurrentIndex(ui->canFreq1->findData(sample.baudrate));
        // }
        //改为
        ui->rbCan1StdRateCtv->setChecked(option&0x01);
        ui->rbCan1StdRatePdv->setChecked(!(bool(option&0x01)));
        ui->canFreq1->setCurrentIndex(ui->canFreq1->findData(sample.baudrate));
        //=================================


        /// @date: 2024.05.17 change by mahg
        /// @brief:CAN 采样点有2中标准，wizbus4 采用4个参数的标准
        ui->leCan1BtPrs->setVisible(option&0x02);
        ui->label_22->setVisible(option&0x02);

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
        ret = GetCanfdOption(rChnName.toLatin1().data(),
                               &fdEnable,
                               &brsEnable);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        //ui->gpFdEnable->setChecked(fdEnable);
        ui->checkBox_enableCanFD->setChecked(fdEnable);
        ui->gpCan1FDBtConfig->setEnabled(fdEnable);
    }
    //5.获取CAN FD的波特率和采样点参数
    if(ui->checkBox_enableCanFD->isChecked())
    {
        quint8 option = 0;
        SamplePoint sample;
        memset(&sample,0,sizeof(sample));
        ret = GetCanSamplePoint(rChnName.toLatin1().data(),
                                  &option,
                                  &sample,
                                  1);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        /// @date: 2024.05.20 change by mahg
        /// @brief:写的不好，改为
        // if(option&0x01)
        // {
        //     ui->rbCan1FDRateCtv->click();
        //     ui->fdDataFreq1->setCurrentIndex(ui->fdDataFreq1->findData(sample.baudrate));
        // }
        // else
        // {
        //     ui->rbCan1FDRatePdv->click();
        //     ui->fdDataFreq1->setCurrentIndex(ui->fdDataFreq1->findData(sample.baudrate));
        // }
        //改为
        ui->rbCan1FDRateCtv->setChecked(option&0x01);
        ui->rbCan1FDRatePdv->setChecked(!(bool(option&0x01)));
        ui->fdDataFreq1->setCurrentIndex(ui->fdDataFreq1->findData(sample.baudrate));
        //=========================================

        /// @date: 2024.05.17 change by mahg
        /// @brief:CAN 采样点设置有2种标准，
        ui->leCan1FDBtPrs->setVisible(option&0x02);
        ui->label_37->setVisible(option&0x02);
        //        ui->label_37->hide();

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
    QStringList strList=ui->canGroupBox->title().split(":");
    if(strList.size()<2)
        return;

    const QString rChnName = strList[1];
    if(rChnName.isEmpty()) return;

    int ret = 0;
    {
        quint8 fdEnable = ui->checkBox_enableCanFD->isChecked();
        if (!fdEnable)
        {
            if (QMessageBox::warning(this,
                                    tr("Warning"),
                                    tr("Can Fd is not Enabled, continue?"),
                                    QMessageBox::Ok | QMessageBox::Cancel,  // 关键：添加两个按钮
                                    QMessageBox::Cancel)  // 默认选中取消
                    != QMessageBox::Ok)  // 只有点OK才继续，否则return
            {
                return;  // 现在：点取消 / 点关闭 × 都会执行这里！
            }
        }
    }
    //0.设置CAN 工作模式
    {
        quint8 enable = ui->radioButton_2->isChecked();
        ret = SetCanTxQueueType(rChnName.toLatin1().data(),enable);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
    //1.设置终端电阻
    {
        quint8 enable = ui->terminalresistance->isChecked();
        ret = EnableCanResistor(rChnName.toLatin1().data(),enable);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
    //2.设置传输模式
    {
        quint8 mode = ui->rbCan1TurBoMode->isChecked() ? 0 : 1;
        ret = SetCanTxQueueType(rChnName.toLatin1().data(),mode);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
    //3.设置CAN STD的波特率和采样点参数
    {
        if(ui->rbCan1StdRatePdv->isChecked()) //pre-define
        {
            quint64 baudrate = ui->canFreq1->currentData().toULongLong();
            ret = SetCanBaudrate(rChnName.toLatin1().data(),baudrate);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        }
        else
        {
            SamplePoint sample;
            memset(&sample,0,sizeof(sample));
            sample.baudrate = ui->canFreq1->currentData().toLongLong();
            sample.sample = ui->leCan1BtSpt->currentData().toFloat();
            sample.pro_seg = ui->leCan1BtPrs->text().toUInt();
            qDebug()<<"pro_seg:"<<ui->leCan1BtPrs->text();
            sample.phase_seg1 = ui->leCan1BtPs1->text().toUInt();
            sample.phase_seg2 = ui->leCan1BtPs2->text().toUInt();
            sample.preDivider = ui->leCan1BtBrp->text().toUInt();
            sample.rJumpwidth = ui->leCan1BtSjw->text().toUInt();
            ret = SetCanSamplePoint(rChnName.toLatin1().data(),
                                      &sample,
                                      1,
                                      0);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        }
    }
    //4.设置fd和brs的enable
    {
        quint8 fdEnable = ui->checkBox_enableCanFD->isChecked();
        ret = SetCanfdOption(rChnName.toLatin1().data(),fdEnable,false);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;

    }
    //5.设置CAN FD的波特率和采样点参数
    if(ui->checkBox_enableCanFD->isChecked())
    {
        if(ui->rbCan1FDRatePdv->isChecked()) //pre-define
        {
            quint64 baudrate = ui->fdDataFreq1->currentData().toULongLong();
            ret = SetCanDataBaudrate(rChnName.toLatin1().data(),
                                       baudrate);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        }
        else
        {
            SamplePoint sample;
            memset(&sample,0,sizeof(sample));
            sample.baudrate = ui->fdDataFreq1->currentData().toULongLong();
            sample.sample = ui->leCan1FDBtSpt->currentData().toFloat();
            sample.pro_seg = ui->leCan1FDBtPrs->text().toUInt();
            sample.phase_seg1 = ui->leCan1FDBtPs1->text().toUInt();
            sample.phase_seg2 = ui->leCan1FDBtPs2->text().toUInt();
            sample.preDivider = ui->leCan1FDBtBrp->text().toUInt();
            sample.rJumpwidth = ui->leCan1FDBtSjw->text().toUInt();
            ret = SetCanSamplePoint(rChnName.toLatin1().data(),
                                      &sample,
                                      1,
                                      1);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        }
    }
}

void DeviceConfig::initCanPage()
{
    QList<QPair<QString,CAN_Baudrate>> listStrRate;
    listStrRate
            << qMakePair(QString("50K"),BAUDRATE_50000)
            << qMakePair(QString("100K"),BAUDRATE_100000)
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
    }

    QButtonGroup *stdBtnGroup = new QButtonGroup(this);
    stdBtnGroup->addButton(ui->rbCan1StdRatePdv, 0);
    stdBtnGroup->addButton(ui->rbCan1StdRateCtv, 1);
    //    connect(stdBtnGroup,QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),[&](QAbstractButton *btn){
    //        bool enable = (ui->rbCan1StdRateCtv == btn);
    //        ui->groupBox1->setEnabled(enable);
    //    });//yls
    ui->rbCan1StdRatePdv->click();

    QButtonGroup *fdBtnGroup = new QButtonGroup(this);
    fdBtnGroup->addButton(ui->rbCan1FDRatePdv, 0);
    fdBtnGroup->addButton(ui->rbCan1FDRateCtv, 1);
    //    connect(fdBtnGroup,QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),[&](QAbstractButton *btn){
    //        bool enable = (ui->rbCan1FDRateCtv == btn);
    //        ui->groupBox->setEnabled(enable);
    //    });//yls
    ui->rbCan1FDRatePdv->click();
}

void DeviceConfig::queryLinSettings(int chnIdx)
{
    on_pbLIN1SSTDeleteAll_clicked();
    ui->linGroupBox->setEnabled(false);
    const QString vChnName = QString("LIN-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;
    char devNames[255];
    int ret=GetDeviceNameByChn(rChnName.toLatin1().data(),devNames,255);
    QString deviceName(devNames);
    if(!ret)
        ui->linGroupBox->setTitle(deviceName+":"+rChnName);
    else
    {
        ui->linGroupBox->setTitle(vChnName);
        return;
    }

    ui->linGroupBox->setEnabled(true);
    //1.获取lin版本
    {
        quint8 version = 0;
        ret = GetLinVersion(rChnName.toLatin1().data(),&version);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        ui->linVersion1->setCurrentIndex(static_cast<int>(version));
    }
    //2.获取波特率
    {
        quint16 rate = 0;
        ret = GetLinBaudrate(rChnName.toLatin1().data(),&rate);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret << rate;
        ui->linSpeed1->setText(QString::number(rate));
    }
    //3.获取slave的配置
    {
        quint8 ids[kLinMsgMaxRow] = {0};
        quint8 idNum = kLinMsgMaxRow;
        ret = GetSlaveIds(rChnName.toLatin1().data(),
                            ids,
                            &idNum,
                            1);
        if(ret != SUCCESS) return;
        for(int i =0;i<idNum;++i)
        {
            quint8 id = ids[i];
            quint8 enable = 0;
            quint8 autoChecksum = 0;
            quint8 data[16] = {0};
            quint8 dataLen = 16;
            ret = GetSlaveDataById(rChnName.toLatin1().data(),
                                     id,
                                     &enable,
                                     &autoChecksum,
                                     data,
                                     &dataLen,
                                     1);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;
            getPackageCb(ui->tblLIN1SST->cellWidget(i,0))->setChecked(enable);
            ui->tblLIN1SST->item(i,1)->setText(QString::number(id,16));
            auto dataArray{QByteArray((char*)data,dataLen)};
            if(!autoChecksum)
            {
                auto userChecksumData{dataArray.right(1)};
                dataArray.chop(1);
                auto checksumLineEdit{(QLineEdit*)ui->tblLIN1SST->cellWidget(i,4)};
                checksumLineEdit->setText(userChecksumData.toHex());
            }
            ui->tblLIN1SST->item(i,2)->setText(dataArray.toHex());
            getPackageCb(ui->tblLIN1SST->cellWidget(i,3))->setChecked(!autoChecksum);
        }
    }
}

void DeviceConfig::configureLinSettings()
{
    if(!ui->linGroupBox->isEnabled()) return;
    auto list=ui->linGroupBox->title().split(":");
    if(list.size()<2)
        return;
    const QString rChnName = list.at(1);
    if(rChnName.isEmpty()) return;

    int ret = 0;
    //1.设置lin版本
    {
        quint8 version = ui->linVersion1->currentIndex();
        ret = SetLinVersion(rChnName.toLatin1().data(),version);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
    //2.设置波特率
    {
        bool ok = false;
        quint16 rate = ui->linSpeed1->text().toUInt(&ok);
        if(!ok) rate = 19200;
        ret = SetLinBaudrate(rChnName.toLatin1().data(),rate);
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
    //3.设置slave的配置
    {
        ret = ClearLinSlaveData(rChnName.toLatin1().data(),0xff,1);
        for(int i =0;i<kLinMsgMaxRow;++i)
        {
            //需要修改，全行都不能为空
            QString idStr = ui->tblLIN1SST->item(i,1)->text();
            if(idStr.isEmpty()) continue;
            quint8 id = ui->tblLIN1SST->item(i,1)->text().toUInt(nullptr,16);
            QString dataStr = ui->tblLIN1SST->item(i,2)->text();
            dataStr.remove(' ');
            quint8 userChecksum = getPackageCb(ui->tblLIN1SST->cellWidget(i,3))->isChecked();
            auto checksumData{(QLineEdit*)ui->tblLIN1SST->cellWidget(i,4)};
            if(userChecksum)
            {
                dataStr.append(checksumData->text());
            }
            QByteArray dataBa = QByteArray::fromHex(dataStr.toUtf8());
            quint8 dataLen = dataBa.size();
            quint8 enable = getPackageCb(ui->tblLIN1SST->cellWidget(i,0))->isChecked();
            ret = SetLinSlaveData(rChnName.toLatin1().data(),
                                    id,
                                    (quint8*)dataBa.data(),
                                    dataLen,
                                    !userChecksum,
                                    1);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;

            ret = EnableLinSlaveData(rChnName.toLatin1().data(),
                                       id,
                                       enable,
                                       1);
            if(ret != SUCCESS) qDebug() << __LINE__ << ret;
        }
    }
}

void DeviceConfig::initLinPage()
{
    ui->tblLIN1SST->setRowCount(kLinMsgMaxRow);
    QVector<int> widths = { 56,56,400,100,80 };
    for(int i =0;i<widths.size();++i)
    {
        ui->tblLIN1SST->setColumnWidth(i,widths[i]);
    }
    ui->tblLIN1SST->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                  "QTableCornerButton::section{background:#C6C6C6;}");

    for(int i =0;i<kLinMsgMaxRow;++i)
    {
        QCheckBox *enableCb = new QCheckBox;
        QTableWidgetItem *idItem = new QTableWidgetItem;
        idItem->setTextAlignment(Qt::AlignCenter);
        QCheckBox *checksumCb = new QCheckBox;
        QTableWidgetItem *dataItem = new QTableWidgetItem;
        auto checksumData{new QLineEdit};
        checksumData->setEnabled(false);
        // 创建正则表达式，匹配两位的十六进制数
        QRegExp hexRx("^[0-9A-Fa-f]{0,2}$");
        QRegExpValidator *validator = new QRegExpValidator(hexRx, checksumData);
        checksumData->setValidator(validator);
        connect(checksumCb,&QCheckBox::stateChanged,[checksumData](int state){
            if(state==(int)Qt::Unchecked)
            {
                checksumData->setEnabled(false);
            }
            else if(state==(int)Qt::Checked)
            {
                checksumData->setEnabled(true);
                if(checksumData->text().isEmpty())
                {
                    checksumData->setText("00");
                }
            }
        });

        ui->tblLIN1SST->setCellWidget(i,0,packageCb(enableCb));
        ui->tblLIN1SST->setItem(i,1,idItem);
        ui->tblLIN1SST->setItem(i,2,dataItem);
        ui->tblLIN1SST->setCellWidget(i,3,packageCb(checksumCb));
        ui->tblLIN1SST->setCellWidget(i,4,checksumData);
    }
}

void DeviceConfig::queryFxrSettings(int chnIdx)
{
    const QString vChnName = QString("FlexRay-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;
    if(ui->comboBox_2->currentIndex()!=0)
    {
        c_int8_t isEnableFlexRayChannel2{-1};
        auto ret{GetInsideAssistNodeEnable(rChnName.toLatin1().data(),&isEnableFlexRayChannel2)};
        if(ret!=0)
        {
            ui->checkBox_isEnableFlexRayChannel2->setChecked(false);
            QMessageBox::information(this,tr("Information"),tr("Get FlexRay Channel-2 state failed!!!\nError code：%1").arg(ret));
            return;
        }
        else
        {
            ui->checkBox_isEnableFlexRayChannel2->setChecked(isEnableFlexRayChannel2);
        }
    }
    ui->fxrGroupBox->setEnabled(false);
    char deviceNames[255];
    int ret=GetDeviceNameByChn(rChnName.toLatin1().data(),deviceNames,255);
    QString deviceName(deviceNames);
    if(!ret)
        ui->fxrGroupBox->setTitle(deviceName+":"+rChnName);
    else
    {
        ui->fxrGroupBox->setTitle(vChnName);
        return;
    }
    ui->cbFR1DbName->clear();
    ui->cbFR1Controller->clear();
    bool isMaster = (ui->comboBox_2->currentIndex()==0);
    //加载下位机49个参数
    auto parameterVec = queryFxrCfHelper(rChnName,isMaster);
    if(parameterVec.size() == 49)
    {
        for(int i =0;i<parameterVec.size();++i)
        {

            ui->tblFR1Protocol->item(i,1)->setText(parameterVec[i]);
        }
    }

    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(vChnName);
        ui->ckIsFR1DbUsed->setEnabled(true);
        if(!AutosarArxmlHandle)
        {
            ui->ckIsFR1DbUsed->setEnabled(false);
            ui->ckIsFR1DbUsed->setChecked(false);
            return;
        }

        auto objCluster=AutosarArxmlHandle->getFirstFlexrayCluster();
        if(!objCluster)
        {
            ui->ckIsFR1DbUsed->setEnabled(false);
            ui->ckIsFR1DbUsed->setChecked(false);
            return;
        }
        ui->cbFR1DbName->addItem(objCluster->shortName.data());
        QStringList valueList;
        auto flexrayEcus=AutosarArxmlHandle->getEcuFlexrayMap();
        for(const auto &flexrayEcu:flexrayEcus)
        {
            if(!flexrayEcu.second->flexrayControllerPtr)
                continue;
            valueList<<flexrayEcu.second->flexrayControllerPtr->shortName.data();
        }
        for(const auto &ecu:valueList)
        {
            ui->cbFR1Controller->addItem(ecu,QVariant::fromValue(ecu));
        }
        ui->cbFR1Controller->setCurrentText(getFxrControllerText(vChnName,isMaster));
    }
    else
    {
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
                    //排序
                    auto valuesList = fxrChannel->m_ecus.values();
                    std::sort(valuesList.begin(),valuesList.end(),[](ASAM::FIBEX::FBEcu *l,ASAM::FIBEX::FBEcu *r){
                        return l->name() < r->name();
                    });
                    for(const auto &ecu : valuesList)
                    {
                        ui->cbFR1Controller->addItem(ecu->name(),QVariant::fromValue(ecu));
                    }
                    //此处还需要设置下标，值由下位机提供
                    ui->cbFR1Controller->setCurrentText(getFxrControllerText(vChnName,isMaster));
                }
            }
        }
        else
        {
            ui->ckIsFR1DbUsed->setEnabled(false);
            ui->ckIsFR1DbUsed->setChecked(false);
        }
    }
    //加载ComboBox(Database和Controll)和数据库49个参数

    ui->fxrGroupBox->setEnabled(true);
}

void DeviceConfig::configureFxrSettings()
{
    if(ui->fxrGroupBox->title().split(":").size()<2)
        return;
    if(!ui->fxrGroupBox->isEnabled()) return;
    bool isMaster = (ui->comboBox_2->currentIndex()==0);

    const QString rChnName = ui->fxrGroupBox->title().split(":")[1];
    if(rChnName.isEmpty()) return;

    int ret = 0;
    //配置49个参数
    bool useDb = ui->ckIsFR1DbUsed->isEnabled() && ui->ckIsFR1DbUsed->isChecked();
    const int fxrCol = useDb ? kFTDatabase : kFTCustom;
    for(int i =0;i<g_frClusterItemInfos.size();++i)
    {

        QByteArray cmd = buildFxrCmdSetParam(i<24,g_frClusterItemInfos[i].sn,ui->tblFR1Protocol->item(i,fxrCol)->text().toInt(),isMaster);
        ret = SendChnSetCmd(rChnName.toLatin1().data(),
                              (quint8*)cmd.data(),
                              cmd.size());
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
    //记录controller
    setFxrControllerText(rChnName,isMaster);
}

void DeviceConfig::initFxrPage()
{
    ui->checkBox_isEnableFlexRayChannel2->hide();
    QVector<int> colWidths = {180,70,70,125};
    for(int i =0;i<colWidths.size();++i)
    {
        ui->tblFR1Protocol->setColumnWidth(i,colWidths[i]);
    }
    ui->tblFR1Protocol->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                      "QTableCornerButton::section{background:#C6C6C6;}");

    const int rowCount = g_frClusterItemInfos.size();
    const int colCount = kFTCount;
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
            if(j!=kFTCustom) item->setFlags(item->flags() & (~Qt::ItemIsEditable));
            ui->tblFR1Protocol->setItem(i,j,item);
        }
    }
}

//用于请求下位机配置的49个参数
QVector<QString> DeviceConfig::queryFxrCfHelper(const QString &rChnName,bool isMaster)
{
    QVector<QString> parameterVec;
    QByteArray cmd1;
    if(!isMaster)
    {
        cmd1.append(0xEE);
        cmd1.append(0xE4);
    }
    cmd1.append(0x03);
    cmd1.append((quint8)0x00);

    QByteArray cmd2;
    if(!isMaster)
    {
        cmd2.append(0xEE);
        cmd2.append(0xE4);
    }
    cmd2.append(0x03);
    cmd2.append(0x01);

    quint8 response[1024] = {0};
    quint32 responseLen = 1024;
    int ret = 0;
    //两次分别返回长度：33和41,两次的参数分别24，25
    ret = SendChnSetCmdWaitResponse(rChnName.toLatin1().data(),
                                      (quint8*)cmd1.data(),
                                      cmd1.size(),
                                      response,
                                      &responseLen,
                                      1000);
    if(ret != SUCCESS) qDebug() << ret << "," << responseLen;
    QByteArray rsp((char*)response,responseLen);
    if(isMaster)
        rsp.remove(0,1);
    else
        rsp.remove(0,3);
    parameterVec << parseFxrClusterRspParam(rsp);


    memset(response,0,sizeof(response));
    responseLen = 1024;
    ret = SendChnSetCmdWaitResponse(rChnName.toLatin1().data(),
                                      (quint8*)cmd2.data(),
                                      cmd2.size(),
                                      response,
                                      &responseLen,
                                      1000);
    if(ret != SUCCESS) qDebug() << ret << "," << responseLen;
    rsp=QByteArray((char*)response,responseLen);
    if(isMaster)
        rsp.remove(0,1);
    else
        rsp.remove(0,3);
    parameterVec << parseFxrNodeRspParam(rsp);

    return parameterVec;
}

//用于请求数据库的49个参数
void DeviceConfig::queryFxrDbHelper(const QString &vChnName)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto ecuList=AutosarArxmlHandle->getEcuFlexrayMap();
        if(!ecuList.size())
            return;
        auto objEcu=ecuList.begin()->second;
        QVector<QString> parameterVec(49);
        if(objEcu->flexrayClusterParaInfoPtr)
        {
            auto flexrayClusterParaInfoPtr=objEcu->flexrayClusterParaInfoPtr;
            parameterVec[0]=QString::number(flexrayClusterParaInfoPtr->m_coldStartAttempts);
            parameterVec[1]=QString::number(flexrayClusterParaInfoPtr->m_actionPointOffset);
            parameterVec[2]=QString::number(flexrayClusterParaInfoPtr->m_casRxLowMax);
            parameterVec[3]=QString::number(flexrayClusterParaInfoPtr->m_dynamicSlotIdlePhase);
            parameterVec[4]=QString::number(flexrayClusterParaInfoPtr->m_minislotDuration);
            parameterVec[5]=QString::number(flexrayClusterParaInfoPtr->m_minislotActionPointOffset);
            parameterVec[6]=QString::number(flexrayClusterParaInfoPtr->m_staticSlotDuration);
            parameterVec[7]=QString::number(flexrayClusterParaInfoPtr->m_symbolWindow);
            parameterVec[8]=QString::number(flexrayClusterParaInfoPtr->m_transStartSeqDuration);
            parameterVec[9]=QString::number(flexrayClusterParaInfoPtr->m_wakeUpRxIdle);
            parameterVec[10]=QString::number(flexrayClusterParaInfoPtr->m_wakeRxLow);
            parameterVec[11]=QString::number(flexrayClusterParaInfoPtr->m_wakeUpRxWindow);
            parameterVec[12]=QString::number(flexrayClusterParaInfoPtr->m_wakeUpTxIdle);
            parameterVec[13]=QString::number(flexrayClusterParaInfoPtr->m_wakeUpTxActive);
            parameterVec[14]=QString::number(flexrayClusterParaInfoPtr->m_listenNoise);
            parameterVec[15]=QString::number(flexrayClusterParaInfoPtr->m_macroPerCycle);
            parameterVec[16]=QString::number(flexrayClusterParaInfoPtr->m_maxWithoutClockCorrectionFatal);
            parameterVec[17]=QString::number(flexrayClusterParaInfoPtr->m_maxWithoutClockCorrectionPassive);
            parameterVec[18]=QString::number(flexrayClusterParaInfoPtr->m_numberOfMinislots);
            parameterVec[19]=QString::number(flexrayClusterParaInfoPtr->m_numberOfStaticSlots);
            parameterVec[20]=QString::number(flexrayClusterParaInfoPtr->m_offsetCorrectionStart);
            parameterVec[21]=QString::number(flexrayClusterParaInfoPtr->m_payloadLengthStatic);
            parameterVec[22]=QString::number(flexrayClusterParaInfoPtr->m_syncFrameIdCountMax);
            parameterVec[23]=QString::number(flexrayClusterParaInfoPtr->m_networkMVL);
        }
        if(objEcu->flexrayControllerPtr)
        {
            auto flexrayControllerPtr=objEcu->flexrayControllerPtr;
            parameterVec[24] = QString::number(flexrayControllerPtr->m_allowHaltDueToClock);
            parameterVec[25] = QString::number(flexrayControllerPtr->m_allowPassiveToActive);
            parameterVec[26] = QString::number(flexrayControllerPtr->m_acceptedStartupRange);
            parameterVec[27] = QString::number(flexrayControllerPtr->m_clusterDriftDamping);
            parameterVec[28] = QString::number(flexrayControllerPtr->m_decodingCorrection);
            parameterVec[29] = QString::number(flexrayControllerPtr->m_delayCompensatiion_a);
            parameterVec[30] = QString::number(flexrayControllerPtr->m_delaycompensation_b);
            parameterVec[31] = QString::number(flexrayControllerPtr->m_listenTimeout);
            parameterVec[32] = QString::number(flexrayControllerPtr->m_externOffsetCorrection);
            parameterVec[33] = QString::number(flexrayControllerPtr->m_externRateCorrection);
            parameterVec[34] = QString::number(flexrayControllerPtr->m_keySlotId);
            parameterVec[35] = QString::number(flexrayControllerPtr->m_keySlotUsedForSync);
            parameterVec[36] = QString::number(flexrayControllerPtr->m_keySlotUsedForStartUp);
            parameterVec[37] = QString::number(flexrayControllerPtr->m_latestTx);
            parameterVec[38] = QString::number(flexrayControllerPtr->m_macroInitialOffset_a);
            parameterVec[39] = QString::number(flexrayControllerPtr->m_macroInitialOffset_b);
            parameterVec[40] = QString::number(flexrayControllerPtr->m_microInitialOffset_a);
            parameterVec[41] = QString::number(flexrayControllerPtr->m_microInitialOffset_b);
            parameterVec[42] = QString::number(flexrayControllerPtr->m_microPerCycle);
            parameterVec[43] = QString::number(flexrayControllerPtr->m_offsetCorrectionOut);
            parameterVec[44] = QString::number(flexrayControllerPtr->m_rateCorrectionOut);
            parameterVec[45] = QString::number(flexrayControllerPtr->m_keySlotUsedForStartUp); // ?
            //parameterVec[46];
            parameterVec[47] = QString::number(flexrayControllerPtr->m_wakeUpPattern);
            parameterVec[48] = QString::number(flexrayControllerPtr->m_maximumDynamicPayloadLength);
        }
        parameterVec[46] = QString::number(objEcu->wakeUpChannel);
        if(!parameterVec[34].toUInt()||parameterVec[35].toUInt()||!parameterVec[36].toUInt())
            QMessageBox::warning(this,tr("waring"),tr("The parameter in the database is incorrect. Please check it.(row: 35 36 37)"));
        for(int i =0;i<parameterVec.size();++i)
        {
            ui->tblFR1Protocol->item(i,2)->setText(parameterVec[i]);
        }
    }
    else
    {
        const ASAM::FIBEX::FBCluster *cluster = nullptr;
        ASAM::FIBEX::FRControllerType *controller = nullptr;
        ASAM::FIBEX::FRConnectorType *connector = nullptr;

        auto *fxrFile = AppSingleton<DataBaseManager>::instance().getFibexHandle(vChnName);
        if(fxrFile)
        {
            cluster = fxrFile->fibex()->getFirstCluster();
            if(cluster)
            {
                if(ui->cbFR1Controller->count())
                {
                    ASAM::FIBEX::FBEcu *ecu = ui->cbFR1Controller->currentData().value<ASAM::FIBEX::FBEcu *>();
                    if(ecu && ecu->m_fxEcu)
                    {
                        if(ecu->m_fxEcu->m_controllers.count()) controller = ecu->m_fxEcu->m_controllers.values().at(0);
                        if(ecu->m_fxEcu->m_connectors.count()) connector = ecu->m_fxEcu->m_connectors.values().at(0);
                    }
                }
            }
        }

        QVector<QString> parameterVec(49);
        if(cluster && cluster->m_frCluster)
        {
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
        }
        if(controller)
        {
            parameterVec[24] = QString::number(controller->m_allowHaltDueToClock);
            parameterVec[25] = QString::number(controller->m_allowPassiveToActive);
            parameterVec[26] = QString::number(controller->m_acceptedStartupRange);
            parameterVec[27] = QString::number(controller->m_clusterDriftDamping);
            parameterVec[28] = QString::number(controller->m_decodingCorrection);
            parameterVec[29] = QString::number(controller->m_delayCompensationA);
            parameterVec[30] = QString::number(controller->m_delayCompensationB);
            parameterVec[31] = QString::number(controller->m_listenTimeout);
            parameterVec[32] = QString::number(controller->m_externOffsetCorrection);
            parameterVec[33] = QString::number(controller->m_externRateCorrection);
            parameterVec[34] = QString::number(controller->m_keySlotUsage.m_keySlotId);
            parameterVec[35] = QString::number(controller->m_keySlotUsage.m_keySlotUsage == ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::STARTUP_SYNC?1:0);
            parameterVec[36] = QString::number(controller->m_keySlotUsage.m_keySlotUsage != ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::NONE?1:0);
            parameterVec[37] = QString::number(controller->m_latestTx);
            parameterVec[38] = QString::number(controller->m_macroInitialOffsetA);
            parameterVec[39] = QString::number(controller->m_macroInitialOffsetB);
            parameterVec[40] = QString::number(controller->m_microInitialOffsetA);
            parameterVec[41] = QString::number(controller->m_microInitialOffsetB);
            parameterVec[42] = QString::number(controller->m_microPerCycle);
            parameterVec[43] = QString::number(controller->m_offsetCorrectionOut);
            parameterVec[44] = QString::number(controller->m_rateCorrectionOut);
            parameterVec[45] = QString::number(controller->m_singleSlotEnabled);
            //parameterVec[46];
            parameterVec[47] = QString::number(controller->m_wakeUpPattern);
            parameterVec[48] = QString::number(controller->m_maxDynamicPayloadLength);
        }
        if(connector)
        {
            parameterVec[46] = QString::number(connector->m_wakeUpChannel);
        }

        for(int i =0;i<parameterVec.size();++i)
        {
            ui->tblFR1Protocol->item(i,2)->setText(parameterVec[i]);
        }
    }

}

QString DeviceConfig::getFxrControllerText(const QString &vChnName,bool isMaster)
{
    QString res;
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return res;

    int ret = 0;
    QByteArray cmd;
    if(!isMaster)
    {
        cmd.append(0xEE);
        cmd.append(0xE4);
    }
    cmd.append(0x13);
    quint8 response[1024] = {0};
    quint32 responseLen = 1024;
    ret = SendChnSetCmdWaitResponse(rChnName.toLatin1().data(),
                                      (quint8*)cmd.data(),
                                      cmd.size(),
                                      response,
                                      &responseLen,
                                      1000);
    if(ret != SUCCESS)
    {
        qDebug() << ret;
        return res;
    }
    int offset = isMaster ? 0 : 2;
    res = QString(QByteArray((char*)(response+offset),responseLen-offset));
    return res;
}

void DeviceConfig::setFxrControllerText(const QString &rChnName, bool isMaster)
{
    const QString text = ui->cbFR1Controller->currentText();
    if(text.isEmpty()) return;

    int ret = 0;
    QByteArray cmd;
    if(!isMaster)
    {
        cmd.append(0xEE);
        cmd.append(0xE4);
    }
    cmd.append(0x13);
    cmd.append(text.toUtf8());
    ret = SendChnSetCmd(rChnName.toLatin1().data(),
                          (quint8*)cmd.data(),
                          cmd.size());
    if(ret != SUCCESS) qDebug() << __LINE__ << ret;
}

void DeviceConfig::enableTheseWidget(bool enable)
{
    ui->leCan1BtSpt->setEnabled(enable);
    ui->btnCan1BtList->setEnabled(enable);
    ui->leCan1BtPrs->setEnabled(enable);
    ui->leCan1BtPs1->setEnabled(enable);
    ui->leCan1BtPs2->setEnabled(enable);
    ui->leCan1BtSjw->setEnabled(enable);
    ui->leCan1BtBrp->setEnabled(enable);

    ui->label_18->setEnabled(enable);
    ui->label_22->setEnabled(enable);
    ui->label_23->setEnabled(enable);
    ui->label_25->setEnabled(enable);
    ui->label_26->setEnabled(enable);
    ui->label_27->setEnabled(enable);
}

void DeviceConfig::enableTheseCanFdWidget(bool enable)
{
    ui->leCan1FDBtSpt->setEnabled(enable);
    ui->btnCan1FDBtList->setEnabled(enable);
    ui->leCan1FDBtPrs->setEnabled(enable);
    ui->leCan1FDBtPs1->setEnabled(enable);
    ui->leCan1FDBtPs2->setEnabled(enable);
    ui->leCan1FDBtSjw->setEnabled(enable);
    ui->leCan1FDBtBrp->setEnabled(enable);

    ui->label_44->setEnabled(enable);
    ui->label_38->setEnabled(enable);
    ui->label_39->setEnabled(enable);
    ui->label_45->setEnabled(enable);
    ui->label_46->setEnabled(enable);
    ui->label_37->setEnabled(enable);
}

void DeviceConfig::queryEthSettings(int chnIdx)
{    
    const QString vChnName = QString("Ethernet-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    ui->ethnetSet->setEnabled(!rChnName.isEmpty());
    if(rChnName.isEmpty()) return;
    m_rChnName = rChnName;
    /// @date: 2024.07.22 change by mahg
    /// @brief:添加显示本机的和下位机匹配的ip地址
    /// @date: 2024.09.12 change by mahg
    /// @brief:取消此信息的显示
    //    char devName[127];
    //    int ret=wbGetDeviceNameByChn(rChnName.toLatin1().data(),devName,127);
    //    if(ret!=SUCCESS)
    //        return;
    //    c_uint32_t devip = 0;
    //    c_uint32_t devmask = 0;
    //    c_uint32_t gatework = 0;
    //    ret = wbGetIpSettings(devName,&devip,&devmask,&gatework);
    //    QString devIpStr;
    //    for(int i=24;i>0;i-=8)
    //    {
    //      if(!devIpStr.isEmpty())
    //         devIpStr.append(".");
    //      devIpStr.append(QString::number((devip>>i)&0xff));
    //    }

    //    QHostInfo info = QHostInfo::fromName(QHostInfo::localHostName());
    //    auto addresses=info.addresses();
    //    foreach (auto addr, addresses) {
    //       if(addr.toString().indexOf(devIpStr)==0)
    //       {
    //         ui->testerIp->setText(addr.toString());
    //         break;
    //       }
    //    }
    //===========================================
    c_int8_t devName[255] = {};
    int ret = GetDeviceNameByChn(rChnName.toLatin1().data(), devName, 255);
    if(ret != SUCCESS)
    {
        qDebug() << __LINE__ << ret;
        return;
    }
    char workMode;
    ret = GetEthDeviceWorkMode(QString(devName).toUtf8().constData(), &workMode);
    if(ret!=SUCCESS)
    {
        qDebug() << __LINE__ << ret;
        return;
    }
    if(!((workMode >= 0) && (workMode <= 2))) return;
    QString title;
    title = QString(devName)+":"+rChnName + "(" + tr("The current working mode : ") + tipInfo[workMode] + tr(". If you want to change the working mode, please go to the deviceSetting page.") + ")";
    ui->ethnetSet->setTitle(title);

    switch(workMode)
    {
    case 0:
    {
        //获取网关待测设备地址
        QStringList ipList, maskList;
        int ret = getDutAddressMask(rChnName, ipList, maskList);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        }
        if(ipList.size() != maskList.size()) return;
        int tabNum = ipList.size();
        if(tabNum > ui->tabWidget->count())
        {
            tabNum = ui->tabWidget->count();
        }
        gateWaySettingPageStateChange(tabNum);
        switch (tabNum)
        {
        case 8:
        {
            QString tmpStr = ipList[7];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_37->setText(tmpList[0]);
            ui->le_TestIp1_38->setText(tmpList[1]);
            ui->le_TestIp1_39->setText(tmpList[2]);
            ui->le_TestIp1_40->setText(tmpList[3]);
            tmpStr = maskList[7];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_37->setText(tmpList[0]);
            ui->lineMask_38->setText(tmpList[1]);
            ui->lineMask_39->setText(tmpList[2]);
            ui->lineMask_40->setText(tmpList[3]);
        }
        case 7:
        {
            QString tmpStr = ipList[6];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_33->setText(tmpList[0]);
            ui->le_TestIp1_34->setText(tmpList[1]);
            ui->le_TestIp1_35->setText(tmpList[2]);
            ui->le_TestIp1_36->setText(tmpList[3]);
            tmpStr = maskList[6];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_33->setText(tmpList[0]);
            ui->lineMask_34->setText(tmpList[1]);
            ui->lineMask_35->setText(tmpList[2]);
            ui->lineMask_36->setText(tmpList[3]);
        }
        case 6:
        {
            QString tmpStr = ipList[5];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_21->setText(tmpList[0]);
            ui->le_TestIp1_22->setText(tmpList[1]);
            ui->le_TestIp1_23->setText(tmpList[2]);
            ui->le_TestIp1_24->setText(tmpList[3]);
            tmpStr = maskList[5];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_21->setText(tmpList[0]);
            ui->lineMask_22->setText(tmpList[1]);
            ui->lineMask_23->setText(tmpList[2]);
            ui->lineMask_24->setText(tmpList[3]);
        }
        case 5:
        {
            QString tmpStr = ipList[4];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_17->setText(tmpList[0]);
            ui->le_TestIp1_18->setText(tmpList[1]);
            ui->le_TestIp1_19->setText(tmpList[2]);
            ui->le_TestIp1_20->setText(tmpList[3]);
            tmpStr = maskList[4];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_17->setText(tmpList[0]);
            ui->lineMask_18->setText(tmpList[1]);
            ui->lineMask_19->setText(tmpList[2]);
            ui->lineMask_20->setText(tmpList[3]);
        }
        case 4:
        {
            QString tmpStr = ipList[3];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_13->setText(tmpList[0]);
            ui->le_TestIp1_14->setText(tmpList[1]);
            ui->le_TestIp1_15->setText(tmpList[2]);
            ui->le_TestIp1_16->setText(tmpList[3]);
            tmpStr = maskList[3];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_13->setText(tmpList[0]);
            ui->lineMask_14->setText(tmpList[1]);
            ui->lineMask_15->setText(tmpList[2]);
            ui->lineMask_16->setText(tmpList[3]);
        }
        case 3:
        {
            QString tmpStr = ipList[2];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_9->setText(tmpList[0]);
            ui->le_TestIp1_10->setText(tmpList[1]);
            ui->le_TestIp1_11->setText(tmpList[2]);
            ui->le_TestIp1_12->setText(tmpList[3]);
            tmpStr = maskList[2];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_9->setText(tmpList[0]);
            ui->lineMask_10->setText(tmpList[1]);
            ui->lineMask_11->setText(tmpList[2]);
            ui->lineMask_12->setText(tmpList[3]);
        }
        case 2:
        {
            QString tmpStr = ipList[1];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1_5->setText(tmpList[0]);
            ui->le_TestIp1_6->setText(tmpList[1]);
            ui->le_TestIp1_7->setText(tmpList[2]);
            ui->le_TestIp1_8->setText(tmpList[3]);
            tmpStr = maskList[1];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask_5->setText(tmpList[0]);
            ui->lineMask_6->setText(tmpList[1]);
            ui->lineMask_7->setText(tmpList[2]);
            ui->lineMask_8->setText(tmpList[3]);
        }
        case 1:
        {
            QString tmpStr = ipList[0];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->le_TestIp1->setText(tmpList[0]);
            ui->le_TestIp1_2->setText(tmpList[1]);
            ui->le_TestIp1_3->setText(tmpList[2]);
            ui->le_TestIp1_4->setText(tmpList[3]);
            tmpStr = maskList[0];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineMask->setText(tmpList[0]);
            ui->lineMask_2->setText(tmpList[1]);
            ui->lineMask_3->setText(tmpList[2]);
            ui->lineMask_4->setText(tmpList[3]);
            break;
        }
        default:
            break;
        }


        //获取SpecifyIp,IpV4
        ret = getSpecifyIpV4Address(rChnName.toLatin1().constData(), ipList);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        }
        switch (tabNum)
        {
        case 8:
        {
            QString tmpStr = ipList[7];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_37->setText(tmpList[0]);
            ui->lineSpeciIp_38->setText(tmpList[1]);
            ui->lineSpeciIp_39->setText(tmpList[2]);
            ui->lineSpeciIp_40->setText(tmpList[3]);

        }
        case 7:
        {
            QString tmpStr = ipList[6];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_33->setText(tmpList[0]);
            ui->lineSpeciIp_34->setText(tmpList[1]);
            ui->lineSpeciIp_35->setText(tmpList[2]);
            ui->lineSpeciIp_36->setText(tmpList[3]);

        }
        case 6:
        {
            QString tmpStr = ipList[5];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_21->setText(tmpList[0]);
            ui->lineSpeciIp_22->setText(tmpList[1]);
            ui->lineSpeciIp_23->setText(tmpList[2]);
            ui->lineSpeciIp_24->setText(tmpList[3]);

        }
        case 5:
        {
            QString tmpStr = ipList[4];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_17->setText(tmpList[0]);
            ui->lineSpeciIp_18->setText(tmpList[1]);
            ui->lineSpeciIp_19->setText(tmpList[2]);
            ui->lineSpeciIp_20->setText(tmpList[3]);

        }
        case 4:
        {
            QString tmpStr = ipList[3];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_13->setText(tmpList[0]);
            ui->lineSpeciIp_14->setText(tmpList[1]);
            ui->lineSpeciIp_15->setText(tmpList[2]);
            ui->lineSpeciIp_16->setText(tmpList[3]);
        }
        case 3:
        {
            QString tmpStr = ipList[2];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_9->setText(tmpList[0]);
            ui->lineSpeciIp_10->setText(tmpList[1]);
            ui->lineSpeciIp_11->setText(tmpList[2]);
            ui->lineSpeciIp_12->setText(tmpList[3]);
        }
        case 2:
        {
            QString tmpStr = ipList[1];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_5->setText(tmpList[0]);
            ui->lineSpeciIp_6->setText(tmpList[1]);
            ui->lineSpeciIp_7->setText(tmpList[2]);
            ui->lineSpeciIp_8->setText(tmpList[3]);
        }
        case 1:
        {
            QString tmpStr = ipList[0];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineSpeciIp_1->setText(tmpList[0]);
            ui->lineSpeciIp_2->setText(tmpList[1]);
            ui->lineSpeciIp_3->setText(tmpList[2]);
            ui->lineSpeciIp_4->setText(tmpList[3]);
            break;
        }
        default:
            break;
        }

        //获取ECUIPV6地址
        QStringList DutIpList;
        QList<c_int8_t> v6MaskList;
        QStringList specifyIpList;
        QStringList lanIpv6List;
        ret = getTargetEcuIpv6(rChnName, DutIpList, v6MaskList);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        };
        int tabNumV6 = DutIpList.size();
        if(tabNumV6 > ui->tabWidget_4->count())
        {
            tabNumV6 = ui->tabWidget_4->count();
        }
        ret = getSpecifyIPv6Address(rChnName, specifyIpList);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        };
        ret = getEthChnLanIpv6(rChnName, lanIpv6List);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        };
        QList<unsigned short> v6VlanIdList;
        ret = getEcuVlanIdIpv6(rChnName, v6VlanIdList);
        if(ret!=SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        };
        if(v6VlanIdList.size() != tabNumV6) return;
        if((tabNumV6 != v6MaskList.size()) || (tabNumV6 != specifyIpList.size()) || (tabNumV6 != lanIpv6List.size()))
            return;
        gateWaySettingPageStateChangeIpv6(tabNumV6);
        switch (tabNumV6)
        {
        case 8:
        {
            ui->leDutIpv6_8->setText(DutIpList[7]);
            ui->spPrefix_8->setValue(v6MaskList[7]);
            ui->lineIpV6Specfy_8->setText(specifyIpList[7]);
            ui->leInterfaceIpv6_8->setText(lanIpv6List[7]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_8,ui->sp_VlanIpv6_8,v6VlanIdList[7]);
        }
        case 7:
        {
            ui->leDutIpv6_7->setText(DutIpList[6]);
            ui->spPrefix_7->setValue(v6MaskList[6]);
            ui->lineIpV6Specfy_7->setText(specifyIpList[6]);
            ui->leInterfaceIpv6_7->setText(lanIpv6List[6]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_7,ui->sp_VlanIpv6_7,v6VlanIdList[6]);
        }
        case 6:
        {
            ui->leDutIpv6_6->setText(DutIpList[5]);
            ui->spPrefix_6->setValue(v6MaskList[5]);
            ui->lineIpV6Specfy_6->setText(specifyIpList[5]);
            ui->leInterfaceIpv6_6->setText(lanIpv6List[5]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_6,ui->sp_VlanIpv6_6,v6VlanIdList[5]);
        }
        case 5:
        {
            ui->leDutIpv6_5->setText(DutIpList[4]);
            ui->spPrefix_5->setValue(v6MaskList[4]);
            ui->lineIpV6Specfy_5->setText(specifyIpList[4]);
            ui->leInterfaceIpv6_5->setText(lanIpv6List[4]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_5,ui->sp_VlanIpv6_5,v6VlanIdList[4]);
        }
        case 4:
        {
            ui->leDutIpv6_4->setText(DutIpList[3]);
            ui->spPrefix_4->setValue(v6MaskList[3]);
            ui->lineIpV6Specfy_4->setText(specifyIpList[3]);
            ui->leInterfaceIpv6_4->setText(lanIpv6List[3]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_4,ui->sp_VlanIpv6_4,v6VlanIdList[3]);
        }
        case 3:
        {
            ui->leDutIpv6_3->setText(DutIpList[2]);
            ui->spPrefix_3->setValue(v6MaskList[2]);
            ui->lineIpV6Specfy_3->setText(specifyIpList[2]);
            ui->leInterfaceIpv6_3->setText(lanIpv6List[2]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_3,ui->sp_VlanIpv6_3,v6VlanIdList[2]);
        }
        case 2:
        {
            ui->leDutIpv6_2->setText(DutIpList[1]);
            ui->spPrefix_2->setValue(v6MaskList[1]);
            ui->lineIpV6Specfy_2->setText(specifyIpList[1]);
            ui->leInterfaceIpv6_2->setText(lanIpv6List[1]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_2,ui->sp_VlanIpv6_2,v6VlanIdList[1]);
        }
        case 1:
        {
            ui->leDutIpv6_1->setText(DutIpList[0]);
            ui->spPrefix_1->setValue(v6MaskList[0]);
            ui->lineIpV6Specfy_1->setText(specifyIpList[0]);
            ui->leInterfaceIpv6_1->setText(lanIpv6List[0]);
            setSpinBoxState(ui->sp_gateway_ipv6_vlan_1,ui->sp_VlanIpv6_1,v6VlanIdList[0]);
            break;
        }
        default:
        {
            break;
        }
        }
        QString tmpStr;


        //获取接口的IP地址
        ret = getInterfaceIpv4(rChnName.toLatin1().constData(), ipList);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        };
        switch (tabNum)
        {
        case 8:
        {
            QString tmpStr = ipList[7];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_37->setText(tmpList[0]);
            ui->lineIp_38->setText(tmpList[1]);
            ui->lineIp_39->setText(tmpList[2]);
            ui->lineIp_40->setText(tmpList[3]);
        }
        case 7:
        {
            QString tmpStr = ipList[6];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_33->setText(tmpList[0]);
            ui->lineIp_34->setText(tmpList[1]);
            ui->lineIp_35->setText(tmpList[2]);
            ui->lineIp_36->setText(tmpList[3]);
        }
        case 6:
        {
            QString tmpStr = ipList[5];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_21->setText(tmpList[0]);
            ui->lineIp_22->setText(tmpList[1]);
            ui->lineIp_23->setText(tmpList[2]);
            ui->lineIp_24->setText(tmpList[3]);
        }
        case 5:
        {
            QString tmpStr = ipList[4];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_17->setText(tmpList[0]);
            ui->lineIp_18->setText(tmpList[1]);
            ui->lineIp_19->setText(tmpList[2]);
            ui->lineIp_20->setText(tmpList[3]);

        }
        case 4:
        {
            QString tmpStr = ipList[3];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_13->setText(tmpList[0]);
            ui->lineIp_14->setText(tmpList[1]);
            ui->lineIp_15->setText(tmpList[2]);
            ui->lineIp_16->setText(tmpList[3]);
        }
        case 3:
        {
            QString tmpStr = ipList[2];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_9->setText(tmpList[0]);
            ui->lineIp_10->setText(tmpList[1]);
            ui->lineIp_11->setText(tmpList[2]);
            ui->lineIp_12->setText(tmpList[3]);
        }
        case 2:
        {
            QString tmpStr = ipList[1];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp_5->setText(tmpList[0]);
            ui->lineIp_6->setText(tmpList[1]);
            ui->lineIp_7->setText(tmpList[2]);
            ui->lineIp_8->setText(tmpList[3]);
        }
        case 1:
        {
            QString tmpStr = ipList[0];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineIp->setText(tmpList[0]);
            ui->lineIp_2->setText(tmpList[1]);
            ui->lineIp_3->setText(tmpList[2]);
            ui->lineIp_4->setText(tmpList[3]);
        }
        default:
            break;
        }
        //获取VLAN
        QList<unsigned short> vlanIdList;
        ret = getEcuVlanId(rChnName, vlanIdList);
        if(ret!=SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        };
        switch (tabNum)
        {
        case 8:
        {
            setSpinBoxState(ui->sp_gatewayvlan_8,ui->spinBox_17,vlanIdList[7]);
        }
        case 7:
        {
            setSpinBoxState(ui->sp_gatewayvlan_7,ui->spinBox_16,vlanIdList[6]);
        }
        case 6:
        {
            setSpinBoxState(ui->sp_gatewayvlan_6,ui->spinBox_13,vlanIdList[5]);
        }
        case 5:
        {
            setSpinBoxState(ui->sp_gatewayvlan_5,ui->spinBox_12,vlanIdList[4]);
        }
        case 4:
        {
            setSpinBoxState(ui->sp_gatewayvlan_4,ui->spinBox_11,vlanIdList[3]);
        }
        case 3:
        {
            setSpinBoxState(ui->sp_gatewayvlan_3,ui->spinBox_9,vlanIdList[2]);
        }
        case 2:
        {
            setSpinBoxState(ui->sp_gatewayvlan_2,ui->spinBox_8,vlanIdList[1]);
        }
        case 1:
        {
            setSpinBoxState(ui->sp_gatewayvlan_1,ui->spinBox_7,vlanIdList[0]);
            break;
        }
        default:
            break;
        }

        //获取specified IPv4,IPv6地址
        //wbGetSpecifiedIpv4,wbGetSpecifiedIpv6
        {
            c_int32_t ip;

            int ret= GetTesterIpv4(rChnName.toLatin1().constData(),&ip);
            if(ret!=SUCCESS)
                return;
            // 将 ip 转换为四个字节
            quint8 ipPart1 = (ip >> 24) & 0xFF; // 高位字节
            quint8 ipPart2 = (ip >> 16) & 0xFF;
            quint8 ipPart3 = (ip >> 8) & 0xFF;
            quint8 ipPart4 = ip & 0xFF; // 低位字节

            QString ipStr = QString("%1.%2.%3.%4")
                    .arg(ipPart1)
                    .arg(ipPart2)
                    .arg(ipPart3)
                    .arg(ipPart4);

            ui->lineEdit_6->setText(QString::number(ipPart1));
            ui->lineEdit_8->setText(QString::number(ipPart2));
            ui->lineEdit_9->setText(QString::number(ipPart3));
            ui->lineEdit_10->setText(QString::number(ipPart4));

            c_int8_t ipv6[128] = {0};
            c_uint16_t len = sizeof (ipv6);
            ret = GetTesterIpv6(rChnName.toLatin1().constData(),ipv6,len);
            if(ret!=SUCCESS)
                return;
            ui->lineEdit_7->setText(QString(ipv6));
        }
        ui->stackedWidget_4->setCurrentIndex(0);
        break;
    }
    case 1:
    {
        c_int32_t ip;

        int ret= GetTesterIpv4(rChnName.toLatin1().constData(),&ip);
        if(ret!=SUCCESS)
            return;
        // 将 ip 转换为四个字节
        quint8 ipPart1 = (ip >> 24) & 0xFF; // 高位字节
        quint8 ipPart2 = (ip >> 16) & 0xFF;
        quint8 ipPart3 = (ip >> 8) & 0xFF;
        quint8 ipPart4 = ip & 0xFF; // 低位字节

        QString ipStr = QString("%1.%2.%3.%4")
                .arg(ipPart1)
                .arg(ipPart2)
                .arg(ipPart3)
                .arg(ipPart4);

        ui->leSwTesterIp_1->setText(QString::number(ipPart1));
        ui->leSwTesterIp_2->setText(QString::number(ipPart2));
        ui->leSwTesterIp_3->setText(QString::number(ipPart3));
        ui->leSwTesterIp_4->setText(QString::number(ipPart4));
        c_int8_t ipv6[128] = {0};
        c_uint16_t len = sizeof (ipv6);
        ret = GetTesterIpv6(rChnName.toLatin1().constData(),ipv6,len);
        if(ret!=SUCCESS)
            return;
        ui->leSwTesterIpv6->setText(QString(ipv6));
        QStringList ipList, maskList;
        QList<unsigned short> vlanIds;
        ret = getDutAddressMask(rChnName, ipList, maskList);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        }
        ret = getEcuVlanId(rChnName, vlanIds);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        }
        int tabNum = ipList.size();
        if(tabNum > ui->tabWidget_3->count())
        {
            tabNum = ui->tabWidget_3->count();
        }
        if((maskList.size() != tabNum) || (vlanIds.size() != tabNum))
        {
            return;
        }
        switchInterfaceSettingStateChange(tabNum);
        switch (tabNum)
        {
        case 8:
        {
            QString tmpStr = maskList[7];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_29->setText(tmpList[0]);
            ui->lineswMask_30->setText(tmpList[1]);
            ui->lineswMask_31->setText(tmpList[2]);
            ui->lineswMask_32->setText(tmpList[3]);
            tmpStr = ipList[7];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_29->setText(tmpList[0]);
            ui->lineswIp_30->setText(tmpList[1]);
            ui->lineswIp_31->setText(tmpList[2]);
            ui->lineswIp_32->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_8,ui->spinBoxsw_8,vlanIds[7]);
        }
        case 7:
        {
            QString tmpStr = maskList[6];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_25->setText(tmpList[0]);
            ui->lineswMask_26->setText(tmpList[1]);
            ui->lineswMask_27->setText(tmpList[2]);
            ui->lineswMask_28->setText(tmpList[3]);
            tmpStr = ipList[6];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_25->setText(tmpList[0]);
            ui->lineswIp_26->setText(tmpList[1]);
            ui->lineswIp_27->setText(tmpList[2]);
            ui->lineswIp_28->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_7,ui->spinBoxsw_7,vlanIds[6]);
        }
        case 6:
        {
            QString tmpStr = maskList[5];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_21->setText(tmpList[0]);
            ui->lineswMask_22->setText(tmpList[1]);
            ui->lineswMask_23->setText(tmpList[2]);
            ui->lineswMask_24->setText(tmpList[3]);
            tmpStr = ipList[5];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_21->setText(tmpList[0]);
            ui->lineswIp_22->setText(tmpList[1]);
            ui->lineswIp_23->setText(tmpList[2]);
            ui->lineswIp_24->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_6,ui->spinBoxsw_6,vlanIds[5]);
        }
        case 5:
        {
            QString tmpStr = maskList[4];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_17->setText(tmpList[0]);
            ui->lineswMask_18->setText(tmpList[1]);
            ui->lineswMask_19->setText(tmpList[2]);
            ui->lineswMask_20->setText(tmpList[3]);
            tmpStr = ipList[4];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_17->setText(tmpList[0]);
            ui->lineswIp_18->setText(tmpList[1]);
            ui->lineswIp_19->setText(tmpList[2]);
            ui->lineswIp_20->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_5,ui->spinBoxsw_5,vlanIds[4]);
        }
        case 4:
        {
            QString tmpStr = maskList[3];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_13->setText(tmpList[0]);
            ui->lineswMask_14->setText(tmpList[1]);
            ui->lineswMask_15->setText(tmpList[2]);
            ui->lineswMask_16->setText(tmpList[3]);
            tmpStr = ipList[3];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_13->setText(tmpList[0]);
            ui->lineswIp_14->setText(tmpList[1]);
            ui->lineswIp_15->setText(tmpList[2]);
            ui->lineswIp_16->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_4,ui->spinBoxsw_4,vlanIds[3]);
        }
        case 3:
        {
            QString tmpStr = maskList[2];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_9->setText(tmpList[0]);
            ui->lineswMask_10->setText(tmpList[1]);
            ui->lineswMask_11->setText(tmpList[2]);
            ui->lineswMask_12->setText(tmpList[3]);
            tmpStr = ipList[2];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_9->setText(tmpList[0]);
            ui->lineswIp_10->setText(tmpList[1]);
            ui->lineswIp_11->setText(tmpList[2]);
            ui->lineswIp_12->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_3,ui->spinBoxsw_3,vlanIds[2]);
        }
        case 2:
        {
            QString tmpStr = maskList[1];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_5->setText(tmpList[0]);
            ui->lineswMask_6->setText(tmpList[1]);
            ui->lineswMask_7->setText(tmpList[2]);
            ui->lineswMask_8->setText(tmpList[3]);
            tmpStr = ipList[1];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_5->setText(tmpList[0]);
            ui->lineswIp_6->setText(tmpList[1]);
            ui->lineswIp_7->setText(tmpList[2]);
            ui->lineswIp_8->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_2,ui->spinBoxsw_2,vlanIds[1]);
        }
        case 1:
        {
            QString tmpStr = maskList[0];
            QStringList tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswMask_1->setText(tmpList[0]);
            ui->lineswMask_2->setText(tmpList[1]);
            ui->lineswMask_3->setText(tmpList[2]);
            ui->lineswMask_4->setText(tmpList[3]);
            tmpStr = ipList[0];
            tmpList = tmpStr.split('.');
            if(tmpList.size() != 4) return;
            ui->lineswIp_1->setText(tmpList[0]);
            ui->lineswIp_2->setText(tmpList[1]);
            ui->lineswIp_3->setText(tmpList[2]);
            ui->lineswIp_4->setText(tmpList[3]);
            setSpinBoxState(ui->cb_brageIpv4Vlan_1,ui->spinBoxsw_1,vlanIds[0]);
            break;
        }
        default:
            break;
        }
        ui->stackedWidget_4->setCurrentIndex(2);
        QStringList dutIpv6List;
        QList<c_int8_t> v6MaskList;
        QList<unsigned short> v6VlanIdList;
        ret = getTargetEcuIpv6(rChnName, dutIpv6List, v6MaskList);
        ret = getEcuVlanIdIpv6(rChnName, v6VlanIdList);
        int tabNumV6 = dutIpv6List.size();
        if(tabNumV6 > ui->tabWidget_2->count())
        {
            tabNumV6 = ui->tabWidget_2->count();
        }
        if((dutIpv6List.size() != tabNumV6) || (v6MaskList.size() != tabNumV6)
                || (v6VlanIdList.size() != tabNumV6))
        {
            return;
        }
        switchInterfaceSettingStateChange(tabNumV6);
        switch (tabNumV6)
        {
        case 8:
        {
            ui->leDutIpv6_sw8->setText(dutIpv6List[7]);
            ui->spPrefix_sw8->setValue(v6MaskList[7]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_8,ui->sp_Ipv6Vlansw8,v6VlanIdList[7]);
        }
        case 7:
        {
            ui->leDutIpv6_sw7->setText(dutIpv6List[6]);
            ui->spPrefix_sw7->setValue(v6MaskList[6]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_7,ui->sp_Ipv6Vlansw7,v6VlanIdList[6]);
        }
        case 6:
        {
            ui->leDutIpv6_sw6->setText(dutIpv6List[5]);
            ui->spPrefix_sw6->setValue(v6MaskList[5]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_6,ui->sp_Ipv6Vlansw6,v6VlanIdList[5]);
        }
        case 5:
        {
            ui->leDutIpv6_sw5->setText(dutIpv6List[4]);
            ui->spPrefix_sw5->setValue(v6MaskList[4]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_5,ui->sp_Ipv6Vlansw5,v6VlanIdList[4]);
        }
        case 4:
        {
            ui->leDutIpv6_sw4->setText(dutIpv6List[3]);
            ui->spPrefix_sw4->setValue(v6MaskList[3]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_4,ui->sp_Ipv6Vlansw4,v6VlanIdList[3]);
        }
        case 3:
        {
            ui->leDutIpv6_sw3->setText(dutIpv6List[2]);
            ui->spPrefix_sw3->setValue(v6MaskList[2]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_3,ui->sp_Ipv6Vlansw3,v6VlanIdList[2]);
        }
        case 2:
        {
            ui->leDutIpv6_sw2->setText(dutIpv6List[1]);
            ui->spPrefix_sw2->setValue(v6MaskList[1]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_2,ui->sp_Ipv6Vlansw2,v6VlanIdList[1]);
        }
        case 1:
        {
            ui->leDutIpv6_sw1->setText(dutIpv6List[0]);
            ui->spPrefix_sw1->setValue(v6MaskList[0]);
            setSpinBoxState(ui->cb_brageIpv6Vlan_1,ui->sp_Ipv6Vlansw1,v6VlanIdList[0]);
            break;
        }
        default:
        {
            break;
        }
        }

        break;
    }
    case 2:
    {
        // 获取DUTip、DUTmask
        c_int32_t ip, mask;
        c_int16_t vlanid;
        ret = GetRoutingIpv4(rChnName.toLatin1().constData(), &ip, &mask, &vlanid);
        if(ret != SUCCESS)
        {
            qDebug() << __LINE__ << ret;
            return;
        }
        QByteArray iparr;
        iparr.resize(4);
        memcpy(iparr.data(),&ip,4);
        ui->le_DUT_IP1->setText(QString::number((c_uint8_t)iparr[0]));
        ui->le_DUT_IP2->setText(QString::number((c_uint8_t)iparr[1]));
        ui->le_DUT_IP3->setText(QString::number((c_uint8_t)iparr[2]));
        ui->le_DUT_IP4->setText(QString::number((c_uint8_t)iparr[3]));
        memcpy(iparr.data(),&mask,4);
        ui->le_DUT_MASK1->setText(QString::number((c_uint8_t)iparr[0]));
        ui->le_DUT_MASK2->setText(QString::number((c_uint8_t)iparr[1]));
        ui->le_DUT_MASK3->setText(QString::number((c_uint8_t)iparr[2]));
        ui->le_DUT_MASK4->setText(QString::number((c_uint8_t)iparr[3]));
        setSpinBoxState(ui->cb_router_vlan_1,ui->spinBox_18,vlanid);

        // 获取Vlan ID

        // 获取Ipv6 DUTip
        //        char ipv6_1[128]={0};
        //        c_int8_t maskLen;
        //        ret = wbGetRoutingIpv6(rChnName.toLatin1().constData(), ipv6_1, 128, &maskLen);
        //        ui->le_DUTIpv6->setText(QString(ipv6_1));
        //        ui->spinBoxDutIpv6Mask->setValue(maskLen);
        ui->stackedWidget_4->setCurrentIndex(1);
        break;
    }
    }

    char max_addr[128]={0};
    ret = GetEthChnLanMacAddr(rChnName.toLatin1().constData(), max_addr, 128);
    if(ret != SUCCESS)
    {
        qDebug() << __LINE__ << ret;
        return;
    }
    QString maxStr = QString(max_addr);
    QStringList macList = maxStr.split('.');
    if(macList.size() == 6)
    {
        ui->le_PhyAddress->setText(macList[0]);
        on_le_PhyAddress_editingFinished();
        ui->le_PhyAddress_3->setText(macList[1]);
        on_le_PhyAddress_3_editingFinished();
        ui->le_PhyAddress_4->setText(macList[2]);
        on_le_PhyAddress_4_editingFinished();
        ui->le_PhyAddress_5->setText(macList[3]);
        on_le_PhyAddress_5_editingFinished();
        ui->le_PhyAddress_6->setText(macList[4]);
        on_le_PhyAddress_6_editingFinished();
        ui->le_PhyAddress_7->setText(macList[5]);
        on_le_PhyAddress_7_editingFinished();
    }

    //读取PHY setting
    //获取eth mode,speed,MasterOrSlave
    c_int8_t selfNegotiating = 0;
    c_int8_t speed = 0;
    c_int8_t mode = 0;
    c_int8_t state = 0;
    c_int8_t enaSettingMode=0;
    c_int8_t settingMode=0;
    ret=GetEthChnMode(rChnName.toLatin1().data(),&selfNegotiating,&speed,&mode,&state,&enaSettingMode,&settingMode);
    if(ret != SUCCESS)
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << ret;
    }
    else
    {
        ui->rb_menu->setEnabled(enaSettingMode?true:false);
        if(settingMode==0)
        {
            ui->rb_autoSearching->setChecked(true);
            ui->cb_customMode->setEnabled(false);
        }
        else
        {
            ui->rb_menu->setChecked(true);
            ui->cb_customMode->setEnabled(true);
            if(selfNegotiating)
            {
                ui->cb_customMode->setCurrentIndex(0);
            }
            else
            {
                if(speed==1&&mode==0)
                {
                    ui->cb_customMode->setCurrentIndex(1);
                }
                else if(speed==1&&mode==1)
                {
                    ui->cb_customMode->setCurrentIndex(2);
                }
                else if(speed==0&&mode==0)
                {
                    ui->cb_customMode->setCurrentIndex(3);
                }
                else if(speed==0&&mode==1)
                {
                    ui->cb_customMode->setCurrentIndex(4);
                }
            }
        }
        if(selfNegotiating)
        {
            ui->label_105->setText("Auto-Negotiating");
            QString speedStr=speed?"1000M":"100M";
            ui->lmode->setText(speedStr);
        }
        else
        {
            QString speedStr=speed?"1000M":"100M";
            QString modeStr=mode?"Slave":"Master";
            ui->label_105->setText(speedStr);
            ui->lmode->setText(modeStr);
        }
        ui->label_status->setText(state?"Link Up":"Link Down");
    }
    StaticARP arps[255];
    ui->tableWidget->model()->removeRows(0,ui->tableWidget->rowCount());
    c_uint16_t realSize = 0;
    ret=GetStaticARP(rChnName.toLatin1().data(),arps,255,&realSize);
    if(ret != SUCCESS)
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << ret;
        return;
    }
    for(int i = 0; i < realSize; i++)
    {
        int rows = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(rows);
        QString arpIp = QString(arps[i].ip);
        QString arpMac = QString(arps[i].mac);
        QTableWidgetItem *itemIp = new QTableWidgetItem(arpIp);
        QTableWidgetItem *itemMac = new QTableWidgetItem(arpMac);
        ui->tableWidget->setItem(rows, 0, itemIp);
        ui->tableWidget->setItem(rows, 1, itemMac);
    }

}

void DeviceConfig::configureEthSettings()
{
    if(ui->ethnetSet->title().split(":").size()<2)
        return;
    if(!ui->ethnetSet->isEnabled()) return;
    QString rChnName = ui->ethnetSet->title().split(":")[1];
    rChnName = rChnName.mid(0, rChnName.indexOf('('));
    if(rChnName.isEmpty()) return;
    c_int8_t devName[255] = {};
    int ret = GetDeviceNameByChn(rChnName.toLatin1().data(), devName, 255);
    if(ret != SUCCESS)
    {
        qDebug() << __LINE__ << ret;
        return;
    }
    char workMode;
    ret = GetEthDeviceWorkMode(QString(devName).toUtf8().constData(), &workMode);
    if(ret!=SUCCESS)
    {
        qDebug() << __LINE__ << ret;
        return;
    }
    if(!((workMode >= 0) && (workMode <= 2))) return;
    //    c_int8_t txEna = ui->txMirrorEnable->isChecked();
    //    c_int8_t rxEna = ui->rxMirrorEnable->isChecked();
    //    ret = wbSetMirrorOption(rChnName.toLatin1().data(), txEna, rxEna);
    //    if(ret)
    //    {
    //        qDebug() << __LINE__;
    //    }
    switch(workMode)
    {
    case 0:
    {
        /// @date: 2024.09.12 change by mahg
        /// @brief:下位机取消此参数
        //    if(!ui->testerIp->text().isEmpty())
        //        wbSetTesterIpToDevice(rChnName.toLatin1().data(),ui->testerIp->text().toLatin1().data());
        int num = getGateWayPageValidNums();
        QString warnInfo;
        bool hasConflict = gwHasipConflicts(num, warnInfo);
        if(hasConflict)
        {
            if(QMessageBox::Ok == QMessageBox::warning(this, tr("Interface Ip Conflicts"), warnInfo))
                return;
        }
        switch (num)
        {
        case 8:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_37, ui->le_TestIp1_38, ui->le_TestIp1_39, ui->le_TestIp1_40);
            QString maskString = fixedAddressString(ui->lineMask_37, ui->lineMask_38, ui->lineMask_39, ui->lineMask_40);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_37, ui->lineSpeciIp_38, ui->lineSpeciIp_39, ui->lineSpeciIp_40);
            QString laniIpString = fixedAddressString(ui->lineIp_37, ui->lineIp_38, ui->lineIp_39, ui->lineIp_40);
            ret = setInterfaceIPv4Address(rChnName, 7, laniIpString);
            ret = setSpecifyIpV4Address(rChnName, 7, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 7, ipString, maskString);

            if(ui->sp_gatewayvlan_8->isChecked())
            {
                ret = setEcuVlanId(rChnName, 7, ui->spinBox_17->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 7, ui->spinBox_17->value());
            }

            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 7, laniIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 7, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 7, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 7, ui->spinBox_17->value());
        }
        case 7:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_33, ui->le_TestIp1_34, ui->le_TestIp1_35, ui->le_TestIp1_36);
            QString maskString = fixedAddressString(ui->lineMask_33, ui->lineMask_34, ui->lineMask_35, ui->lineMask_36);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_33, ui->lineSpeciIp_34, ui->lineSpeciIp_35, ui->lineSpeciIp_36);
            QString laniIpString = fixedAddressString(ui->lineIp_33, ui->lineIp_34, ui->lineIp_35, ui->lineIp_36);
            ret = setInterfaceIPv4Address(rChnName, 6, laniIpString);
            ret = setSpecifyIpV4Address(rChnName, 6, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 6, ipString, maskString);
            if(ui->sp_gatewayvlan_7->isChecked())
            {
                ret = setEcuVlanId(rChnName, 6, ui->spinBox_16->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 6, ui->spinBox_16->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 6, laniIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 6, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 6, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 6, ui->spinBox_16->value());
        }
        case 6:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_21, ui->le_TestIp1_22, ui->le_TestIp1_23, ui->le_TestIp1_24);
            QString maskString = fixedAddressString(ui->lineMask_21, ui->lineMask_22, ui->lineMask_23, ui->lineMask_24);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_21, ui->lineSpeciIp_22, ui->lineSpeciIp_23, ui->lineSpeciIp_24);
            QString laniIpString = fixedAddressString(ui->lineIp_21, ui->lineIp_22, ui->lineIp_23, ui->lineIp_24);
            ret = setInterfaceIPv4Address(rChnName, 5, laniIpString);
            ret = setSpecifyIpV4Address(rChnName, 5, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 5, ipString, maskString);
            if(ui->sp_gatewayvlan_6->isChecked())
            {
                ret = setEcuVlanId(rChnName, 5, ui->spinBox_13->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 5, ui->spinBox_13->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 5, laniIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 5, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 5, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 5, ui->spinBox_13->value());
        }
        case 5:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_17, ui->le_TestIp1_18, ui->le_TestIp1_19, ui->le_TestIp1_20);
            QString maskString = fixedAddressString(ui->lineMask_17, ui->lineMask_18, ui->lineMask_19, ui->lineMask_20);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_17, ui->lineSpeciIp_18, ui->lineSpeciIp_19, ui->lineSpeciIp_20);
            QString laniIpString = fixedAddressString(ui->lineIp_17, ui->lineIp_18, ui->lineIp_19, ui->lineIp_20);
            ret = setInterfaceIPv4Address(rChnName, 4, laniIpString);
            ret = setSpecifyIpV4Address(rChnName, 4, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 4, ipString, maskString);
            if(ui->sp_gatewayvlan_5->isChecked())
            {
                ret = setEcuVlanId(rChnName, 4, ui->spinBox_12->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 4, ui->spinBox_12->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 4, laniIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 4, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 4, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 4, ui->spinBox_12->value());
        }
        case 4:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_13, ui->le_TestIp1_14, ui->le_TestIp1_15, ui->le_TestIp1_16);
            QString maskString = fixedAddressString(ui->lineMask_13, ui->lineMask_14, ui->lineMask_15, ui->lineMask_16);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_13, ui->lineSpeciIp_14, ui->lineSpeciIp_15, ui->lineSpeciIp_16);
            QString laniIpString = fixedAddressString(ui->lineIp_13, ui->lineIp_14, ui->lineIp_15, ui->lineIp_16);
            ret = setInterfaceIPv4Address(rChnName, 3, laniIpString);
            ret = setSpecifyIpV4Address(rChnName, 3, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 3, ipString, maskString);
            if(ui->sp_gatewayvlan_4->isChecked())
            {
                ret = setEcuVlanId(rChnName, 3, ui->spinBox_11->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 3, ui->spinBox_11->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 3, laniIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 3, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 3, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 3, ui->spinBox_11->value());
        }
        case 3:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_9, ui->le_TestIp1_10, ui->le_TestIp1_11, ui->le_TestIp1_12);
            QString maskString = fixedAddressString(ui->lineMask_9, ui->lineMask_10, ui->lineMask_11, ui->lineMask_12);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_9, ui->lineSpeciIp_10, ui->lineSpeciIp_11, ui->lineSpeciIp_12);
            QString lanIpString = fixedAddressString(ui->lineIp_9, ui->lineIp_10, ui->lineIp_11, ui->lineIp_12);
            ret = setInterfaceIPv4Address(rChnName, 2, lanIpString);
            ret = setSpecifyIpV4Address(rChnName, 2, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 2, ipString, maskString);
            if(ui->sp_gatewayvlan_3->isChecked())
            {
                ret = setEcuVlanId(rChnName, 2, ui->spinBox_9->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 2, ui->spinBox_9->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 2, lanIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 2, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 2, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 2, ui->spinBox_9->value());
        }
        case 2:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1_5, ui->le_TestIp1_6, ui->le_TestIp1_7, ui->le_TestIp1_8);
            QString maskString = fixedAddressString(ui->lineMask_5, ui->lineMask_6, ui->lineMask_7, ui->lineMask_8);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_5, ui->lineSpeciIp_6, ui->lineSpeciIp_7, ui->lineSpeciIp_8);
            QString lanIpString = fixedAddressString(ui->lineIp_5, ui->lineIp_6, ui->lineIp_7, ui->lineIp_8);
            ret = setInterfaceIPv4Address(rChnName, 1, lanIpString);
            ret = setSpecifyIpV4Address(rChnName, 1, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 1, ipString, maskString);
            if(ui->sp_gatewayvlan_2->isChecked())
            {
                ret = setEcuVlanId(rChnName, 1, ui->spinBox_8->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 1, ui->spinBox_8->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 1, lanIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 1, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 1, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 1, ui->spinBox_8->value());
        }
        case 1:
        {
            QString ipString = fixedAddressString(ui->le_TestIp1, ui->le_TestIp1_2, ui->le_TestIp1_3, ui->le_TestIp1_4);
            QString maskString = fixedAddressString(ui->lineMask, ui->lineMask_2, ui->lineMask_3, ui->lineMask_4);
            QString ipv4SpecIp = fixedAddressString(ui->lineSpeciIp_1, ui->lineSpeciIp_2, ui->lineSpeciIp_3, ui->lineSpeciIp_4);
            QString lanIpString = fixedAddressString(ui->lineIp, ui->lineIp_2, ui->lineIp_3, ui->lineIp_4);
            ret = setInterfaceIPv4Address(rChnName, 0, lanIpString);
            ret = setSpecifyIpV4Address(rChnName, 0, ipv4SpecIp);
            ret = setDutAddressMask(rChnName, 0, ipString, maskString);
            if(ui->sp_gatewayvlan_1->isChecked())
            {
                ret = setEcuVlanId(rChnName, 0, ui->spinBox_7->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 0, ui->spinBox_7->value());
            }
            //            ret = wbSetEthChnLanIpv4(rChnName.toLatin1().data(), 0, lanIpString.toLatin1().data());
            //            ret = wbSetSpecifyDeviceIpV4(rChnName.toLatin1().data(), 0, ipv4SpecIp.toLatin1().data());
            //            ret = wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 0, ipString.toLatin1().data(), maskString.toLatin1().data());
            //            ret = wbSetEcuVlanId(rChnName.toLatin1().data(), 0, ui->spinBox_7->value());
            break;
        }
        default:
            break;
        }
        int tabNumV6 = getGateWayPageValidNumsIpv6();
        switch (tabNumV6)
        {
        case 8:
        {
            ret = setTargetEcuIpv6(rChnName, 7, ui->leDutIpv6_8->text(), ui->spPrefix_8->value());
            ret = setSpecifyIPv6Address(rChnName, 7, ui->lineIpV6Specfy_8->text());
            ret = setEthChnLanIpv6(rChnName, 7, ui->leInterfaceIpv6_8->text());
            if(ui->sp_gateway_ipv6_vlan_8->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 7, ui->sp_VlanIpv6_8->value()|(0x1<<15) );
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 7, ui->sp_VlanIpv6_8->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 7, ui->leDutIpv6_8->text().toLatin1().data(), ui->spPrefix_8->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 7, ui->lineIpV6Specfy_8->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 7, ui->leInterfaceIpv6_8->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 7, ui->sp_VlanIpv6_8->value());
        }
        case 7:
        {
            ret = setTargetEcuIpv6(rChnName, 6, ui->leDutIpv6_7->text(), ui->spPrefix_7->value());
            ret = setSpecifyIPv6Address(rChnName, 6, ui->lineIpV6Specfy_7->text());
            ret = setEthChnLanIpv6(rChnName, 6, ui->leInterfaceIpv6_7->text());
            if(ui->sp_gateway_ipv6_vlan_7->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 6, ui->sp_VlanIpv6_7->value()|(0x1<<15) );
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 6, ui->sp_VlanIpv6_7->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 6, ui->leDutIpv6_7->text().toLatin1().data(), ui->spPrefix_7->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 6, ui->lineIpV6Specfy_7->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 6, ui->leInterfaceIpv6_7->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 6, ui->sp_VlanIpv6_7->value());
        }
        case 6:
        {
            ret = setTargetEcuIpv6(rChnName, 5, ui->leDutIpv6_6->text(), ui->spPrefix_6->value());
            ret = setSpecifyIPv6Address(rChnName, 5, ui->lineIpV6Specfy_6->text());
            ret = setEthChnLanIpv6(rChnName, 5, ui->leInterfaceIpv6_6->text());
            if(ui->sp_gateway_ipv6_vlan_6->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 5, ui->sp_VlanIpv6_6->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 5, ui->sp_VlanIpv6_6->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 5, ui->leDutIpv6_6->text().toLatin1().data(), ui->spPrefix_6->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 5, ui->lineIpV6Specfy_6->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 5, ui->leInterfaceIpv6_6->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 5, ui->sp_VlanIpv6_6->value());
        }
        case 5:
        {
            ret = setTargetEcuIpv6(rChnName, 4, ui->leDutIpv6_5->text(), ui->spPrefix_5->value());
            ret = setSpecifyIPv6Address(rChnName, 4, ui->lineIpV6Specfy_5->text());
            ret = setEthChnLanIpv6(rChnName, 4, ui->leInterfaceIpv6_5->text());
            if(ui->sp_gateway_ipv6_vlan_5->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 4, ui->sp_VlanIpv6_5->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 4, ui->sp_VlanIpv6_5->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 4, ui->leDutIpv6_5->text().toLatin1().data(), ui->spPrefix_5->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 4, ui->lineIpV6Specfy_5->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 4, ui->leInterfaceIpv6_5->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 4, ui->sp_VlanIpv6_5->value());
        }
        case 4:
        {
            ret = setTargetEcuIpv6(rChnName, 3, ui->leDutIpv6_4->text(), ui->spPrefix_4->value());
            ret = setSpecifyIPv6Address(rChnName, 3, ui->lineIpV6Specfy_4->text());
            ret = setEthChnLanIpv6(rChnName, 3, ui->leInterfaceIpv6_4->text());
            if(ui->sp_gateway_ipv6_vlan_4->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 3, ui->sp_VlanIpv6_4->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 3, ui->sp_VlanIpv6_4->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 3, ui->leDutIpv6_4->text().toLatin1().data(), ui->spPrefix_4->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 3, ui->lineIpV6Specfy_4->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 3, ui->leInterfaceIpv6_4->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 3, ui->sp_VlanIpv6_4->value());
        }
        case 3:
        {
            ret = setTargetEcuIpv6(rChnName, 2, ui->leDutIpv6_3->text(), ui->spPrefix_3->value());
            ret = setSpecifyIPv6Address(rChnName, 2, ui->lineIpV6Specfy_3->text());
            ret = setEthChnLanIpv6(rChnName, 2, ui->leInterfaceIpv6_3->text());
            if(ui->sp_gateway_ipv6_vlan_3->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 2, ui->sp_VlanIpv6_3->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 2, ui->sp_VlanIpv6_3->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 2, ui->leDutIpv6_3->text().toLatin1().data(), ui->spPrefix_3->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 2, ui->lineIpV6Specfy_3->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 2, ui->leInterfaceIpv6_3->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 2, ui->sp_VlanIpv6_3->value());
        }
        case 2:
        {
            ret = setTargetEcuIpv6(rChnName, 1, ui->leDutIpv6_2->text(), ui->spPrefix_2->value());
            ret = setSpecifyIPv6Address(rChnName, 1, ui->lineIpV6Specfy_2->text());
            ret = setEthChnLanIpv6(rChnName, 1, ui->leInterfaceIpv6_2->text());
            if(ui->sp_gateway_ipv6_vlan_2->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 1, ui->sp_VlanIpv6_2->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 1, ui->sp_VlanIpv6_2->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 1, ui->leDutIpv6_2->text().toLatin1().data(), ui->spPrefix_2->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 1, ui->lineIpV6Specfy_2->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 1, ui->leInterfaceIpv6_2->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 1, ui->sp_VlanIpv6_2->value());
        }
        case 1:
        {
            ret = setTargetEcuIpv6(rChnName, 0, ui->leDutIpv6_1->text(), ui->spPrefix_1->value());
            ret = setSpecifyIPv6Address(rChnName, 0, ui->lineIpV6Specfy_1->text());
            ret = setEthChnLanIpv6(rChnName, 0, ui->leInterfaceIpv6_1->text());
            if(ui->sp_gateway_ipv6_vlan_1->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 0, ui->sp_VlanIpv6_1->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 0, ui->sp_VlanIpv6_1->value());
            }
            //            ret = wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 0, ui->leDutIpv6_1->text().toLatin1().data(), ui->spPrefix_1->value());
            //            ret = wbSetSpecifyDeviceIpV6(rChnName.toLatin1().data(), 0, ui->lineIpV6Specfy_1->text().toLatin1().data());
            //            ret = wbSetEthChnLanIpv6(rChnName.toLatin1().data(), 0, ui->leInterfaceIpv6_1->text().toLatin1().data());
            //            ret = wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 0, ui->sp_VlanIpv6_1->value());
            break;
        }
        default:
            break;
        }
        //设置PHY
        c_int8_t settingMode=ui->rb_autoSearching->isChecked()==true?0:1;
        c_int8_t selfNegotiating=0,speed=0,workMode=0;
        // default
        if(settingMode==1)
        {
            c_int8_t customMode=ui->cb_customMode->currentIndex();
            switch (customMode)
            {
            case 0:
            {
                selfNegotiating=1;
                break;
            }
            case 1:
            {
                speed=1;
                workMode=0;
                break;
            }
            case 2:
            {
                speed=1;
                workMode=1;
                break;
            }
            case 3:
            {
                speed=0;
                workMode=0;
                break;
            }
            case 4:
            {
                speed=0;
                workMode=1;
                break;
            }
            default:
                return;
            }
        }
        SetEthChnMode(rChnName.toLatin1().data(),selfNegotiating,speed,workMode,settingMode);
        //设置specified Ipv4,Ipv6地址
        //wbSetSpecifiedIpv4,wbSetSpecifiedIpv6
        QString specifedIpString = (ui->lineEdit_6->text()==""?"0":ui->lineEdit_6->text()) + "."
                + (ui->lineEdit_8->text()==""?"0":ui->lineEdit_8->text()) + "."
                + (ui->lineEdit_9->text()==""?"0":ui->lineEdit_9->text()) + "."
                + (ui->lineEdit_10->text()==""?"0":ui->lineEdit_10->text());
        ret = SetTesterIpv4(rChnName.toLatin1().data(),specifedIpString.toLatin1().data());

        ret = SetTesterIpv6(rChnName.toLatin1().data(),ui->lineEdit_7->text().toLatin1().data());
        break;
    }
    case 1:
    {
        QString testerIp = fixedAddressString(ui->leSwTesterIp_1, ui->leSwTesterIp_2, ui->leSwTesterIp_3, ui->leSwTesterIp_4);
        SetTesterIpv4(rChnName.toLatin1().data(), testerIp.toLatin1().data());
        ret = SetTesterIpv6(rChnName.toLatin1().data(),ui->leSwTesterIpv6->text().toLatin1().data());
        int num = getSwicthPageValidNums();
        QString warinInfo;
        bool hasConflict = swHasIpConflicts(num, warinInfo);
        if(hasConflict)
        {
            if(QMessageBox::Ok == QMessageBox::warning(this, tr("Conflict Address"), warinInfo))
                return;
        }
        switch (num)
        {
        case 8:
        {
            QString swIp = fixedAddressString(ui->lineswIp_29, ui->lineswIp_30, ui->lineswIp_31, ui->lineswIp_32);
            QString swMask = fixedAddressString(ui->lineswMask_29, ui->lineswMask_30, ui->lineswMask_31, ui->lineswMask_32);
            setDutAddressMask(rChnName, 7, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_8->isChecked())
            {
                ret = setEcuVlanId(rChnName, 7, ui->spinBoxsw_8->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 7, ui->spinBoxsw_8->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 7, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 7, ui->spinBoxsw_8->value());
        }
        case 7:
        {
            QString swIp = fixedAddressString(ui->lineswIp_25, ui->lineswIp_26, ui->lineswIp_27, ui->lineswIp_28);
            QString swMask = fixedAddressString(ui->lineswMask_25, ui->lineswMask_26, ui->lineswMask_27, ui->lineswMask_28);
            setDutAddressMask(rChnName, 6, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_7->isChecked())
            {
                ret = setEcuVlanId(rChnName, 6, ui->spinBoxsw_7->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 6, ui->spinBoxsw_7->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 6, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 6, ui->spinBoxsw_7->value());
        }
        case 6:
        {
            QString swIp = fixedAddressString(ui->lineswIp_21, ui->lineswIp_22, ui->lineswIp_23, ui->lineswIp_24);
            QString swMask = fixedAddressString(ui->lineswMask_21, ui->lineswMask_22, ui->lineswMask_23, ui->lineswMask_24);
            setDutAddressMask(rChnName, 5, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_6->isChecked())
            {
                ret = setEcuVlanId(rChnName, 5, ui->spinBoxsw_6->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 5, ui->spinBoxsw_6->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 5, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 5, ui->spinBoxsw_6->value());
        }
        case 5:
        {
            QString swIp = fixedAddressString(ui->lineswIp_17, ui->lineswIp_18, ui->lineswIp_19, ui->lineswIp_20);
            QString swMask = fixedAddressString(ui->lineswMask_17, ui->lineswMask_18, ui->lineswMask_19, ui->lineswMask_20);
            setDutAddressMask(rChnName, 4, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_5->isChecked())
            {
                ret = setEcuVlanId(rChnName, 4, ui->spinBoxsw_5->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 4, ui->spinBoxsw_5->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 4, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 4, ui->spinBoxsw_5->value());
        }
        case 4:
        {
            QString swIp = fixedAddressString(ui->lineswIp_13, ui->lineswIp_14, ui->lineswIp_15, ui->lineswIp_16);
            QString swMask = fixedAddressString(ui->lineswMask_13, ui->lineswMask_14, ui->lineswMask_15, ui->lineswMask_16);
            setDutAddressMask(rChnName, 3, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_4->isChecked())
            {
                ret = setEcuVlanId(rChnName, 3, ui->spinBoxsw_4->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 3, ui->spinBoxsw_4->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 3, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 3, ui->spinBoxsw_4->value());
        }
        case 3:
        {
            QString swIp = fixedAddressString(ui->lineswIp_9, ui->lineswIp_10, ui->lineswIp_11, ui->lineswIp_12);
            QString swMask = fixedAddressString(ui->lineswMask_9, ui->lineswMask_10, ui->lineswMask_11, ui->lineswMask_12);
            setDutAddressMask(rChnName, 2, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_3->isChecked())
            {
                ret = setEcuVlanId(rChnName, 2, ui->spinBoxsw_3->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 2, ui->spinBoxsw_3->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 2, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 2, ui->spinBoxsw_3->value());
        }
        case 2:
        {
            QString swIp = fixedAddressString(ui->lineswIp_5, ui->lineswIp_6, ui->lineswIp_7, ui->lineswIp_8);
            QString swMask = fixedAddressString(ui->lineswMask_5, ui->lineswMask_6, ui->lineswMask_7, ui->lineswMask_8);
            setDutAddressMask(rChnName, 1, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_2->isChecked())
            {
                ret = setEcuVlanId(rChnName, 1, ui->spinBoxsw_2->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 1, ui->spinBoxsw_2->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 1, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 1, ui->spinBoxsw_2->value());
        }
        case 1:
        {
            QString swIp = fixedAddressString(ui->lineswIp_1, ui->lineswIp_2, ui->lineswIp_3, ui->lineswIp_4);
            QString swMask = fixedAddressString(ui->lineswMask_1, ui->lineswMask_2, ui->lineswMask_3, ui->lineswMask_4);
            setDutAddressMask(rChnName, 0, swIp, swMask);
            if(ui->cb_brageIpv4Vlan_1->isChecked())
            {
                ret = setEcuVlanId(rChnName, 0, ui->spinBoxsw_1->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanId(rChnName, 0, ui->spinBoxsw_1->value());
            }
            //            wbSetTargetEcuIpv4(rChnName.toLatin1().data(), 0, swIp.toLatin1().data(), swMask.toLatin1().data());
            //            wbSetEcuVlanId(rChnName.toLatin1().data(), 0, ui->spinBoxsw_1->value());
            break;
        }
        default:
            break;
        }
        int tabNumV6 = getSwicthPageValidNumsIpv6();
        switch (tabNumV6)
        {
        case 8:
        {
            setTargetEcuIpv6(rChnName, 7, ui->leDutIpv6_sw8->text(), ui->spPrefix_sw8->value());
            if(ui->cb_brageIpv6Vlan_8->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 7, ui->sp_Ipv6Vlansw8->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 7, ui->sp_Ipv6Vlansw8->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 7, ui->leDutIpv6_sw8->text().toLatin1().data(), ui->spPrefix_sw8->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 7, ui->sp_Ipv6Vlansw8->value());
        }
        case 7:
        {
            setTargetEcuIpv6(rChnName, 6, ui->leDutIpv6_sw7->text(), ui->spPrefix_sw7->value());
            if(ui->cb_brageIpv6Vlan_7->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 6, ui->sp_Ipv6Vlansw7->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 6, ui->sp_Ipv6Vlansw7->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 6, ui->leDutIpv6_sw7->text().toLatin1().data(), ui->spPrefix_sw7->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 6, ui->sp_Ipv6Vlansw7->value());
        }
        case 6:
        {
            setTargetEcuIpv6(rChnName, 5, ui->leDutIpv6_sw6->text(), ui->spPrefix_sw6->value());
            if(ui->cb_brageIpv6Vlan_6->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 5, ui->sp_Ipv6Vlansw6->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 5, ui->sp_Ipv6Vlansw6->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 5, ui->leDutIpv6_sw6->text().toLatin1().data(), ui->spPrefix_sw6->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 5, ui->sp_Ipv6Vlansw6->value());
        }
        case 5:
        {
            setTargetEcuIpv6(rChnName, 4, ui->leDutIpv6_sw5->text(), ui->spPrefix_sw5->value());
            if(ui->cb_brageIpv6Vlan_5->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 4, ui->sp_Ipv6Vlansw5->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 4, ui->sp_Ipv6Vlansw5->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 4, ui->leDutIpv6_sw5->text().toLatin1().data(), ui->spPrefix_sw5->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 4, ui->sp_Ipv6Vlansw5->value());
        }
        case 4:
        {
            setTargetEcuIpv6(rChnName, 3, ui->leDutIpv6_sw4->text(), ui->spPrefix_sw4->value());
            if(ui->cb_brageIpv6Vlan_4->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 3, ui->sp_Ipv6Vlansw4->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 3, ui->sp_Ipv6Vlansw4->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 3, ui->leDutIpv6_sw4->text().toLatin1().data(), ui->spPrefix_sw4->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 3, ui->sp_Ipv6Vlansw4->value());
        }
        case 3:
        {
            setTargetEcuIpv6(rChnName, 2, ui->leDutIpv6_sw3->text(), ui->spPrefix_sw3->value());
            if(ui->cb_brageIpv6Vlan_3->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 2, ui->sp_Ipv6Vlansw3->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 2, ui->sp_Ipv6Vlansw3->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 2, ui->leDutIpv6_sw3->text().toLatin1().data(), ui->spPrefix_sw3->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 2, ui->sp_Ipv6Vlansw3->value());
        }
        case 2:
        {
            setTargetEcuIpv6(rChnName, 1, ui->leDutIpv6_sw2->text(), ui->spPrefix_sw2->value());
            if(ui->cb_brageIpv6Vlan_2->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 1, ui->sp_Ipv6Vlansw2->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 1, ui->sp_Ipv6Vlansw2->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 1, ui->leDutIpv6_sw2->text().toLatin1().data(), ui->spPrefix_sw2->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 1, ui->sp_Ipv6Vlansw2->value());
        }
        case 1:
        {
            setTargetEcuIpv6(rChnName, 0, ui->leDutIpv6_sw1->text(), ui->spPrefix_sw1->value());
            if(ui->cb_brageIpv6Vlan_1->isChecked())
            {
                ret = setEcuVlanIdIpv6(rChnName, 0, ui->sp_Ipv6Vlansw1->value()|(0x1<<15));
            }
            else
            {
                ret = setEcuVlanIdIpv6(rChnName, 0, ui->sp_Ipv6Vlansw1->value());
            }
            //            wbSetTargetEcuIpv6(rChnName.toLatin1().data(), 0, ui->leDutIpv6_sw1->text().toLatin1().data(), ui->spPrefix_sw1->value());
            //            wbSetEcuVlanIdIpv6(rChnName.toLatin1().data(), 0, ui->sp_Ipv6Vlansw1->value());
            break;
        }
        default:
            break;
        }
        break;
    }
    case 2:
    {
        QString dutIpv4 =
                (ui->le_DUT_IP1->text()==""?"0":ui->le_DUT_IP1->text()) + "."
                + (ui->le_DUT_IP2->text()==""?"0":ui->le_DUT_IP2->text()) + "."
                + (ui->le_DUT_IP3->text()==""?"0":ui->le_DUT_IP3->text()) + "."
                + (ui->le_DUT_IP4->text()==""?"0":ui->le_DUT_IP4->text());
        QString dutIpv4Mask =
                (ui->le_DUT_MASK1->text()==""?"0":ui->le_DUT_MASK1->text()) + "."
                + (ui->le_DUT_MASK2->text()==""?"0":ui->le_DUT_MASK2->text()) + "."
                + (ui->le_DUT_MASK3->text()==""?"0":ui->le_DUT_MASK3->text()) + "."
                + (ui->le_DUT_MASK4->text()==""?"0":ui->le_DUT_MASK4->text());
        int dutVlanId = ui->spinBox_18->value();
        if(ui->cb_router_vlan_1->isChecked())
        {
            ret = SetRoutingIpv4(rChnName.toLatin1().data(), dutIpv4.toLatin1().data(), dutIpv4Mask.toLatin1().data(), dutVlanId|(0x1<<15));
        }
        else
        {
            ret = SetRoutingIpv4(rChnName.toLatin1().data(), dutIpv4.toLatin1().data(), dutIpv4Mask.toLatin1().data(), dutVlanId);
        }
        if(ret)
        {
            qDebug() << __LINE__;
        }
        QString dutIpv6 = ui->le_DUTIpv6->text()==""?"0":ui->le_DUTIpv6->text();
        int masklen = ui->spinBoxDutIpv6Mask->value();
        ret = SetRoutingIpv6(rChnName.toLatin1().data(), rChnName.toLatin1().data(), masklen);
        if(ret)
        {
            qDebug() << __LINE__;
        }
        break;
    }
    default:
        break;
    }
    QString phyAddrStr = (ui->le_PhyAddress->text()==""?"0":ui->le_PhyAddress->text()) + "."
            + (ui->le_PhyAddress_3->text()==""?"0":ui->le_PhyAddress_3->text()) + "."
            + (ui->le_PhyAddress_4->text()==""?"0":ui->le_PhyAddress_4->text()) + "."
            + (ui->le_PhyAddress_5->text()==""?"0":ui->le_PhyAddress_5->text()) + "."
            + (ui->le_PhyAddress_6->text()==""?"0":ui->le_PhyAddress_6->text()) + "."
            + (ui->le_PhyAddress_7->text()==""?"0":ui->le_PhyAddress_7->text());
    SetEthChnLanMacAddr(rChnName.toLatin1().data(), phyAddrStr.toLatin1().data());
    StaticARP arpStruct[255];
    int rows = ui->tableWidget->rowCount();
    for(int i = 0; i < rows; i++)
    {
        QString ipStr = ui->tableWidget->item(i, 0)->text();
        QString macStr = ui->tableWidget->item(i, 1)->text();
        memcpy(arpStruct[i].ip, ipStr.toLatin1().data(), ipStr.size());
        memcpy(arpStruct[i].mac, macStr.toLatin1().data(), macStr.size());
    }
    SetStaticARP(rChnName.toLatin1().data(), arpStruct, rows);
}

void DeviceConfig::querySomeipSetting()
{
    ui->ipInterfaceBox->clear();
    QByteArray interface;
    interface.resize(4096);
    getLocalInterface(interface.data(),interface.size());
    QStringList list=QString(interface).split(",");
    ui->ipInterfaceBox->addItems(list);
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    ui->ipInterfaceBox->setCurrentText(set->value("InterfaceForSomeIp","192.168.99.99").toString());
    ui->someipsdport->setValue(set->value("UDPPortForSomeIpSd",30490).toInt());
    ui->someiptcpport->setValue(set->value("TcpServerPort",32400).toInt());
    ui->someipudpport->setValue(set->value("UdpPortForTransdata",31400).toInt());
    ui->someipclinetid->setValue(set->value("ClientId",10).toInt());
    ui->somiepoptmap->setChecked(set->value("EnableOptionMap",true).toBool());
    set->endGroup();
}

void DeviceConfig::configSomeipSetting()
{
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    set->setValue("InterfaceForSomeIp",ui->ipInterfaceBox->currentText());
    set->setValue("UDPPortForSomeIpSd",ui->someipsdport->value());
    set->setValue("TcpServerPort",ui->someiptcpport->value());
    set->setValue("UdpPortForTransdata",ui->someipudpport->value());
    set->setValue("ClientId",ui->someipclinetid->value());
    set->setValue("EnableOptionMap",ui->somiepoptmap->isChecked());
    set->endGroup();
    set->sync();
    if(SomeIpManager::Instance()->getInitResult()!=0)
    {
        int ret=SomeIpManager::Instance()->someIpInit();
        if(ret){
            QString str;
            switch (ret) {
            case NETWORK_INTERFACE_INVALID:
                str="Interface Ip Addr Invalid!";
                break;
            case BIND_SD_PORT_FAIL:
                str="Bind SomeIp-SD Port Fail!";
                break;
            default:
                break;
            QMessageBox::critical(this,"Init SomeIp Fail",str);
            }
        }
    }
    else
    {
      int ret= SomeIpManager::Instance()->changeSomeIpSDInterface(ui->ipInterfaceBox->currentText(),ui->someipsdport->value());
      if(ret)
      {
          if(ret){
              QString str;
              switch (ret) {
              case NETWORK_INTERFACE_INVALID:
                  str="Interface Ip Addr Invalid!";
                  break;
              case BIND_SD_PORT_FAIL:
                  str="Bind SomeIp-SD Port Fail!";
                  break;
              default:
                  break;
              QMessageBox::critical(this,"Init SomeIp Fail",str);
              }
          }
      }
    }
}

void DeviceConfig::configA2BSettings()
{
    if (!ui->gb_A2b->isEnabled())
        return;
    auto list = ui->gb_A2b->title().split(":");
    if(list.size() < 2)
        return;
    const QString rChnName = list.at(1);
    if(rChnName.isEmpty())
        return;
    int ret = 0;
    int isMaster = ui->rb_masterMode->isChecked();
    ret = setA2BWorkMode(rChnName.toUtf8().data(), isMaster);
    if (ret)
        return;
    if (ui->gb_updownstreamSettings->isEnabled())
    {
        ret = setSlotBitSize(rChnName.toUtf8().data(), ui->cb_downstreamSlotSize->currentIndex(), ui->cb_upstreamSlotSize->currentIndex());
        if (ret)
            return;
        ret = setSlotsNumber(rChnName.toUtf8().data(), ui->sp_downstreamSlotNumber->value(), ui->sp_upstreamSlotNumber->value());
        if (ret)
            return;
    }
    if (ui->gb_i2sSettings->isEnabled())
    {
        ret = setTDMPara(rChnName.toUtf8().data(), 1, ui->cb_i2stdmmode->currentIndex(), ui->cb_i2stdmchannelsize->currentIndex());
        if (ret)
            return;
        ret = setTx1Rx1Enable(rChnName.toUtf8().data(), ui->ck_tx1enable->isChecked());
        if (ret)
            return;
    }
    if (ui->gb_dspSettings->isEnabled())
    {
        ret = setTDMPara(rChnName.toUtf8().data(), 2, ui->cb_dsptdmmode->currentIndex(), ui->cb_dsptdmchannelsize->currentIndex());
        if (ret)
            return;
    }
    if (ui->gb_injectSettings->isEnabled())
    {
        ret = setAudioInputSource(rChnName.toUtf8().data(), ui->cb_inputObj->currentIndex());
        if (ret)
            return;
        ret = setAudioInputVolume(rChnName.toUtf8().data(), !ui->ck_injectVolume->isChecked(), ui->hs_volume1->value());
        if (ret)
            return;
        vector<c_uint8_t> lChannels, rChannels;
        QStringList leftChannels = ui->le_leftChannels->text().split(",");
        QStringList rightChannels = ui->le_rightChannels->text().split(",");
        for (const auto &leftChannel: leftChannels)
        {
            bool flag = false;
            auto channel = leftChannel.toUInt(&flag);
            if (flag)
                lChannels.push_back(channel);
        }
        for (const auto &rightChannel: rightChannels)
        {
            bool flag = false;
            auto channel = rightChannel.toUInt(&flag);
            if (flag)
                rChannels.push_back(channel);
        }
        ret = setAudioInputSlotsMapping(rChnName.toUtf8().data(), lChannels.data(), lChannels.size(), rChannels.data(), rChannels.size());
        if (ret)
            return;
        if (ui->cb_inputObj->currentIndex())
        {
            ret = setInsideAudioSourceFrequency(rChnName.toUtf8().data(), ui->le_frequence->text().toUInt());
            if (ret)
                return;
        }
    }
    if (ui->gb_outputSettings->isEnabled())
    {
        ret = setAudioOutputSlots(rChnName.toUtf8().data(), ui->cb_leftChannel->currentIndex(), ui->cb_rightChannel->currentIndex());
        if (ret)
            return;
        ret = setAudioOutputVolume(rChnName.toUtf8().data(), !ui->ck_outputVolume->isChecked(), ui->hs_volume2->value());
        if (ret)
            return;
    }

}

void DeviceConfig::queryA2BSettings(int chnIdx)
{
    ui->gb_A2b->setEnabled(false);
    const QString vChnName = QString("A2B-%1").arg(chnIdx);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;
    char devNames[255];
    int ret = GetDeviceNameByChn(rChnName.toLatin1().data(), devNames, 255);
    QString deviceName(devNames);
    if (!ret)
        ui->gb_A2b->setTitle(deviceName + ":" + rChnName);
    else
    {
        ui->gb_A2b->setTitle(vChnName);
        return;
    }

    c_uint8_t asMaster = 0;
    ret = getA2BWorkMode(rChnName.toLatin1().data(), &asMaster);
    if (ret)
        return;
    if (asMaster)
        ui->rb_masterMode->setChecked(true);
    else
        ui->rb_slaveMode->setChecked(true);

    c_uint8_t downSlotSize = 0, upSlotSize = 0;
    ret = getSlotBitSize(rChnName.toUtf8().data(), &downSlotSize, &upSlotSize);
    if (ret)
        return;
    ui->cb_upstreamSlotSize->setCurrentIndex(upSlotSize);
    ui->cb_downstreamSlotSize->setCurrentIndex(downSlotSize);
    c_uint8_t downSlotNumber = 0, upperSlotNumber = 0;
    ret = getSlotsNumber(rChnName.toUtf8().data(), &downSlotNumber, &upperSlotNumber);
    if (ret)
        return;
    ui->sp_upstreamSlotNumber->setValue(upperSlotNumber);
    ui->sp_downstreamSlotNumber->setValue(downSlotNumber);

    c_uint8_t tdmMode = 0, tdmSize = 0;
    ret = getTDMPara(rChnName.toUtf8().data(), 1, &tdmMode, &tdmSize);
    if (ret)
        return;
    ui->cb_i2stdmmode->setCurrentIndex(tdmMode);
    ui->cb_i2stdmchannelsize->setCurrentIndex(tdmSize);

    c_uint8_t enable = 0;
    ret = getTx1Rx1Enable(rChnName.toUtf8().data(), &enable);
    ui->ck_tx1enable->setChecked(enable);

    ret = getTDMPara(rChnName.toUtf8().data(), 2, &tdmMode, &tdmSize);
    if (ret)
        return;
    ui->cb_dsptdmmode->setCurrentIndex(tdmMode);
    ui->cb_dsptdmchannelsize->setCurrentIndex(tdmSize);

    c_uint8_t source = 0;
    ret = getAudioInputSource(rChnName.toUtf8().data(), &source);
    if (ret)
        return;
    ui->cb_inputObj->setCurrentIndex(source);
    on_cb_inputObj_currentIndexChanged(source);

    c_uint8_t isSilent = 0;
    c_int16_t volume = 0;
    ret = getAudioInputVolume(rChnName.toUtf8().data(), &isSilent, &volume);
    if (ret)
        return;
    ui->hs_volume1->setValue(volume);
    ui->ck_injectVolume->setChecked(!isSilent);

    c_uint8_t lSlots[255], rSlots[255];
    c_uint8_t leftNumber = 255, rightNumber = 255;
    ret = getAudioInputSlotsMapping(rChnName.toUtf8().data(), lSlots, &leftNumber, rSlots, &rightNumber);
    if (ret)
        return;
    QStringList leftChannels, rightChannels;
    for (int i = 0; i < leftNumber; i++)
    {
        leftChannels.push_back(QString::number(lSlots[i]));
    }
    for (int i = 0; i < rightNumber; i++)
    {
        rightChannels.push_back(QString::number(rSlots[i]));
    }
    ui->le_leftChannels->setText(leftChannels.join(","));
    ui->le_rightChannels->setText(rightChannels.join(","));

    c_int16_t frequency = 0;
    ret = getInsideAudioSourceFrequency(rChnName.toUtf8().data(), &frequency);
    if (ret)
        return;
    ui->le_frequence->setText(QString::number(frequency));

    c_uint8_t leftChannelSlot, rightChannelSlot;
    ret = getAudioOutputSlots(rChnName.toUtf8().data(), &leftChannelSlot, &rightChannelSlot);
    if (ret)
        return;
    ui->cb_leftChannel->setCurrentIndex(leftChannelSlot);
    ui->cb_rightChannel->setCurrentIndex(rightChannelSlot);

    ret = getAudioOutputVolume(rChnName.toUtf8().data(), &isSilent, &volume);
    if (ret)
        return;
    ui->hs_volume2->setValue(volume);
    ui->ck_outputVolume->setChecked(!isSilent);
    ui->gb_A2b->setEnabled(true);
}

bool DeviceConfig::hasInterfaceConflict(QString &conflictInterface)
{
    interfaceConflictSet.clear();
    interfaceConflictSetIpv6.clear();
    QString interface1 = (ui->lineIp->text()==""?"0":ui->lineIp->text()) + "."
            + (ui->lineIp_2->text()==""?"0":ui->lineIp_2->text()) + "."
            + (ui->lineIp_3->text()==""?"0":ui->lineIp_3->text()) + "."
            + (ui->lineIp_4->text()==""?"0":ui->lineIp_4->text());
    if(interface1!=QString("0.0.0.0"))
    {
        if(interfaceConflictSet.contains(interface1))
        {
            conflictInterface=interface1;
            return true;
        }
        interfaceConflictSet.insert(interface1);
    }
    QString interface2 = (ui->lineIp_5->text()==""?"0":ui->lineIp_5->text()) + "."
            + (ui->lineIp_6->text()==""?"0":ui->lineIp_6->text()) + "."
            + (ui->lineIp_7->text()==""?"0":ui->lineIp_7->text()) + "."
            + (ui->lineIp_8->text()==""?"0":ui->lineIp_8->text());
    if(interface2!=QString("0.0.0.0"))
    {
        if(interfaceConflictSet.contains(interface2))
        {
            conflictInterface=interface2;
            return true;
        }
        interfaceConflictSet.insert(interface2);
    }
    QString interface3 = (ui->lineIp_9->text()==""?0:ui->lineIp_9->text()) + "."
            + (ui->lineIp_10->text()==""?"0":ui->lineIp_10->text()) + "."
            + (ui->lineIp_11->text()==""?"0":ui->lineIp_11->text()) + "."
            + (ui->lineIp_12->text()==""?"0":ui->lineIp_12->text());
    if(interface3!=QString("0.0.0.0"))
    {
        if(interfaceConflictSet.contains(interface3))
        {
            conflictInterface=interface3;
            return true;
        }
        interfaceConflictSet.insert(interface3);
    }
    QString interface1_Ipv6=ui->leInterfaceIpv6_1->text()==""?"0":ui->leInterfaceIpv6_1->text();
    if((interface1_Ipv6!="0") && (compressIpv6(interface1_Ipv6) != "0"))
    {
        if(interfaceConflictSetIpv6.contains(interface1_Ipv6))
        {
            conflictInterface=interface1_Ipv6;
            return true;
        }
        interfaceConflictSetIpv6.insert(interface1_Ipv6);
    }

    QString interface2_Ipv6=ui->leInterfaceIpv6_2->text()==""?"0":ui->leInterfaceIpv6_2->text();
    if((interface2_Ipv6!="0") && (compressIpv6(interface2_Ipv6) != "0"))
    {
        if(interfaceConflictSetIpv6.contains(interface2_Ipv6))
        {
            conflictInterface=interface2_Ipv6;
            return true;
        }
        interfaceConflictSetIpv6.insert(interface2_Ipv6);
    }

    return false;
}

QString DeviceConfig::removeLeadingZeros(const QString& ipAddress) {
    QRegExp pattern("(\\d+)");
    QString result = ipAddress;
    int pos = 0;
    while ((pos = pattern.indexIn(result, pos))!= -1) {
        QString match = pattern.cap(1);
        QString replaced = match.remove(QRegExp("^0+(?=\\d)"));
        result.replace(pos, match.length(), replaced);
        pos += replaced.length();
    }
    return result;
}

QString DeviceConfig::fixedAddressString(QLineEdit *l1, QLineEdit *l2, QLineEdit *l3, QLineEdit *l4)
{
    QString tmpStr = (l1->text()==""?"0":l1->text()) + "."
            + (l2->text()==""?"0":l2->text()) + "."
            + (l3->text()==""?"0":l3->text()) + "."
            + (l4->text()==""?"0":l4->text());
    return tmpStr;
}

int DeviceConfig::getDutAddressMask(const QString &vChnName, QStringList& ipList, QStringList& maskList)
{
    uByteArray arr{0x11};
    uByteArray response;
    response.resize(1024);
    c_uint32_t respLen = 1024;
    ipList.clear();
    maskList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if(!ret)
    {
        int arrSize = respLen / 8;
        for(int i = 0; i < arrSize; i ++)
        {
            char ip[255] = {0}, mask[255] = {0};
            sprintf(ip,"%d.%d.%d.%d",
                    response.at((i * 8)),response.at((i * 8) + 1),response.at((i * 8) + 2),response.at((i * 8) + 3));
            sprintf(mask,"%d.%d.%d.%d",
                    response.at((i * 8) + 4),response.at((i * 8) + 5),response.at((i * 8) + 6),response.at((i * 8) + 7));
            QString ipStr(ip), maskStr(mask);
            ipList.append(ipStr);
            maskList.append(maskStr);
        }
    }
    return ret;
}

int DeviceConfig::getInterfaceIPv4Address(const QString &vChnName, QStringList &ipList)
{
    uByteArray arr{0x10};
    uByteArray response;
    response.resize(1024);
    c_uint32_t respLen = 1024;
    ipList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if(!ret)
    {
        int arrSize = respLen / 4;
        for(int i = 0; i < arrSize; i ++)
        {
            char ip[255] = {0};
            sprintf(ip,"%d.%d.%d.%d",
                    response.at((i * 4)),response.at((i * 4) + 1),response.at((i * 4) + 2),response.at((i * 4) + 3));
            QString ipStr(ip);
            ipList.append(ipStr);
        }
    }
    return ret;
}

int DeviceConfig::getSpecifyIpV4Address(const QString &vChnName, QStringList &ipList)
{
    uByteArray arr{0x15};
    uByteArray response;
    response.resize(1024);
    c_uint32_t respLen = 1024;
    ipList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if(!ret)
    {
        int arrSize = respLen / 4;
        for(int i = 0; i < arrSize; i ++)
        {
            char ip[255] = {0};
            sprintf(ip,"%d.%d.%d.%d",
                    response.at((i * 4)),response.at((i * 4) + 1),response.at((i * 4) + 2),response.at((i * 4) + 3));
            QString ipStr(ip);
            ipList.append(ipStr);
        }
    }
    return ret;
}

QString simplifyIPv6(const QString &ipstr)
{
    QString tmpIpStr = ipstr;
    QRegularExpression leadingZerosRegex("(:|^)(0+)([0-9a-fA-F]+)");
    QString simplified = tmpIpStr.replace(leadingZerosRegex, "\\1\\3");

    // 缩短连续的零段
    QRegularExpression consecutiveZerosRegex("(:0)+:");
    simplified = simplified.replace(consecutiveZerosRegex, "::");

    // 如果出现多个连续的零段，仅简化第一个
    // 查找第一个 "::"
    int pos = simplified.indexOf("::");
    if (pos != -1) {
        // 查找后续的 "::"
        pos = simplified.indexOf("::", pos + 2);
        while (pos != -1) {
            // 替换 "::" 为 ":0:"
            simplified.replace(pos, 2, ":0:");
            // 继续查找下一个 "::"
            pos = simplified.indexOf("::", pos + 3);
        }
    }

    return simplified;
}

int DeviceConfig::getSpecifyIPv6Address(const QString &vChnName, QStringList &ipList)
{
    uByteArray arr{0x16};
    uByteArray response;
    response.resize(1024);
    c_uint32_t respLen = 1024;
    ipList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if (!ret)
    {
        if (respLen < 16)
            return ERR_DEVICE_RESPONSE_INVALID;
        int resLen = respLen / 16;
        for(int i = 0; i < resLen; i ++)
        {
            std::stringstream ipStream;
            for (size_t j = 0; j < 16; j += 2) {
                if (j > 0) ipStream << ":";
                ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response.at(j);
                ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response.at(j + 1);
            }
            response.erase(response.begin(), response.begin() + 16);
            QString ipstr = QString::fromStdString(ipStream.str());
            QString simplifiedIp = simplifyIPv6(ipstr);
            if (simplifiedIp.size() >= 128)
                return ERR_NO_ENOUGH_SPACE;
            ipList.append(simplifiedIp);
        }

    }
    return ret;
}

int DeviceConfig::getInterfaceIpv4(const QString &vChnName, QStringList &ipList)
{
    uByteArray arr{0x10};
    uByteArray response;
    response.resize(1024);
    c_uint32_t respLen = 1024;
    ipList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if(ret==0)
    {
        int arrSize = respLen / 4;
        for(int i = 0; i< arrSize; i++)
        {
            char ip[255] = {0};
            sprintf(ip,"%d.%d.%d.%d",
                    response.at((i * 4)),response.at((i * 4) + 1),response.at((i * 4) + 2),response.at((i * 4) + 3));
            QString ipStr(ip);
            ipList.append(ipStr);
        }
    }
    return ret;
}

int DeviceConfig::getEthChnLanIpv6(const QString &vChnName, QStringList &ipList)
{
    uByteArray arr{0x13};
    uByteArray response;
    response.resize(1024);
    unsigned int respLen = 1024;
    ipList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if (!ret)
    {
        if (respLen < 16)
            return ERR_DEVICE_RESPONSE_INVALID;
        int resLen = respLen / 16;
        for(int i = 0; i < resLen; i ++)
        {
            std::stringstream ipStream;
            for (size_t j = 0; j < 16; j += 2) {
                if (j > 0) ipStream << ":";
                ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response.at(j);
                ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response.at(j + 1);
            }
            response.erase(response.begin(), response.begin() + 16);
            QString ipstr = QString::fromStdString(ipStream.str());
            QString simplifiedIp = simplifyIPv6(ipstr);
            if (simplifiedIp.size() >= 128)
                return ERR_NO_ENOUGH_SPACE;
            ipList.append(simplifiedIp);
        }
    }
    return ret;
}

int DeviceConfig::getEcuVlanId(const QString &vChnName, QList<unsigned short> &vlanIdList)
{
    uByteArray arr{0x12};
    uByteArray response;
    response.resize(1024);
    unsigned int respLen = 1024;
    vlanIdList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if(ret==SUCCESS)
    {
        int arrSize = respLen / 2;
        for(int i = 0; i < arrSize; i++)
        {
            unsigned short vlanId = *(unsigned short*)(response.data()+i*2);
            vlanId = qToBigEndian(vlanId);
            vlanIdList.append(vlanId);
        }
        return SUCCESS;
    }
    return ret;
}

int DeviceConfig::getEcuVlanIdIpv6(const QString &vChnName, QList<unsigned short> &vlanIdList)
{
    uByteArray arr{0x18};
    uByteArray response;
    response.resize(1024);
    unsigned int respLen = 1024;
    vlanIdList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if(ret==SUCCESS)
    {
        int arrSize = respLen / 2;
        for(int i = 0; i < arrSize; i++)
        {
            unsigned short vlanId = *(unsigned short*)(response.data()+i*2);
            vlanId = qToBigEndian(vlanId);
            vlanIdList.append(vlanId);
        }
        return SUCCESS;
    }
    return ret;
}

int DeviceConfig::getTargetEcuIpv6(const QString &vChnName, QStringList &ipList, QList<c_int8_t> &v6MaskList)
{
    uByteArray arr{0x14};
    uByteArray response;
    response.resize(1024);
    c_uint32_t respLen = 1024;
    ipList.clear();
    v6MaskList.clear();
    int ret = SendChnSetCmdWaitResponse(vChnName.toLatin1().data(), reinterpret_cast<unsigned char*>(arr.data()), arr.size(), reinterpret_cast<unsigned char*>(response.data()), &respLen, 1000);
    if (!ret)
    {
        if (int(response.size()) < 17)
            return ERR_DEVICE_RESPONSE_INVALID;
        int resLen = respLen / 17;
        for(int i = 0; i < resLen; i ++)
        {
            std::stringstream ipStream;
            for (size_t j = 0; j < 16; j += 2) {
                if (j > 0) ipStream << ":";
                ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response.at(j);
                ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response.at(j + 1);
            }
            QString ipstr = QString::fromStdString(ipStream.str());
            QString simplifiedIp = simplifyIPv6(ipstr);
            c_int8_t mask = response[16];
            ipList.append(simplifiedIp);
            v6MaskList.append(mask);
            response.erase(response.begin(), response.begin() + 17);
        }
    }
    return ret;
}

int DeviceConfig::setDutAddressMask(const QString &vChnName, int index, const QString &ip, const QString &mask)
{
    uByteArray arr{0x05};
    arr.emplace_back(index);
    int ipArray[8];
    //"192.168.1.1"
    sscanf(ip.toUtf8().data(),"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    sscanf(mask.toUtf8().data(),"%d.%d.%d.%d",
           &ipArray[4],&ipArray[5],&ipArray[6],&ipArray[7]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    arr.emplace_back(ipArray[4]);
    arr.emplace_back(ipArray[5]);
    arr.emplace_back(ipArray[6]);
    arr.emplace_back(ipArray[7]);
    int ret= SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setInterfaceIPv4Address(const QString &vChnName, int index, const QString &ip)
{
    uByteArray arr{0x01};
    arr.emplace_back(index);
    int ipArray[4];
    //"192.168.1.1"
    sscanf(ip.toUtf8().data(),"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    int ret= SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setSpecifyIpV4Address(const QString &vChnName, int index, const QString &ip)
{
    uByteArray arr{0x08};
    arr.emplace_back(index);
    int ipArray[4];
    //"192.168.1.1"
    sscanf(ip.toUtf8().data(),"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    int ret= SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setSpecifyIPv6Address(const QString &vChnName, int index, const QString &ip)
{
    uByteArray ipv6Addr;
    unCompressIpv6(ip.toUtf8().data(),ipv6Addr);
    // 将解析后的IPv6地址放入到uByteArray数组中
    uByteArray arr={0x09};
    arr.emplace_back(index);
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    int ret=SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setEthChnLanIpv6(const QString &vChnName, int index, const QString &ip)
{
    uByteArray ipv6Addr;
    unCompressIpv6(ip.toUtf8().data(),ipv6Addr);
    // 将解析后的IPv6地址放入到uByteArray数组中
    uByteArray arr={0x04};
    arr.emplace_back(index);
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    int ret=SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setEcuVlanId(const QString &vChnName, int index, c_uint16_t vlanId)
{
    uByteArray arr{0x07};
    arr.emplace_back(index);
    uByteArray tmpArr;
    tmpArr.resize(2);
    memcpy(tmpArr.data(), &vlanId, sizeof(vlanId));
    std::reverse(tmpArr.begin(), tmpArr.end());
    arr.emplace_back(tmpArr[0]);
    arr.emplace_back(tmpArr[1]);
    int ret=SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setEcuVlanIdIpv6(const QString &vChnName, int index, c_uint16_t vlanId)
{
    uByteArray arr{0x17};
    arr.emplace_back(index);
    uByteArray tmpArr;
    tmpArr.resize(2);
    memcpy(tmpArr.data(), &vlanId, sizeof(vlanId));
    std::reverse(tmpArr.begin(), tmpArr.end());
    arr.emplace_back(tmpArr[0]);
    arr.emplace_back(tmpArr[1]);
    int ret=SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

int DeviceConfig::setTargetEcuIpv6(const QString &vChnName, int index, const QString &ip, c_int8_t mask)
{
    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
    uByteArray ipv6Addr;
    unCompressIpv6(ip.toUtf8().data(),ipv6Addr);
    // 将解析后的IPv6地址放入到uByteArray数组中
    uByteArray arr{0x06};
    arr.emplace_back(index);
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    arr.emplace_back(mask);
    int ret=SendChnSetCmd(vChnName.toUtf8().data(),arr.data(),arr.size());
    return ret;
}

QString DeviceConfig::compressIpv6(const QString &ipV6Str)
{
    for(auto ch : ipV6Str)
    {
        if((ch > '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F'))
        {
            return "";
        }
    }
    return "0";
}

quint32 DeviceConfig::ipStrConvertToInt(const QString &ipStr)
{
    quint32 reval = 0;
    QStringList ipStrList = ipStr.split('.');
    if(ipStrList.size() != 4) return -1;
    for(int i = 0; i < ipStrList.size(); i++)
    {
        bool ok;
        c_uint16_t part = ipStrList[i].toUShort(&ok);
        if(!ok || part > 255) return -1;
        reval |= static_cast<quint32>(part) << ((3 - i) * 8);
    }
    return reval;
}

bool DeviceConfig::processCharacter(QString &macStr)
{
    if(macStr.size() == 0)
    {
        macStr.push_front("00");
    }
    else if(macStr.size() == 1)
    {
        macStr.push_front('0');
    }
    if(macStr.size() > 2) return false;
    for(auto &ch : macStr)
    {
        if(ch >= 'a' && ch <= 'z')
        {
            ch = ch.toUpper();
        }
        if(!((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z')))
        {
            return false;
        }
    }
    return true;
}

bool DeviceConfig::processMacAddress(QString &macStr)
{
    QStringList macAddrList = macStr.split('-');
    if(macAddrList.size() != 6) return false;
    for(auto & macItem : macAddrList)
    {
        int ret = processCharacter(macItem);
        if(ret == false) return false;
    }
    macStr = macAddrList.join('-');
    return true;
}

bool DeviceConfig::isIpv4AddressVaild(const QString &ipStr)
{
    QStringList parts = ipStr.split('.');
    if (parts.size() != 4)
    {
        return false;
    }
    for (const QString& part : parts) {
        bool ok;
        int num = part.toInt(&ok);
        if (!ok || num < 0 || num > 255) {
            return false;
        }
    }
    return true;
}

void DeviceConfig::switchInterfaceSettingStateChange(int num)
{
    int count = ui->tabWidget_3->count();
    if(num > count)
    {
        num = count;
    }
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget_3->widget(i);
        tab->setEnabled(false);
    }
    for(int i = 0; i < num; i++)
    {
        QWidget *tab = ui->tabWidget_3->widget(i);
        tab->setEnabled(true);
    }

}

void DeviceConfig::switchInterfaceSettingStateChangeIpv6(int num)
{
    int count = ui->tabWidget_2->count();
    if(num > count)
    {
        num = count;
    }
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget_2->widget(i);
        tab->setEnabled(false);
    }
    for(int i = 0; i < num; i++)
    {
        QWidget *tab = ui->tabWidget_2->widget(i);
        tab->setEnabled(true);
    }
}

void DeviceConfig::gateWaySettingPageStateChange(int num)
{
    int count = ui->tabWidget->count();
    if(num > count)
    {
        num = count;
    }
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget->widget(i);
        tab->setEnabled(false);
    }
    for(int i = 0; i < num; i++)
    {
        QWidget *tab = ui->tabWidget->widget(i);
        tab->setEnabled(true);
    }
}

void DeviceConfig::gateWaySettingPageStateChangeIpv6(int num)
{
    int count = ui->tabWidget_4->count();
    if(num > count)
    {
        num = count;
    }
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget_4->widget(i);
        tab->setEnabled(false);
    }
    for(int i = 0; i < num; i++)
    {
        QWidget *tab = ui->tabWidget_4->widget(i);
        tab->setEnabled(true);
    }
}

int DeviceConfig::getGateWayPageValidNums()
{
    int num = 0;
    int count = ui->tabWidget->count();
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget->widget(i);
        if(tab->isEnabled())
        {
            num++;
        }
    }
    return num;
}

int DeviceConfig::getGateWayPageValidNumsIpv6()
{
    int num = 0;
    int count = ui->tabWidget_4->count();
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget_4->widget(i);
        if(tab->isEnabled())
        {
            num++;
        }
    }
    return num;
}

int DeviceConfig::getSwicthPageValidNums()
{
    int num = 0;
    int count = ui->tabWidget_3->count();
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget_3->widget(i);
        if(tab->isEnabled())
        {
            num++;
        }
    }
    return num;
}

int DeviceConfig::getSwicthPageValidNumsIpv6()
{
    int num = 0;
    int count = ui->tabWidget_2->count();
    for(int i = 0; i < count ; i++)
    {
        QWidget *tab = ui->tabWidget_2->widget(i);
        if(tab->isEnabled())
        {
            num++;
        }
    }
    return num;
}

bool DeviceConfig::swHasIpConflicts(int num, QString &warnInfo)
{
    QMap<QString, QStringList> mp;
    switch (num)
    {
    case 8:
    {
        QString ip = fixedAddressString(ui->lineswIp_29, ui->lineswIp_30, ui->lineswIp_31, ui->lineswIp_32);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_8");
    }
    case 7:
    {
        QString ip = fixedAddressString(ui->lineswIp_25, ui->lineswIp_26, ui->lineswIp_27, ui->lineswIp_28);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_7");
    }
    case 6:
    {
        QString ip = fixedAddressString(ui->lineswIp_21, ui->lineswIp_22, ui->lineswIp_23, ui->lineswIp_24);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_6");
    }
    case 5:
    {
        QString ip = fixedAddressString(ui->lineswIp_17, ui->lineswIp_18, ui->lineswIp_19, ui->lineswIp_20);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_5");
    }
    case 4:
    {
        QString ip = fixedAddressString(ui->lineswIp_13, ui->lineswIp_14, ui->lineswIp_15, ui->lineswIp_16);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_4");
    }
    case 3:
    {
        QString ip = fixedAddressString(ui->lineswIp_9, ui->lineswIp_10, ui->lineswIp_11, ui->lineswIp_12);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_3");
    }
    case 2:
    {
        QString ip = fixedAddressString(ui->lineswIp_5, ui->lineswIp_6, ui->lineswIp_7, ui->lineswIp_8);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_2");
    }
    case 1:
    {
        QString ip = fixedAddressString(ui->lineswIp_1, ui->lineswIp_2, ui->lineswIp_3, ui->lineswIp_4);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_1");
        break;
    }
    default:
        break;
    }
    bool conflictFlag = false;
    warnInfo.append("Has Conflict {");
    for(auto it = mp.begin(); it != mp.end(); it++)
    {
        QStringList conflictAddr = it.value();
        if(conflictAddr.size() > 1)
        {
            conflictFlag = true;
            warnInfo.append("[");
            for(auto addr : conflictAddr)
            {
                warnInfo.append(addr);
                warnInfo.append(";");
            }
            warnInfo.replace(warnInfo.size() - 1, 1, ']');
            warnInfo.push_back(',');
        }
    }
    warnInfo.replace(warnInfo.size() - 1, 1, '}');
    return conflictFlag;
}

bool DeviceConfig::gwHasipConflicts(int num, QString &warnInfo)
{
    QMap<QString, QStringList> mp;
    switch (num)
    {
    case 5:
    {
        QString ip = fixedAddressString(ui->lineIp_17, ui->lineIp_18, ui->lineIp_19, ui->lineIp_20);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_5");
    }
    case 4:
    {
        QString ip = fixedAddressString(ui->lineIp_13, ui->lineIp_14, ui->lineIp_15, ui->lineIp_16);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_4");
    }
    case 3:
    {
        QString ip = fixedAddressString(ui->lineIp_9, ui->lineIp_10, ui->lineIp_11, ui->lineIp_12);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_3");
    }
    case 2:
    {
        QString ip = fixedAddressString(ui->lineIp_5, ui->lineIp_6, ui->lineIp_7, ui->lineIp_8);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_2");
    }
    case 1:
    {
        QString ip = fixedAddressString(ui->lineIp, ui->lineIp_2, ui->lineIp_3, ui->lineIp_4);
        if(ip != "0.0.0.0")
            mp[ip].append("Ipv4_1");
        break;
    }
    default:
        break;
    }
    bool conflictFlag = false;
    warnInfo.append("Has Conflict {");
    for(auto it = mp.begin(); it != mp.end(); it++)
    {
        QStringList conflictAddr = it.value();
        if(conflictAddr.size() > 1)
        {
            conflictFlag = true;
            warnInfo.append("[");
            for(auto addr : conflictAddr)
            {
                warnInfo.append(addr);
                warnInfo.append(";");
            }
            warnInfo.replace(warnInfo.size() - 1, 1, ']');
            warnInfo.push_back(',');
        }
    }
    warnInfo.replace(warnInfo.size() - 1, 1, '}');
    return conflictFlag;
}

void DeviceConfig::installLineEditFilter()
{
    IpLineEditFilter *ipleFilter = new IpLineEditFilter(this);
    ui->lineIp->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp);
    ui->lineIp_2->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_2);
    ui->lineIp_3->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_3);
    ipleFilter->appendLineEdit(ui->lineIp_4);
    ui->lineIp_5->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_5);
    ui->lineIp_6->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_6);
    ui->lineIp_7->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_7);
    ipleFilter->appendLineEdit(ui->lineIp_8);
    ui->lineIp_9->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_9);
    ui->lineIp_10->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_10);
    ui->lineIp_11->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_11);
    ipleFilter->appendLineEdit(ui->lineIp_12);
    ui->lineIp_13->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_13);
    ui->lineIp_14->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_14);
    ui->lineIp_15->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_15);
    ipleFilter->appendLineEdit(ui->lineIp_16);
    ui->lineIp_17->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_17);
    ui->lineIp_18->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_18);
    ui->lineIp_19->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_19);
    ipleFilter->appendLineEdit(ui->lineIp_20);
    ui->lineIp_21->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_21);
    ui->lineIp_22->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_22);
    ui->lineIp_23->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_23);
    ipleFilter->appendLineEdit(ui->lineIp_24);
    ui->lineIp_33->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_33);
    ui->lineIp_34->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_34);
    ui->lineIp_35->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_35);
    ipleFilter->appendLineEdit(ui->lineIp_36);
    ui->lineIp_37->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_37);
    ui->lineIp_38->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_38);
    ui->lineIp_39->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineIp_39);
    ipleFilter->appendLineEdit(ui->lineIp_40);

    ui->le_TestIp1->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1);
    ui->le_TestIp1_2->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_2);
    ui->le_TestIp1_3->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_3);
    ipleFilter->appendLineEdit(ui->le_TestIp1_4);
    ui->le_TestIp1_5->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_5);
    ui->le_TestIp1_6->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_6);
    ui->le_TestIp1_7->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_7);
    ipleFilter->appendLineEdit(ui->le_TestIp1_8);
    ui->le_TestIp1_9->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_9);
    ui->le_TestIp1_10->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_10);
    ui->le_TestIp1_11->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_11);
    ipleFilter->appendLineEdit(ui->le_TestIp1_12);
    ui->le_TestIp1_13->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_13);
    ui->le_TestIp1_14->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_14);
    ui->le_TestIp1_15->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_15);
    ipleFilter->appendLineEdit(ui->le_TestIp1_16);
    ui->le_TestIp1_17->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_17);
    ui->le_TestIp1_18->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_18);
    ui->le_TestIp1_19->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_19);
    ipleFilter->appendLineEdit(ui->le_TestIp1_20);
    ui->le_TestIp1_21->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_21);
    ui->le_TestIp1_22->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_22);
    ui->le_TestIp1_23->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_23);
    ipleFilter->appendLineEdit(ui->le_TestIp1_24);
    ui->le_TestIp1_33->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_33);
    ui->le_TestIp1_34->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_34);
    ui->le_TestIp1_35->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_35);
    ipleFilter->appendLineEdit(ui->le_TestIp1_36);
    ui->le_TestIp1_37->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_37);
    ui->le_TestIp1_38->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_38);
    ui->le_TestIp1_39->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->le_TestIp1_39);
    ipleFilter->appendLineEdit(ui->le_TestIp1_40);

    ui->lineMask->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask);
    ui->lineMask_2->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_2);
    ui->lineMask_3->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_3);
    ipleFilter->appendLineEdit(ui->lineMask_4);
    ui->lineMask_5->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_5);
    ui->lineMask_6->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_6);
    ui->lineMask_7->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_7);
    ipleFilter->appendLineEdit(ui->lineMask_8);
    ui->lineMask_9->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_9);
    ui->lineMask_10->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_10);
    ui->lineMask_11->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_11);
    ipleFilter->appendLineEdit(ui->lineMask_12);
    ui->lineMask_13->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_13);
    ui->lineMask_14->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_14);
    ui->lineMask_15->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_15);
    ipleFilter->appendLineEdit(ui->lineMask_16);
    ui->lineMask_17->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_17);
    ui->lineMask_18->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_18);
    ui->lineMask_19->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_19);
    ipleFilter->appendLineEdit(ui->lineMask_20);
    ui->lineMask_21->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_21);
    ui->lineMask_22->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_22);
    ui->lineMask_23->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_23);
    ipleFilter->appendLineEdit(ui->lineMask_24);
    ui->lineMask_33->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_33);
    ui->lineMask_34->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_34);
    ui->lineMask_35->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_35);
    ipleFilter->appendLineEdit(ui->lineMask_36);
    ui->lineMask_37->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_37);
    ui->lineMask_38->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_38);
    ui->lineMask_39->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineMask_39);
    ipleFilter->appendLineEdit(ui->lineMask_40);

    ui->lineSpeciIp_1->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_1);
    ui->lineSpeciIp_2->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_2);
    ui->lineSpeciIp_3->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_3);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_4);
    ui->lineSpeciIp_5->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_5);
    ui->lineSpeciIp_6->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_6);
    ui->lineSpeciIp_7->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_7);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_8);
    ui->lineSpeciIp_9->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_9);
    ui->lineSpeciIp_10->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_10);
    ui->lineSpeciIp_11->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_11);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_12);
    ui->lineSpeciIp_13->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_13);
    ui->lineSpeciIp_14->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_14);
    ui->lineSpeciIp_15->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_15);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_16);
    ui->lineSpeciIp_17->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_17);
    ui->lineSpeciIp_18->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_18);
    ui->lineSpeciIp_19->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_19);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_20);
    ui->lineSpeciIp_21->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_21);
    ui->lineSpeciIp_22->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_22);
    ui->lineSpeciIp_23->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_23);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_24);
    ui->lineSpeciIp_33->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_33);
    ui->lineSpeciIp_34->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_34);
    ui->lineSpeciIp_35->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_35);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_36);
    ui->lineSpeciIp_37->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_37);
    ui->lineSpeciIp_38->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_38);
    ui->lineSpeciIp_39->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_39);
    ipleFilter->appendLineEdit(ui->lineSpeciIp_40);

    ui->lineswIp_1->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_1);
    ui->lineswIp_2->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_2);
    ui->lineswIp_3->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_3);
    ipleFilter->appendLineEdit(ui->lineswIp_4);
    ui->lineswIp_5->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_5);
    ui->lineswIp_6->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_6);
    ui->lineswIp_7->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_7);
    ipleFilter->appendLineEdit(ui->lineswIp_8);
    ui->lineswIp_9->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_9);
    ui->lineswIp_10->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_10);
    ui->lineswIp_11->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_11);
    ipleFilter->appendLineEdit(ui->lineswIp_12);
    ui->lineswIp_13->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_13);
    ui->lineswIp_14->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_14);
    ui->lineswIp_15->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_15);
    ipleFilter->appendLineEdit(ui->lineswIp_16);
    ui->lineswIp_17->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_17);
    ui->lineswIp_18->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_18);
    ui->lineswIp_19->installEventFilter(ui->lineswIp_19);
    ipleFilter->appendLineEdit(ui->lineswIp_19);
    ipleFilter->appendLineEdit(ui->lineswIp_20);
    ui->lineswIp_21->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_21);
    ui->lineswIp_22->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_22);
    ui->lineswIp_23->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_23);
    ipleFilter->appendLineEdit(ui->lineswIp_24);
    ui->lineswIp_25->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_25);
    ui->lineswIp_26->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_26);
    ui->lineswIp_27->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_27);
    ipleFilter->appendLineEdit(ui->lineswIp_28);
    ui->lineswIp_29->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_29);
    ui->lineswIp_30->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_30);
    ui->lineswIp_31->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswIp_31);
    ipleFilter->appendLineEdit(ui->lineswIp_32);

    ui->lineswMask_1->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_1);
    ui->lineswMask_2->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_2);
    ui->lineswMask_3->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_3);
    ipleFilter->appendLineEdit(ui->lineswMask_4);
    ui->lineswMask_5->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_5);
    ui->lineswMask_6->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_6);
    ui->lineswMask_7->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_7);
    ipleFilter->appendLineEdit(ui->lineswMask_8);
    ui->lineswMask_9->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_9);
    ui->lineswMask_10->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_10);
    ui->lineswMask_11->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_11);
    ipleFilter->appendLineEdit(ui->lineswMask_12);
    ui->lineswMask_13->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_13);
    ui->lineswMask_14->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_14);
    ui->lineswMask_15->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_15);
    ipleFilter->appendLineEdit(ui->lineswMask_16);
    ui->lineswMask_17->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_17);
    ui->lineswMask_18->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_18);
    ui->lineswMask_19->installEventFilter(ui->lineswMask_19);
    ipleFilter->appendLineEdit(ui->lineswMask_19);
    ipleFilter->appendLineEdit(ui->lineswMask_20);
    ui->lineswMask_21->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_21);
    ui->lineswMask_22->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_22);
    ui->lineswMask_23->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_23);
    ipleFilter->appendLineEdit(ui->lineswMask_24);
    ui->lineswMask_25->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_25);
    ui->lineswMask_26->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_26);
    ui->lineswMask_27->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_27);
    ipleFilter->appendLineEdit(ui->lineswMask_28);
    ui->lineswMask_29->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_29);
    ui->lineswMask_30->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_30);
    ui->lineswMask_31->installEventFilter(ipleFilter);
    ipleFilter->appendLineEdit(ui->lineswMask_31);
    ipleFilter->appendLineEdit(ui->lineswMask_32);
}

int DeviceConfig::saveUserConfigByChannel(const QString &realChnName)
{
    if(realChnName.isEmpty())
    {
        QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
        return NO_PORT_FOUND;
    }
    char deviceNameBuffer[100]{0};
    quint8 bufferLen{100};
    auto &&ret{GetDeviceNameByChn(realChnName.toLatin1().data(),deviceNameBuffer,bufferLen)};
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Save Failed!"),tr("Get device name failed.%1").arg(getReturnCodeStr(ret)));
        return ret;
    }
    ret = SaveUserConfig(deviceNameBuffer);
    QString text=ret==SUCCESS?tr("Save config to device success!"):tr("Save config failed! %1").arg(getReturnCodeStr(ret));
    QMessageBox::information(this,"Info",text);
    return ret;
}


void DeviceConfig::onCanNumChange(int num)
{
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kCanSettings),num,"CAN");
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kCanCyclicMessage),num,"CAN");
}

void DeviceConfig::onLinNumChange(int num)
{
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kLinSettings),num,"LIN");
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kLinCyclicMessage),num,"LIN");
}

void DeviceConfig::onFxrNumChange(int num)
{
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kFxrSettings),num,"FlexRay");
}

void DeviceConfig::onEthNumChange(int num)
{
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kEthSettings),num,"Ethernet");
}

void DeviceConfig::onA2BNumChange(int num)
{
    setRowItemCount(getHardwareItem(TreeWidgetHardwareRow::kA2BSettings),num,"A2B");
}

void DeviceConfig::onDeviceNumChange(const QString  deviceNames)
{
    auto topItem{getHardwareItem(TreeWidgetHardwareRow::kDeviceList)};
    if(topItem==nullptr)
        return;
    QString names{deviceNames};
    auto nameList{names.split(',',Qt::SkipEmptyParts)};
    auto childCount{topItem->childCount()};
    bool needFlush=false;
    if(childCount==0&&nameList.size()>0)
        needFlush=true;
    if(nameList.size()<childCount) //设备减少了
    {
        needFlush=true;
        for(int i{childCount};i>0;--i)
        {
            auto child{topItem->takeChild(i-1)};
            topItem->removeChild(child);
            delete child;
        }

        foreach(const auto &itemName,nameList)
        {
            auto item{new QTreeWidgetItem(topItem,SecondLevelItem)};
            item->setText(0,itemName);
        }
    }
    else
    {
        for(auto i=childCount;i<nameList.size();i++){
            auto item{new QTreeWidgetItem(topItem,SecondLevelItem)};
            item->setText(0,nameList.at(i));
        }
    }
    if(needFlush)
    {
        if(topItem->childCount()>0)
        {
            ui->treeWidget->setCurrentItem(topItem->child(0));
            queryChildItemData(0,1);
        }
        else
        {
           ui->treeWidget->setCurrentItem(topItem);
           queryParentItemData((int)TreeWidgetHardwareRow::kDeviceList);
        }
    }
}

void DeviceConfig::onPortNameChanged(const QString &text)
{
    if(!text.isEmpty())
    {
        ChannelType type = Channel::getTypeByStr(text);
        QStringList itemList;
        if(type == CAN)
        {
            itemList << "CAN STD" << "CAN FD";
            ui->tblPeriodicMsg->horizontalHeaderItem(kCMBrs)->setText("Brs");
            ui->tblPeriodicMsg->hideColumn(kChecksum);
            ui->tblPeriodicMsg->hideColumn(kUserChecksum);
        }
        else if(type == LIN)
        {
            itemList << "LIN STD";
            //ui->tblPeriodicMsg->horizontalHeaderItem(kCMBrs)->setText("Checksum");

            //lin 隐藏e2e列
            ui->tblPeriodicMsg->hideColumn(kCMBrs);
            ui->tblPeriodicMsg->showColumn(kChecksum);
            ui->tblPeriodicMsg->showColumn(kUserChecksum);
        }

        for(int i =0;i<ui->tblPeriodicMsg->rowCount();++i)
        {
            QComboBox *cb = static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(i,3));
            cb->clear();
            cb->addItems(itemList);
        }
    }
}

void DeviceConfig::on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item)
{ 
    QSignalBlocker blocker(ui->tblPeriodicMsg);
    const QString text = item->text();
    if(text.isEmpty()) return;

    const int col = item->column();
    if(col == kCMDelay || col == kCMPeriod)
    {
        QRegExp rx("^[0-9]{0,5}$");
        if(!rx.exactMatch(text))
        {
            AppMessageBox::information(this,tr("Input Error"),tr("Only values between 0 and 99999 can be entered."));
            item->setText("0");
        }
        return;
    }

    //id和data需要根据类型来处理
    QComboBox *typeCb = static_cast<QComboBox*>(ui->tblPeriodicMsg->cellWidget(item->row(),kCMFrameType));
    const QString typeStr = typeCb->currentText();
    if(typeStr.isEmpty())
        return;
    if(col == kCMId)
    {
        auto [idRegExp,errorTip] = getCycMsgIdReAndTip(typeStr);
                if(idRegExp.exactMatch(text))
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
            AppMessageBox::information(this,tr("Input Error"),errorTip);
            item->setText("");
        }
    }
    else if(col == kCMData)
    {
        auto [idRegExp,errorTip] = getCycMsgDataReAndTip(typeStr,getPackageCb(ui->tblPeriodicMsg->cellWidget(item->row(),kCMBrs))->isChecked());
                QString dataStr = text.simplified();
                dataStr.replace(" ","");
                QString showStr;
                if(idRegExp.exactMatch(dataStr))
        {
            QByteArray arr=QByteArray::fromHex(dataStr.toLatin1());
            showStr=QString(arr.toHex(' ').toUpper());
        }
        else
        {
            AppMessageBox::information(this,tr("Input Error"),errorTip);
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
        //        if(getPackageCb(ui->tblLIN1SST->cellWidget(row,2))->isChecked())
        //        {
        QString dataStr = text.simplified();
        dataStr.replace(" ","");
        QRegExp rx("^[0-9A-Fa-f]{0,16}$");
        QString showStr;
        if(rx.exactMatch(dataStr))
        {
            QByteArray arr=QByteArray::fromHex(dataStr.toLatin1());
            showStr=QString(arr.toHex(' ').toUpper());//输入转大写
        }else {
            QMessageBox::warning(this, "Warning", "Input is not a valid hexadecimal string or Input exceeds 16 characters!");
        }
        item->setText(showStr);
        //        }
        //        else
        //        {
        //            QString dataStr = text.simplified();
        //            dataStr.replace(" ","");
        //            QRegExp rx("^[0-9A-Fa-f]{0,18}$");
        //            QString showStr;
        //            if(rx.exactMatch(dataStr))
        //            {
        //                QByteArray arr=QByteArray::fromHex(dataStr.toLatin1());
        //                showStr=QString(arr.toHex(' ').toUpper());//输入转大写
        //            }else {
        //                QMessageBox::warning(this, "Warning", "Input is not a valid hexadecimal string or Input exceeds 18 characters!");
        //            }
        //            item->setText(showStr);
        //        }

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
        ui->tblLIN1SST->item(i,2)->setText("");
        getPackageCb(ui->tblLIN1SST->cellWidget(i,3))->setChecked(false);

    }
}

void DeviceConfig::on_comboBox_2_currentIndexChanged(int index)
{
    if(ui->fxrGroupBox->title().split(":").size()<2)
        return;

    QString vChnName = AppSingleton<DeviceLinkManager>::instance().getVirualName(ui->fxrGroupBox->title().split(":")[1]);
    if (!vChnName.contains("-"))
        return;
    int chnIdx = vChnName.split("-").at(1).toInt();
    if(index==0)
    {
        ui->checkBox_isEnableFlexRayChannel2->hide();
    }
    else
    {
        ui->checkBox_isEnableFlexRayChannel2->show();
    }
    queryFxrSettings(chnIdx);
}

void DeviceConfig::on_btnCan1BtList_clicked()
{
    clearSamplePointText(false);
    auto item=ui->treeWidget->currentItem();
    int chnIdx=0;
    if(item->parent()) //点击到子节点
    {
        chnIdx = item->parent()->indexOfChild(item);
    }
    else //点击到父节点
    {
        chnIdx=0;
    }
    const QString vChnName = QString("CAN-%1").arg(chnIdx+1);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    SamplePoint sample;
    memset(&sample,0,sizeof(sample));
    sample.baudrate=ui->canFreq1->currentData().toInt();
    int num=getSampleList(rChnName,sample.baudrate,false);
    if(num)
    {
        ui->leCan1BtSpt->clear();
        for(int i=0;i<num;i++){
            ui->leCan1BtSpt->addItem(QString::number(aSamplePoint[i].sample,'f',2),aSamplePoint[i].sample);
        }
        int index=ui->leCan1BtSpt->currentIndex();
        ui->leCan1BtPrs->setText(QString::number(aSamplePoint[index].pro_seg,10));
        ui->leCan1BtPs1->setText(QString::number(aSamplePoint[index].phase_seg1,10));
        ui->leCan1BtPs2->setText(QString::number(aSamplePoint[index].phase_seg2,10));
        ui->leCan1BtSjw->setText(QString::number(aSamplePoint[index].rJumpwidth,10));
        ui->leCan1BtBrp->setText(QString::number(aSamplePoint[index].preDivider,10));
    }
}

void DeviceConfig::on_btnCan1FDBtList_clicked()
{
    clearSamplePointText(true);
    auto item=ui->treeWidget->currentItem();
    int chnIdx=0;
    if(item->parent()) //点击到子节点
    {
        chnIdx = item->parent()->indexOfChild(item);
    }
    else //点击到父节点
    {
        chnIdx=0;
    }
    const QString vChnName = QString("CAN-%1").arg(chnIdx+1);
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;

    SamplePoint sample;
    memset(&sample,0,sizeof(sample));
    sample.baudrate=ui->fdDataFreq1->currentData().toInt();
    int num=getSampleList(rChnName,sample.baudrate,true);
    if(num)
    {
        ui->leCan1FDBtSpt->clear();
        for(int i=0;i<num;i++)
        {
            ui->leCan1FDBtSpt->addItem(QString::number(dSamplePoint[i].sample,'f',2),dSamplePoint[i].sample);
        }
        int index=ui->leCan1BtSpt->currentIndex();
        ui->leCan1FDBtPrs->setText(QString::number(dSamplePoint[index].pro_seg,10));
        ui->leCan1FDBtPs1->setText(QString::number(dSamplePoint[index].phase_seg1,10));
        ui->leCan1FDBtPs2->setText(QString::number(dSamplePoint[index].phase_seg2,10));
        ui->leCan1FDBtSjw->setText(QString::number(dSamplePoint[index].rJumpwidth,10));
        ui->leCan1FDBtBrp->setText(QString::number(dSamplePoint[index].preDivider,10));
    }
}

void DeviceConfig::on_pushButton_newCanID_clicked()
{
    ui->tableWidget_canIdList->insertRow(ui->tableWidget_canIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_canIdList->setItem(ui->tableWidget_canIdList->rowCount()-1,0,newItem);
    auto deleteItem{new QPushButton{tr("Delete")}};
    connect(deleteItem,&QPushButton::clicked,[&](){
        ui->tableWidget_canIdList->removeRow(ui->tableWidget_canIdList->currentRow());
    });
    ui->tableWidget_canIdList->setCellWidget(ui->tableWidget_canIdList->rowCount()-1,1,deleteItem);
}

void DeviceConfig::on_pushButton_clearCanIdList_clicked()
{
    clearIdListTable(ui->tableWidget_canIdList);
}

void DeviceConfig::on_CanIdFilterCombox_currentIndexChanged(int index)
{
    if(ui->CanIdFilterCombox->currentIndex()==0)
    {
        ui->label_10->setEnabled(false);
        ui->comboBox_canMode->setEnabled(false);
        ui->stackedWidget_2->setCurrentIndex(0);
        ui->stackedWidget_2->setEnabled(0);
        return;
    }
    else
    {
        ui->label_9->setEnabled(true);
        ui->label_10->setEnabled(true);
        ui->label_11->setEnabled(true);
        ui->IdFilterBox->setEnabled(true);

        ui->comboBox_canProtocol->setEnabled(true);
        ui->comboBox_canMode->setEnabled(true);
        ui->comboBox_canDirection->setEnabled(true);
        ui->stackedWidget_2->setEnabled(true);
        ui->stackedWidget_2->setCurrentIndex(index-1);
    }
}

void DeviceConfig::on_LinidFilterCobox_currentIndexChanged(int index)
{
    if(ui->LinidFilterCobox->currentIndex()==0)
    {
        ui->label_19->setEnabled(false);
        ui->comboBox_linMode->setEnabled(false);
        ui->stackedWidget_3->setCurrentIndex(0);
        ui->stackedWidget_3->setEnabled(false);
        return;
    }
    else
    {
        ui->label_17->setEnabled(true);
        ui->label_19->setEnabled(true);
        ui->linidfilterBox->setEnabled(true);
        ui->comboBox_linMode->setEnabled(true);
        ui->comboBox_linDirection->setEnabled(true);
        ui->stackedWidget_3->setEnabled(true);
        ui->stackedWidget_3->setCurrentIndex(index-1);
    }

}

void DeviceConfig::on_pushButton_newLinID_clicked()
{
    ui->tableWidget_linIdList->insertRow(ui->tableWidget_linIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_linIdList->setItem(ui->tableWidget_linIdList->rowCount()-1,0,newItem);
    auto deleteItem{new QPushButton{tr("Delete")}};
    connect(deleteItem,&QPushButton::clicked,[&](){
        ui->tableWidget_linIdList->removeRow(ui->tableWidget_linIdList->currentRow());
    });
    ui->tableWidget_linIdList->setCellWidget(ui->tableWidget_linIdList->rowCount()-1,1,deleteItem);
}

void DeviceConfig::on_pushButton_clearLinIdList_clicked()
{
    clearIdListTable(ui->tableWidget_linIdList);
}

void DeviceConfig::on_checkBox_enableCanFD_toggled(bool checked)
{
    ui->gpCan1FDBtConfig->setEnabled(checked);
}

void DeviceConfig::on_rbCan1StdRateCtv_toggled(bool checked)
{
    enableTheseWidget(checked);
}

void DeviceConfig::on_rbCan1FDRateCtv_toggled(bool checked)
{
    enableTheseCanFdWidget(checked);
}

void DeviceConfig::on_canFreq1_activated(int index)
{
    Q_UNUSED(index);
    on_btnCan1BtList_clicked();
}

void DeviceConfig::on_fdDataFreq1_activated(int index)
{
    Q_UNUSED(index);
    on_btnCan1FDBtList_clicked();
}

void DeviceConfig::clearSamplePointText(bool isCanfd)
{
    if(isCanfd)
    {
        ui->leCan1FDBtSpt->clear();
        ui->leCan1FDBtPrs->clear();
        ui->leCan1FDBtPs1->clear();
        ui->leCan1FDBtPs2->clear();
        ui->leCan1FDBtSjw->clear();
        ui->leCan1FDBtBrp->clear();
        return;
    }
    ui->leCan1BtSpt->clear();
    ui->leCan1BtPrs->clear();
    ui->leCan1BtPs1->clear();
    ui->leCan1BtPs2->clear();
    ui->leCan1BtSjw->clear();
    ui->leCan1BtBrp->clear();
}

void DeviceConfig::showGateWaySettingItem()
{
    ui->gateWayIpWidget->show();
}

void DeviceConfig::hideGateWaySettingItem()
{
    ui->gateWayIpWidget->hide();
}

void DeviceConfig::on_checkBox_isEnableFlexRayChannel2_clicked(bool checked)
{
    if(ui->fxrGroupBox->title().split(":").size()<2)
        return;
    QString curFrVirtulName{ui->fxrGroupBox->title().split(":")[1]};
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(curFrVirtulName);
    if(rChnName.isEmpty())
    {
        sawarn<<"Real channel empty.";
        return;
    }
    c_int8_t enable{0};
    if(checked)
    {
        enable=1;
    }
    auto ret{SetInsideAssistNodeEnable(rChnName.toLatin1().data(),enable)};
    if(ret!=0)
    {
        ui->checkBox_isEnableFlexRayChannel2->setChecked(!checked);
        QMessageBox::information(this,tr("Information"),tr("Set FlexRay Channel-2 failed!!!\nError code：%1").arg(ret));
        return;
    }
}


void DeviceConfig::on_le_PhyAddress_editingFinished()
{
    QString processedStr = ui->le_PhyAddress->text();
    bool ret = processCharacter(processedStr);
    if(!ret)
    {
        QMessageBox::warning(this, tr("Warning"), tr("Mac Address Setting Error: [1]"));
        ui->le_PhyAddress->setText(lastMac1);
        return;
    }
    ui->le_PhyAddress->blockSignals(true);
    ui->le_PhyAddress->setText(processedStr);
    lastMac1 = processedStr;
    ui->le_PhyAddress->blockSignals(false);
}

void DeviceConfig::on_le_PhyAddress_3_editingFinished()
{
    QString processedStr = ui->le_PhyAddress_3->text();
    bool ret = processCharacter(processedStr);
    if(!ret)
    {
        QMessageBox::warning(this, tr("Warning"), tr("Mac Address Setting Error: [2]"));
        ui->le_PhyAddress_3->setText(lastMac2);
        return;
    }
    ui->le_PhyAddress_3->blockSignals(true);
    ui->le_PhyAddress_3->setText(processedStr);
    lastMac2 = processedStr;
    ui->le_PhyAddress_3->blockSignals(false);
}

void DeviceConfig::on_le_PhyAddress_4_editingFinished()
{
    QString processedStr = ui->le_PhyAddress_4->text();
    bool ret = processCharacter(processedStr);
    if(!ret)
    {
        QMessageBox::warning(this, tr("Warning"), tr("Mac Address Setting Error: [3]"));
        ui->le_PhyAddress_4->setText(lastMac3);
        return;
    }
    ui->le_PhyAddress_4->blockSignals(true);
    ui->le_PhyAddress_4->setText(processedStr);
    lastMac3 = processedStr;
    ui->le_PhyAddress_4->blockSignals(false);
}

void DeviceConfig::on_le_PhyAddress_5_editingFinished()
{
    QString processedStr = ui->le_PhyAddress_5->text();
    bool ret = processCharacter(processedStr);
    if(!ret)
    {
        QMessageBox::warning(this, tr("Warning"), tr("Mac Address Setting Error: [4]"));
        ui->le_PhyAddress_5->setText(lastMac4);
        return;
    }
    ui->le_PhyAddress_5->blockSignals(true);
    ui->le_PhyAddress_5->setText(processedStr);
    lastMac4 = processedStr;
    ui->le_PhyAddress_5->blockSignals(false);
}

void DeviceConfig::on_le_PhyAddress_6_editingFinished()
{
    QString processedStr = ui->le_PhyAddress_6->text();
    bool ret = processCharacter(processedStr);
    if(!ret)
    {
        QMessageBox::warning(this, tr("Warning"), tr("Mac Address Setting Error: [5]"));
        ui->le_PhyAddress_6->setText(lastMac5);
        return;
    }
    ui->le_PhyAddress_6->blockSignals(true);
    ui->le_PhyAddress_6->setText(processedStr);
    lastMac5 = processedStr;
    ui->le_PhyAddress_6->blockSignals(false);
}

void DeviceConfig::on_le_PhyAddress_7_editingFinished()
{
    QString processedStr = ui->le_PhyAddress_7->text();
    bool ret = processCharacter(processedStr);
    if(!ret)
    {
        QMessageBox::warning(this, tr("Warning"), tr("Mac Address Setting Error: [6]"));
        ui->le_PhyAddress_7->setText(lastMac6);
        return;
    }
    ui->le_PhyAddress_7->blockSignals(true);
    ui->le_PhyAddress_7->setText(processedStr);
    lastMac6 = processedStr;
    ui->le_PhyAddress_7->blockSignals(false);
}

void DeviceConfig::on_pb_AddArp_clicked()
{
    int rows = ui->tableWidget->rowCount();
    if(rows == 5)
    {
        QMessageBox::information(this, tr("Prompt"), tr("Supports up to 5 IP addresses and 5 MAC addresses."));
        return;
    }
    ui->tableWidget->insertRow(rows);
    QTableWidgetItem *newIpItem = new QTableWidgetItem("0.0.0.0");
    QTableWidgetItem *newMacItem = new QTableWidgetItem("00-00-00-00-00-00");
    ui->tableWidget->setItem(rows, 0, newIpItem);
    ui->tableWidget->setItem(rows, 1, newMacItem);
}

void DeviceConfig::on_pb_DeleteArp_clicked()
{
    auto selItems = ui->tableWidget->selectedItems();
    if(selItems.size() == 0) return;
    int row = selItems[0]->row();
    QString ipAddr = ui->tableWidget->item(row, 0)->text();
    QString macAddr = ui->tableWidget->item(row, 1)->text();
    if(QMessageBox::Yes == QMessageBox::question(this, tr("Prompt"), tr("Are you sure you want to delete this entry? [ip: %1, mac: %2]").arg(ipAddr,macAddr)))
    {
        ui->tableWidget->removeRow(selItems[0]->row());
    }
}

void DeviceConfig::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    int column = item->column();
    if(column == 1)
    {
        QString macStr = item->text();
        int ret = processMacAddress(macStr);
        if(ret)
        {
            item->setText(macStr);
        }
        else
        {
            QMessageBox::information(this, tr("Address Format Invalid"), QString("Invalid Mac Address. [%1]").arg(macStr));
            item->setText("00-00-00-00-00-00");
        }
    }
    else if(column == 0)
    {
        QString ipStr = item->text();
        int ret = isIpv4AddressVaild(ipStr);
        if(ret)
        {
            item->setText(ipStr);
        }
        else
        {
            QMessageBox::information(this, tr("Address Format Invalid"), QString("Invalid Ip Address. [%1]").arg(ipStr));
            item->setText("0.0.0.0");
        }
    }
}

void DeviceConfig::on_rb_autoSearching_toggled(bool checked)
{
    if(!checked)
        return;
    ui->cb_customMode->setEnabled(false);
}

void DeviceConfig::on_rb_menu_toggled(bool checked)
{
    if(!checked)
        return;
    ui->cb_customMode->setEnabled(true);
}

void DeviceConfig::on_pushButtonSave_clicked()
{
    on_btnApply_clicked();

    switch (ui->stackedWidget->currentIndex())
    {
    case IndexDeviceInfo:
    {
        saveConfig();
        break;
    }
    case IndexCyclicMessage:
    {
        if(!ui->cycMsgListGb->isEnabled())
        {
            QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
            return;
        }
        auto list=ui->cycMsgListGb->title().split(":");
        if(list.size()<2)
            return;
        auto &&realChannelName=list.at(1);
        saveUserConfigByChannel(realChannelName);
        break;
    }

    case IndexCanSettings:
    {
        if(!ui->canGroupBox->isEnabled())
        {
            QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
            return;
        }
        QStringList strList=ui->canGroupBox->title().split(":");
        if(strList.size()<2)
            return;

        auto &&realChannelName{strList[1]};
        qDebug()<<realChannelName;
        saveUserConfigByChannel(realChannelName);
        break;
    }
    case IndexLinSettings:
    {
        if(!ui->linGroupBox->isEnabled())
        {
            QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
            return;
        }
        auto list=ui->linGroupBox->title().split(":");
        if(list.size()<2)
            return;

        auto &&realChannelName{list.at(1)};
        saveUserConfigByChannel(realChannelName);
        break;
    }
        break;
    case IndexFxrSettings:
    {

        if(!ui->fxrGroupBox->isEnabled())
        {
            QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
            return;
        }
        auto list=ui->fxrGroupBox->title().split(":");
        if(list.size()<2)
            return;

        auto &&realChannelName{list.at(1)};
        saveUserConfigByChannel(realChannelName);
        break;
    }
        break;
    case IndexEthSettings:
    {
        if(!ui->ethnetSet->isEnabled())
        {
            QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
            return;
        }
        auto list=ui->ethnetSet->title().split(":");
        if(list.size()<2)
            return;
        auto&& vChnName = list.at(1);
        QString tmpVChnName = vChnName.mid(0, vChnName.indexOf('('));
        saveUserConfigByChannel(tmpVChnName);
        break;
    }
    case IndexA2BSettings:
        break;
    default:
        Q_ASSERT(false);
        break;
    }
}


void DeviceConfig::on_checkBox_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Vlan->setEnabled(true);
    else
        ui->sp_Vlan->setEnabled(false);
}

void DeviceConfig::on_cb_router_vlan_1_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_18->setEnabled(true);
    else
        ui->spinBox_18->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_1_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_7->setEnabled(true);
    else
        ui->spinBox_7->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_2_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_8->setEnabled(true);
    else
        ui->spinBox_8->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_3_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_9->setEnabled(true);
    else
        ui->spinBox_9->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_4_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_11->setEnabled(true);
    else
        ui->spinBox_11->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_5_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_12->setEnabled(true);
    else
        ui->spinBox_12->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_6_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_13->setEnabled(true);
    else
        ui->spinBox_13->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_7_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_16->setEnabled(true);
    else
        ui->spinBox_16->setEnabled(false);
}

void DeviceConfig::on_sp_gatewayvlan_8_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBox_17->setEnabled(true);
    else
        ui->spinBox_17->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_1_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_1->setEnabled(true);
    else
        ui->sp_VlanIpv6_1->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_2_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_2->setEnabled(true);
    else
        ui->sp_VlanIpv6_2->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_3_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_3->setEnabled(true);
    else
        ui->sp_VlanIpv6_3->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_4_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_4->setEnabled(true);
    else
        ui->sp_VlanIpv6_4->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_5_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_5->setEnabled(true);
    else
        ui->sp_VlanIpv6_5->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_6_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_6->setEnabled(true);
    else
        ui->sp_VlanIpv6_6->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_7_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_7->setEnabled(true);
    else
        ui->sp_VlanIpv6_7->setEnabled(false);
}

void DeviceConfig::on_sp_gateway_ipv6_vlan_8_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_VlanIpv6_8->setEnabled(true);
    else
        ui->sp_VlanIpv6_8->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_1_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_1->setEnabled(true);
    else
        ui->spinBoxsw_1->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_2_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_2->setEnabled(true);
    else
        ui->spinBoxsw_2->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_3_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_3->setEnabled(true);
    else
        ui->spinBoxsw_3->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_4_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_4->setEnabled(true);
    else
        ui->spinBoxsw_4->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_5_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_5->setEnabled(true);
    else
        ui->spinBoxsw_5->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_6_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_6->setEnabled(true);
    else
        ui->spinBoxsw_6->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_7_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_7->setEnabled(true);
    else
        ui->spinBoxsw_7->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv4Vlan_8_stateChanged(int arg1)
{
    if(arg1)
        ui->spinBoxsw_8->setEnabled(true);
    else
        ui->spinBoxsw_8->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_1_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw1->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw1->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_2_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw2->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw2->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_3_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw3->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw3->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_4_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw4->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw4->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_5_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw5->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw5->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_6_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw6->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw6->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_7_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw7->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw7->setEnabled(false);
}

void DeviceConfig::on_cb_brageIpv6Vlan_8_stateChanged(int arg1)
{
    if(arg1)
        ui->sp_Ipv6Vlansw8->setEnabled(true);
    else
        ui->sp_Ipv6Vlansw8->setEnabled(false);
}

void DeviceConfig::setSpinBoxState(QCheckBox *checkbox, QSpinBox *spinbox, quint16 vlanId)
{
    if(vlanId&0x1<<15)
    {
        checkbox->setChecked(true);
        spinbox->setEnabled(true);
    }
    else
    {
        checkbox->setChecked(false);
        spinbox->setEnabled(false);
    }
    spinbox->setValue(vlanId&~(0x1<<15));
}


void DeviceConfig::on_ckIsFR1DbUsed_stateChanged(int arg1)
{
    for(int row=0;row<ui->tblFR1Protocol->rowCount();row++)
    {
        auto objItem=ui->tblFR1Protocol->item(row,FxrTableColumn::kFTDatabase);
        if(objItem)
        {
            if(arg1)
                objItem->setFlags(objItem->flags()|(Qt::ItemIsEditable));
            else
                objItem->setFlags(objItem->flags()&(~Qt::ItemIsEditable));
        }
    }
}

QTreeWidgetItem *DeviceConfig::getHardwareItem(TreeWidgetHardwareRow index)
{
    auto topitem=ui->treeWidget->topLevelItem(0);
    return topitem->child((int)index);
}

void DeviceConfig::on_groupBox_linMain_clicked(bool checked)
{
    if(checked)
    {
        ui->label_19->setEnabled(ui->LinidFilterCobox->currentIndex()!=DeBusDevice::NoIdFilter);
        ui->comboBox_linMode->setEnabled(ui->LinidFilterCobox->currentIndex()!=DeBusDevice::NoIdFilter);
        ui->stackedWidget_3->setEnabled(ui->LinidFilterCobox->currentIndex()!=DeBusDevice::NoIdFilter);
    }
}


void DeviceConfig::on_groupBox_canMain_clicked(bool checked)
{
    if(checked)
    {
        ui->label_10->setEnabled(ui->CanIdFilterCombox->currentIndex()!=DeBusDevice::NoIdFilter);
        ui->comboBox_canMode->setEnabled(ui->CanIdFilterCombox->currentIndex()!=DeBusDevice::NoIdFilter);
        ui->stackedWidget_2->setEnabled(ui->CanIdFilterCombox->currentIndex()!=DeBusDevice::NoIdFilter);
    }
}


void DeviceConfig::on_tb_leftChannel_clicked()
{
    QStringList maskList;
    if (ui->le_leftChannels->text().isEmpty())
    {
        GetSelectSlotsDialog dialog(maskList);
        QList<c_uint8_t> maskList = dialog.getSelectSlotsExt();
        QStringList maskStrList;
        for (const auto &mask: maskList)
        {
            maskStrList.append(QString::number(mask));
        }
        ui->le_leftChannels->setText(maskStrList.join(","));
    }
    else
    {
        GetSelectSlotsDialog dialog(ui->le_leftChannels->text().split(','));
        QList<c_uint8_t> maskList = dialog.getSelectSlotsExt();
        QStringList maskStrList;
        for (const auto &mask: maskList)
        {
            maskStrList.append(QString::number(mask));
        }
        ui->le_leftChannels->setText(maskStrList.join(","));
    }

}

void DeviceConfig::on_tb_rightChannel_clicked()
{
    QStringList maskList;
    if (ui->le_rightChannels->text().isEmpty())
    {
        GetSelectSlotsDialog dialog(maskList);
        QList<c_uint8_t> maskList = dialog.getSelectSlotsExt();
        QStringList maskStrList;
        for (const auto &mask: maskList)
        {
            maskStrList.append(QString::number(mask));
        }
        ui->le_rightChannels->setText(maskStrList.join(","));
    }
    else
    {
        maskList = ui->le_rightChannels->text().split(',');
        GetSelectSlotsDialog dialog(maskList);
        QList<c_uint8_t> maskList = dialog.getSelectSlotsExt();
        QStringList maskStrList;
        for (const auto &mask: maskList)
        {
            maskStrList.append(QString::number(mask));
        }
        ui->le_rightChannels->setText(maskStrList.join(","));
    }

}

void DeviceConfig::on_rb_masterMode_toggled(bool checked)
{
    if (checked)
    {
        ui->gb_updownstreamSettings->setEnabled(true);
        ui->gb_i2sSettings->setEnabled(true);
        ui->gb_othernodesSettings->setEnabled(true);
    }
}

void DeviceConfig::on_rb_slaveMode_toggled(bool checked)
{
    if (checked)
    {
        ui->gb_updownstreamSettings->setEnabled(false);
        ui->gb_i2sSettings->setEnabled(false);
        ui->gb_othernodesSettings->setEnabled(false);
    }
}

void DeviceConfig::on_pb_discovery_clicked()
{
    QString rChnName = ui->gb_A2b->title().split(":").last();
    if (rChnName.isEmpty())
        return;
    int ret = setRespCycle(rChnName.toUtf8().data(), ui->le_respcycles->text().toUInt(nullptr, 16));
    c_uint8_t slaveNumber = 0;
    ret = findSlaveNodes(rChnName.toUtf8().data(), &slaveNumber);
    if (ret) return;
    ui->cb_nodeIndexs->clear();
    QStringList slaveList;
    for (int i = 0; i < slaveNumber; i++)
    {
        slaveList << QString("Slave%1").arg(i);
    }
    ui->cb_nodeIndexs->addItems(slaveList);
    QString vChnName = AppSingleton<DeviceLinkManager>::instance().getVirualName(rChnName);
}

void DeviceConfig::on_pb_subNodeConfig_clicked()
{
    QString rChnName = ui->gb_A2b->title().split(":").last();
    if (rChnName.isEmpty())
        return;
    int index = ui->cb_nodeIndexs->currentIndex();
    A2BSlaveNodePara para;
    para.slaveIndex = index;
    para.i2cCfg = ui->le_subI2cCfg->text().toUInt(nullptr, 16);
    para.i2sCfg = ui->le_subI2sCfg->text().toUInt(nullptr, 16);
    para.dnMask0 = ui->le_subDnmask0->text().toUInt(nullptr, 16);
    para.dnMask1 = ui->le_subDnmask1->text().toUInt(nullptr, 16);
    para.dnMask2 = ui->le_subDnmask2->text().toUInt(nullptr, 16);
    para.dnMask3 = ui->le_subDnmask3->text().toUInt(nullptr, 16);
    para.dnSlots = ui->le_subDnSlots->text().toUInt(nullptr, 16);
    para.fmtSlot = ui->le_subSlotFmt->text().toUInt(nullptr, 16);
    para.i2sgCfg = ui->le_subI2sGcfg->text().toUInt(nullptr, 16);
    para.upMask0 = ui->le_subUpmask0->text().toUInt(nullptr, 16);
    para.upMask1 = ui->le_subUpmask1->text().toUInt(nullptr, 16);
    para.upMask2 = ui->le_subUpmask2->text().toUInt(nullptr, 16);
    para.upMask3 = ui->le_subUpmask3->text().toUInt(nullptr, 16);
    para.upSlots = ui->le_subUpslots->text().toUInt(nullptr, 16);
    para.dnOffset = ui->le_subDnoffset->text().toUInt(nullptr, 16);
    para.idnSlots = ui->le_subLdnSLots->text().toUInt(nullptr, 16);
    para.iupSlots = ui->le_subLupSLots->text().toUInt(nullptr, 16);
    para.upOffset = ui->le_subUpoffset->text().toUInt(nullptr, 16);
    int ret = setSlavePara(rChnName.toUtf8().data(), &para, 1);
    if (ret)
    {
        qDebug() << __LINE__;
        return;
    }
    ret = configSlaveParaToNodes(rChnName.toUtf8().data());

    ret = setSlaveNodeWireLength(rChnName.toUtf8().data(), index, ui->le_cableLenght->text().toUInt());

}

void DeviceConfig::on_ck_injectVolume_toggled(bool checked)
{
    ui->hs_volume1->setEnabled(checked);
    ui->sp_volume1->setEnabled(checked);
}

void DeviceConfig::on_ck_outputVolume_toggled(bool checked)
{
    ui->hs_volume2->setEnabled(checked);
    ui->sp_volume2->setEnabled(checked);
}

void DeviceConfig::on_sp_volume1_valueChanged(int arg1)
{
    ui->hs_volume1->setValue(arg1);
}

void DeviceConfig::on_sp_volume2_valueChanged(int arg1)
{
    ui->hs_volume2->setValue(arg1);
}

void DeviceConfig::on_hs_volume1_valueChanged(int value)
{
    ui->sp_volume1->setValue(value);
}

void DeviceConfig::on_hs_volume2_valueChanged(int value)
{
    ui->sp_volume2->setValue(value);
}


void DeviceConfig::on_pb_subNodeRefresh_clicked()
{
    QString rChnName = ui->gb_A2b->title().split(":").last();
    if (rChnName.isEmpty())
        return;
    int index = ui->cb_nodeIndexs->currentIndex();
    if (index == -1)
        return;
    A2BSlaveNodePara slavePara;
    int ret = getSlavePara(rChnName.toUtf8().data(), index, &slavePara);
    if (ret)
        return;
    c_uint8_t wireLengths[255], wireNum = 255;
    ret = getSlaveNodeWireLength(rChnName.toUtf8().data(), wireLengths, &wireNum);
    if (ret)
        return;
    // Upstream Setting
    ui->le_subDnSlots->setText(QString::number(slavePara.dnSlots, 16));
    ui->le_subUpslots->setText(QString::number(slavePara.upSlots, 16));
    ui->le_subI2sGcfg->setText(QString::number(slavePara.i2sgCfg, 16));
    ui->le_subI2sCfg->setText(QString::number(slavePara.i2sCfg, 16));
    ui->le_subLdnSLots->setText(QString::number(slavePara.idnSlots, 16));
    ui->le_subLupSLots->setText(QString::number(slavePara.iupSlots, 16));
    ui->le_subI2cCfg->setText(QString::number(slavePara.i2cCfg, 16));
    ui->le_subUpmask0->setText(QString::number(slavePara.upMask0, 16));
    ui->le_subUpmask1->setText(QString::number(slavePara.upMask1, 16));
    ui->le_subUpmask2->setText(QString::number(slavePara.upMask2, 16));
    ui->le_subUpmask3->setText(QString::number(slavePara.upMask3, 16));
    ui->le_subUpoffset->setText(QString::number(slavePara.upOffset, 16));
    ui->le_subDnmask0->setText(QString::number(slavePara.dnMask0, 16));
    ui->le_subDnmask1->setText(QString::number(slavePara.dnMask1, 16));
    ui->le_subDnmask2->setText(QString::number(slavePara.dnMask2, 16));
    ui->le_subDnmask3->setText(QString::number(slavePara.dnMask3, 16));
    ui->le_subDnoffset->setText(QString::number(slavePara.dnOffset, 16));
    ui->le_subSlotFmt->setText(QString::number(slavePara.fmtSlot, 16));

    if (index < wireNum)
    {
        ui->le_cableLenght->setText(QString::number(wireLengths[index]));
    }
}

void DeviceConfig::on_cb_inputObj_currentIndexChanged(int index)
{
    ui->stackedWidget_5->setCurrentIndex(index);
}
