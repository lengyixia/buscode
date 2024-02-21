#include "carconfigwindow.h"
#include "ui_carconfigwindow.h"
#include <QFileDialog>
#include <QDebug>
#include <QDir>
#include <QComboBox>
#include <QThread>
#include <QTimer>
#include <QDoubleValidator>
#include <QSettings>
#include <QDomElement>
#include "carconfigdialog.h"
//#include "xblock.h"
#include "appsingleton.h"
#include "databasemanager.h"

#include <QMessageBox>


#define debug(arg) qDebug() << __func__ << __LINE__ << arg

CarConfigWindow::CarConfigWindow(/*IProject *pro, */QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CarConfigWindow)
//    m_pro(pro)
{
    ui->setupUi(this);

    ui->leCarCfgPath->setReadOnly(true);

    /// @date: 2023.04.10 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    /// @date: 2023.04.23 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font_1;
    QFont font_2;
    font_2.setPixelSize(16);
    font_2.setBold(true);
    ui->groupBox->setFont(font_2);
    ui->groupBox_2->setFont(font_2);

    font_1.setPixelSize(15);
    font_1.setBold(false);
    ui->buttonBox->setFont(font_1);
    ui->label->setFont(font_1);
    ui->label_2->setFont(font_1);
    ui->label_3->setFont(font_1);
    ui->leCCUpdateInterval->setFont(font_1);
    ui->leCarCfgPath->setFont(font_1);
    ui->pbLoadCarCfg->setFont(font_1);
    ui->pbStart->setFont(font_1);
    ui->pbSetupCarCfg->setFont(font_1);




    m_timer = new QTimer(this);
    m_timer->setInterval(50);
    connect(m_timer, &QTimer::timeout, this, &CarConfigWindow::sendCarConfig);
}

CarConfigWindow::~CarConfigWindow()
{
    delete ui;
}

const ASAM::FIBEX::FBSignal* CarConfigWindow::getSignalByName(const QString &frameName, const QString &sigName)
{
    // XFrameData fd;
    // for (auto &item : m_pSendDatas) {
    //     if (item.name() == frameName) {
    //         QList<Modifier> &modifiers = item.m_modifiers;
    //         for (auto &modifier : modifiers) {
    //             if (modifier.m_xDbSignal.name() == sigName) {
    //                 debug(modifier.m_xDbSignal.name() << "signame :" << sigName);
    //                 return modifier.m_xDbSignal.getFibexSignalPtr();
    //             }
    //         }
    //     }
    // }

    return nullptr;
}

void CarConfigWindow::updateFrMsgSignal(const QString &frameName, const QList<QString> signalLists, const QList<double> sigPhyValues)
{
//    if (signalLists.size() != sigPhyValues.size()) return;

//    TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();

//    ASAM::FIBEX::File *file = DataBaseManager::Instance()->getFibexHandler(0);
//    if (file == nullptr) {
//        debug("file is null");
//        return;
//    }

//	//QMessageBox::information(this, "Warning", "updateFrMsgSignal-1");
	
//    m_pNetwork = file->fibex();
//    if (m_pNetwork == nullptr) {
//        debug("m_pNetwork is null");
//        return;
//    }

//	auto frame = m_pNetwork->getFrameByName(frameName);
//    //m_pNode = m_pNetwork->getNodeByName(m_nodeName);
//    //if (m_pNode == nullptr) {
//    //    return;
//    //}
//	FibexFrameKey key(frame->m_slotId, frame->m_baseCycle, frame->m_cycleRepetition);

//    QSharedPointer<XFrameData> fd;
//    fd = totalmsgs.GetFlexrayFrame(key, m_pNetwork, (int)BUS_FLEXRAY1);

///*
//	QMessageBox::information(this, "Warning", "updateFrMsgSignal-2");

//    for (auto frame : m_pNode->m_outputFrames) {
//        if (frame->name() == frameName) {
//            FibexFrameKey key(frame->m_slotId, frame->m_baseCycle, frame->m_cycleRepetition);
//            fd = totalmsgs.GetFrame(key, m_pNetwork, (int)BUS_FLEXRAY1);
//            break;
//        }
//    }
//    */

//    if (fd.isNull()) {
//        return;
//    }

//	//QMessageBox::information(this, "Warning", "updateFrMsgSignal-4");
//    int i = 0;
//    for (auto signal : signalLists) {
//        const QByteArray &ba = fd.data()->data();
//        QList<Modifier> &modifiers = fd.data()->m_modifiers;

//        for (auto &modifier : modifiers) {
//            if (modifier.m_xDbSignal.name() == signal) {
//                double rawValue = sigPhyValues.at(i++);
//                modifier.m_rawValue = rawValue;
//                modifier.m_phyValue = modifier.m_xDbSignal.getFibexSignalPtr()->rawToPhysicalValue(modifier.m_rawValue);

//                ASAM::FIBEX::FBSignal *pSignal = const_cast<ASAM::FIBEX::FBSignal *>(modifier.m_xDbSignal.getFibexSignalPtr());
//                if (pSignal) {

//                    pSignal->encode((uint8_t *)ba.data(), modifier.m_rawValue);
//                    pSignal->m_rawValue = rawValue;
//                }
//                break;
//            }
//        }
//    }
//    fd.data()->setEnable(true);
//    FRCommander::updateFrMsg2Device(*(fd.data()), m_pro, true);
}

void CarConfigWindow::on_pbLoadCarCfg_clicked()
{
    // static QString filePath;
    // QString cfgName = QFileDialog::getOpenFileName(this,
    //                                                QString("Open .carconfig or .vsysvar file"), filePath,
    //                                                tr("Car Cofnig File (*.carconfig *.vsysvar *.xlsx *.xls);;All Files (*.*)"));
    // if (cfgName.isEmpty()) return;
    // //    QStringList cfgNames = QFileDialog::getOpenFileNames(this, QString("open Execls or ini File"));
    // //    if (cfgNames.isEmpty()) return;
    // QFileInfo fi(cfgName);
    // filePath = fi.absolutePath();
    // //    debug(cfgName);
    // //    debug(filePath);
    // ui->leCarCfgPath->setText(cfgName);

    // // 1. pasre file
    // // 2. generate config and car config draw setup dialog
    // if (m_carConfigDialog == nullptr) {
    //     m_carConfigDialog = new CarConfigDialog(cfgName, this);
    // }
    // m_carConfigDialog->parseFile(cfgName);
    // m_carConfigDialog->showNormal();
}

void CarConfigWindow::on_pbSetupCarCfg_clicked()
{
    // if (m_carConfigDialog == nullptr) {
    //     QMessageBox::information(this, "Warning", "Please load the car config file first");
    //     return;
    // }
    // m_carConfigDialog->showNormal();
}

void CarConfigWindow::addMsg(const QString &frameName)
{
    // 1. 找到msg
//    static QHash<QString, FibexFrameKey> fbframes;
//    ASAM::FIBEX::Fibex *pNetwork = DataBaseManager::Instance()->getFibexHandler(0)->fibex();
//    if (pNetwork == nullptr) {
//        return;
//    }
//    // init hastable frameName to fbframe
//    if (fbframes.isEmpty()) {
//        auto channel = pNetwork->m_channels.values().at(0);
//        for (auto iter = channel->m_frames.begin(); iter != channel->m_frames.end(); iter++) {
//            fbframes.insert(((ASAM::FIBEX::FBFrame*)iter.value())->name(), iter.key());
//            debug(((ASAM::FIBEX::FBFrame*)iter.value())->name());
//        }
//    }

//    FibexFrameKey msgKey = fbframes[frameName];

//    XFrameData fd(msgKey, pNetwork, BUS_FLEXRAY1);

//    m_pSendDatas.append(fd);

//    FRCommander::updateFrMsg2Device(fd, m_pro, true);
}

void CarConfigWindow::initMsgToSend(const QStringList &msglist)
{
    for (auto msg : msglist) {
        addMsg(msg);
    }
}

void CarConfigWindow::on_pbStart_clicked()
{
    // start all frames
    static bool enable = false;

    m_UpdateInterval = ui->leCCUpdateInterval->text().toULong();

    enable = !enable;
    if (enable) {
        m_timer->setInterval(m_UpdateInterval);
        m_timer->start();
        ui->pbStart->setText("Stop");
    } else {
        ui->pbStart->setText("Start");
        m_timer->stop();
        disableCarConfig(carCfgPrmFrameName);
        disableCarConfig(carCfgPrmExtFrameName);
    }
}

void CarConfigWindow::sendCarConfig()
{
    // CemBackBoneFr06 Prm
    // CemBackBoneFr23 PrmExt
    // 一个timeout更新一个frame, id, pos2-pos8
    //                         idExt, pos2-pos8
    // 直到更新完所有 car config的列表
    static int BlkId = 1; // 1-0x48 ccp# 1 - 504


    //    BlockID# 10 = int ( CCP# + 6 ) / 7;
    //    BytePos# = CCP# - ( BlockID# 10 x 7 – 6 ) + 2
    double array1[8] = {0};
    // get car config value
    array1[0] = BlkId;
    for (int i = 1; i <= 7; i++) {
        //        quint32 bytePos = i + (BlkId - 1) * 7;
        ////        quint32 ccp = bytePos + (BlkId * 7 - 6) - 2;
        //        quint8 value = getCCPConfigValue(ccp);
        //        array1[i] = value;
        quint32 bytePos = i + 1;
        quint32 ccp = bytePos + (BlkId * 7 - 6) - 2;
        quint8 value = getCCPConfigValue(ccp);
        array1[i] = value;
        debug("bytePos:" << bytePos << " ccp:" << ccp);
    }

    QList<double> sendArray1{array1[0], array1[1], array1[2], array1[3], array1[4], array1[5], array1[6], array1[7], 1};

    for (int i = 0; i < 8; i++) {
        qInfo()<<QString("array%1:").arg(i)<<array1[i];
    }

	//QMessageBox::information(this, "Warning", "sendCarConfig-1");
	
    updateFrMsgSignal(carCfgPrmFrameName, carConfigSignals, sendArray1);

    BlkId++;
    if (BlkId >= 0x49) {
        BlkId = 1;
    }
    /****-------------------------------------------------****/

    //BlockID# 10 = int ( CCP# - 504+ 6 ) / 7

    //BytePos# = CCP# - 504 - ( BlockID# 10 x 7 – 6 ) + 2

    static int BlkExtId = 1; // 505-999
    double arrayExt[8] = {0};
    arrayExt[0] = BlkExtId;
    for (int i = 1; i <= 7; i++) {
        quint32 bytePos = i + 1;
        quint32 ccp = bytePos + 504 + (BlkExtId * 7 - 6) - 2;
        quint8 value = getCCPConfigValue(ccp);
        arrayExt[i] = value;

    }
    for (int i = 0; i < 8; i++) {
        qInfo()<<QString("arrayext%1:").arg(i)<<arrayExt[i];
    }
	//QMessageBox::information(this, "Warning", "sendCarConfig-2");
	
    QList<double> sendArrayExt{arrayExt[0], arrayExt[1], arrayExt[2], arrayExt[3], arrayExt[4], arrayExt[5], arrayExt[6], arrayExt[7], 1};
    updateFrMsgSignal(carCfgPrmExtFrameName, carConfigExtSignals, sendArrayExt);
    BlkExtId++;
    if (BlkExtId >= 0x49) {
        BlkExtId = 1;
    }
}

quint8 CarConfigWindow::getCCPConfigValue(quint32 ccp)
{
    if (m_carConfigDialog == nullptr) return 0;
    return m_carConfigDialog->getCCPConfigValue(ccp);
}

void CarConfigWindow::disableCarConfig(const QString &frameName)
{

    // TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();

//    ASAM::FIBEX::File *file = DataBaseManager::Instance()->getFibexHandler(0);
//    if (file == nullptr) {
//        debug("file is null");
//        return;
//    }
//    m_pNetwork = file->fibex();
//    if (m_pNetwork == nullptr) {
//        debug("m_pNetwork is null");
//        return;
//    }

//    if (m_pNetwork == nullptr) {
//        return;
//    }

//    m_pNode = m_pNetwork->getNodeByName(m_nodeName);
//    if (m_pNode == nullptr) {
//        return;
//    }

//    QSharedPointer<XFrameData> fd;

//    for (auto frame : m_pNode->m_outputFrames) {
//        if (frame->name() == frameName) {
//            FibexFrameKey key(frame->m_slotId, frame->m_baseCycle, frame->m_cycleRepetition);
//            fd = totalmsgs.GetFlexrayFrame(key, m_pNetwork, (int)BUS_FLEXRAY1);
//            break;
//        }
//    }

//    fd.data()->setEnable(false);
//    FRCommander::updateFrMsg2Device(*(fd.data()), m_pro, true);
}
