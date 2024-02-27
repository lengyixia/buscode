#include "diagnosticsettingdialog.h"
#include "ui_diagnosticsettingdialog.h"
#include "settingsconfig.h"
#include "serviceinfo.h"
#include "utils.h"
#include <QDebug>
#include <QFileDialog>
#include <QDir>
#include "udsservicefactory.h"
#include "servicemodel.h"
#include "cdddata.h"
#include "appconfig.h"
#include <QHostAddress>
#include <QMessageBox>
#include "wizbus_docan.h"
//#include "iconfig.h"
//#include "simulationview.h"
#include "wizbus_types.h"
#include "connobject.h"
//#include "connectdialog.h"
#include "diagnosticwindow.h"
#include <QTcpSocket>
#include "prot_iso13400.h"
#include "wizbus_basic.h"
#include "xcommdefine.h"
#include <QProgressDialog>
#include "wizbus_dolin.h"


extern bool isChinese;
DiagnosticSettingDialog::DiagnosticSettingDialog(QString name, ServiceModel *model, QWidget *parent)
    : QWidget(parent),
      m_channelName(name),
      ui(new Ui::DiagnosticSettingDialog),
      m_isotpSettings(new ISO15765Settings),
      m_model(model)
//      m_iniNodeSetting(pro->getConf(SimulationView::prefix + QString("s"))[SimulationView::prefix + QString::number(1)])
{
    ui->setupUi(this);
    /// @date: 2023.04.28 change by laiyh
    /// @brief:设置默认打开显示页面
    ui->stackedWidget->setCurrentIndex(0);
    ui->stkWidgetTransportLayer->setCurrentIndex(0);

    /// @date: 2023.04.10 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    /// @date: 2023.04.23 change by laiyh
    /// @brief:设定固定的字体大小
//    QFont font;
//    font.setPixelSize(16);
//    font.setBold(true);
    //ui->listWidget->setFont(font);
//    ui->listWidget->topLevelWidget()->setFont(font);

    ui->label_13->setVisible(false);
    ui->leRxFcId->setVisible(false);
    ui->ckIsRxFcExtIdIncluded->setVisible(false);
    ui->leRxFcExtId->setVisible(false);
    ui->ckIsOverwriteRxFcStMin->setVisible(false);
    ui->leStMinValue->setVisible(false);
    ui->ckIsTxOnlyIsotpMsgDisplayed->setVisible(false);
    ui->label_58->setVisible(false);
    ui->leRxIdMask->setVisible(false);
    ui->ckIsRxOnlyIsotpMsgDisplayed->setVisible(false);
    ui->label_64->setVisible(false);
    ui->leRxExtIdMask->setVisible(false);
    ui->label_14->setVisible(false);
    ui->leTxFcId->setVisible(false);
    ui->ckIsTxFcExtIdIncluded->setVisible(false);
    ui->leTxFcExtId->setVisible(false);
    ui->rbTxFcFsValueCTS->setVisible(false);
    ui->rbTxFcFsValueWT->setVisible(false);

    canfdpos = ui->canfdsetting->pos();
    propos = ui->stkWidgetTransportLayer->pos();
    //don't use cfg temporily
    {
        ui->label->setVisible(false);
        ui->leCfgPath->setVisible(false);
        ui->pbLoadUdsCfg->setVisible(false);
        ui->pbSaveUdsCfgBtn->setVisible(false);
    }

    m_testerPresentSettings = UdsServiceObject::m_testerPresentCyclic.data();

    initTransportLayer();

    on_pbISOTPAdvancedSetting_clicked(false);

    m_cddData = CddData::instance();
    connect(ui->pbLoadCdd, &QPushButton::clicked, this, &DiagnosticSettingDialog::loadCddClicked);
    initUiDefaultValue();

    ui->ip1->setValidator(new QIntValidator(1,255));
    ui->ip2->setValidator(new QIntValidator(0,255));
    ui->ip3->setValidator(new QIntValidator(0,255));
    ui->ip4->setValidator(new QIntValidator(0,255));
    ui->port->setValidator(new QIntValidator(1,65535));

    /// @date: 2023.09.15 change by ly
    /// @brief: UDP socket add multicast function
    ui->buttonGroup->addButton(ui->autoDetect);
    ui->buttonGroup->addButton(ui->manuset);
    ui->buttonGroup->addButton(ui->multicast);
    ui->buttonGroup->setId(ui->autoDetect,0);
    ui->buttonGroup->setId(ui->manuset,1);
    ui->buttonGroup->setId(ui->multicast,2);
    ui->buttonGroup->setExclusive(true);
    ui->port->setEnabled(false);
    ui->ip1->setEnabled(false);
    ui->ip2->setEnabled(false);
    ui->ip3->setEnabled(false);
    ui->ip4->setEnabled(false);
    ui->lineEdit_3->setEnabled(false);
    ui->lineEdit_2->setEnabled(false);
    ui->lineEdit_4->setEnabled(false);
    ui->lineEdit_5->setEnabled(false);
    ui->lineEdit_6->setEnabled(false);
//    ui->label_24->setVisible(false);
//    ui->label_25->setVisible(false);
//    ui->label_26->setVisible(false);
//    ui->label_15->setVisible(false);
//    ui->label_16->setVisible(false);
//    ui->label_17->setVisible(false);
    ui->widget->hide();
    ui->label_19->hide();
    ui->lineEdit->hide();
    connect(ui->buttonGroup,SIGNAL(buttonClicked(int)),this,SLOT(rdbtclicked(int)));

    ConnObject &connObj =  AppSingleton<ConnObject>::instance();
//    connect(&connObj,&ConnObject::updateChnList,this,&DiagnosticSettingDialog::onUpdateChnList);
    connect(this,&DiagnosticSettingDialog::showbox,this,&DiagnosticSettingDialog::showwarn);
    connect(ui->bustype, QOverload<int>::of(&QComboBox::currentIndexChanged),
                    this, &DiagnosticSettingDialog::onbustypeIndexChanged);
    connect(ui->protocalBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                    this, &DiagnosticSettingDialog::onprotocaltypeIndexChanged);

    ui->groupBox->setVisible(false);
    ui->groupBox_2->setVisible(false);

    for (int i = 0;i<ui->listWidget->count();i++)
    {
        QListWidgetItem *item = ui->listWidget->item(i);
        item->setIcon(QIcon(":/resource/mainwindow/expanded.png"));
        ui->listWidget->setIconSize(QSize(16,16));
    }
    ui->nad->setEnabled(false);
    ui->padding->setEnabled(false);
    ui->p2time->setEnabled(false);
    ui->servicetype->setEnabled(false);
    ui->stmin->setEnabled(false);
    connect(ui->linenable,&QCheckBox::clicked,this,&DiagnosticSettingDialog::linInfo);
    connect(ui->servicetype,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&DiagnosticSettingDialog::p2timeshow);

}

void DiagnosticSettingDialog::p2timeshow(int index)
{
    if(index == 2)
    {
        ui->p2time->setEnabled(true);
    }
    else
    {
        ui->p2time->setEnabled(false);
    }
    emit servicetypechange(index);
}

void DiagnosticSettingDialog::linInfo()
{
    if (ui->linenable->isChecked())
    {
        ui->nad->setEnabled(true);
        ui->padding->setEnabled(true);
        ui->servicetype->setEnabled(true);
        ui->stmin->setEnabled(true);
    }
    else
    {
        ui->nad->setEnabled(false);
        ui->padding->setEnabled(false);
        ui->servicetype->setEnabled(false);
        ui->stmin->setEnabled(false);
    }
}

DiagnosticSettingDialog::~DiagnosticSettingDialog()
{
    delete ui;
}

void DiagnosticSettingDialog::initTransportLayer()
{
    m_iso15765 = new class ISO15765(m_bus);
    m_doip = new DoIPClient(m_bus);
    m_dolin = new DoLIN(m_bus);
    connect(m_doip, &DoIPClient::sigGotUdpAnnounceMents, this, &DiagnosticSettingDialog::updateDoIPSettings);
    connect(m_doip, &DoIPClient::sigEntityIsReady, this, &DiagnosticSettingDialog::doipEntityRoutineActivationChanged);
    connect(this, &DiagnosticSettingDialog::sigSendRequestVehicleId, m_doip, &DoIPClient::sendVehicleIdentificationRequest);
    connect(this,&DiagnosticSettingDialog::sigTCPdata,m_doip, &DoIPClient::tcpParseData);
    // move to diagnostic window
    //    connect(this, &DiagnosticSettingDialog::sigCloseDoiPConnection, m_doip, &DoIPClient::closeConnection);
    doipEntityRoutineActivationChanged(false);
    initIPv4Interfaces();
    if (m_tplayerType == UDSTPType::UDSOverCan)
    {
        m_tpLayer = m_iso15765;
        ui->canfdsetting->show();
    }
    else if (m_tplayerType == UDSTPType::UDSOverIP)
    {
        m_tpLayer = m_doip;
        ui->canfdsetting->hide();
    }
    else if(m_tplayerType == UDSOverLIN)
    {
        m_tpLayer = m_dolin;
        ui->canfdsetting->hide();
    }
}

void DiagnosticSettingDialog::initIPv4Interfaces()
{
    ui->cmbNetWorkInterfaces->blockSignals(true);
    ui->cmbNetWorkInterfaces->clear();
    QList<QHostAddress> addresses = m_doip->getAllIPv4Addresses();
    for (auto address : addresses) {
        ui->cmbNetWorkInterfaces->addItem(address.toString());
    }
    ui->cmbNetWorkInterfaces->blockSignals(false);
}

QString DiagnosticSettingDialog::getManualIp()
{
     QString str=ui->ip1->text()+"."+ui->ip2->text()+"."+ui->ip3->text()+"."+ui->ip4->text();
     return str;
}

QString DiagnosticSettingDialog::getMulticastIp()
{
     QString str=ui->lineEdit_6->text()+"."+ui->lineEdit_4->text()+"."+ui->lineEdit_5->text()+"."+ui->lineEdit_2->text();
     return str;
}

QString DiagnosticSettingDialog::getMultitcpIp()
{
     QString str=ui->lineEdit_7->text()+"."+ui->lineEdit_9->text()+"."+ui->lineEdit_8->text()+"."+ui->lineEdit_11->text();
     return str;
}

void DiagnosticSettingDialog::updateDoIPSettings()
{
    if (m_doip) {
        QByteArray m_vin = m_doip->getVIN();
        QByteArray m_logicAddress = m_doip->getLogicAddress();
        QByteArray m_eid = m_doip->getEID();
        QByteArray m_gid = m_doip->getGID();

        ui->lbDoIPVIN->setText(QString::fromLatin1(m_vin.data()));
        ui->lbDoIPGID->setText(Utils::Base::formatByteArrayWithNoSpace(&m_gid));
        ui->lbDoIPEID->setText(Utils::Base::formatByteArrayWithNoSpace(&m_eid));
        ui->lbDoIPLogicAddress->setText(Utils::Base::formatByteArrayWithNoSpace(&m_logicAddress));
        ui->leTxReqId->setText("0x" + QString::number(m_doip->getTargetAddress(), 16).toUpper());
    }

}

void DiagnosticSettingDialog::doipEntityRoutineActivationChanged(bool isReady)
{
    if (m_tplayerType == UDSOverIP) {
        if (isReady) {
            ui->lbDoIPRoutineActtiveStatus->setText("Available");
            ui->lbDoIPRoutineActtiveStatus->setStyleSheet("color: rgb(85, 255, 127);");

        } else {
            ui->lbDoIPRoutineActtiveStatus->setText("Not Available");
            ui->lbDoIPRoutineActtiveStatus->setStyleSheet("color: rgb(255, 0, 0);");
        }
    }
}

void DiagnosticSettingDialog::backupISOTPConfig()
{
    const QString ISOTPGroup = "ISOTP";
    m_config->beginGroup(ISOTPGroup);
    m_config->setValue("rxFcId", QString("0x") + QString::number(m_isotpSettings->rxFcId, 16));
    m_config->setValue("isTxExtIdIncluded", QString::number(m_isotpSettings->isTxExtIdIncluded, 10));
    m_config->setValue("txExtId", QString("0x") + QString::number(m_isotpSettings->txExtId, 16));

    m_config->setValue("isRxFcExtIdIncluded", QString::number(m_isotpSettings->isRxFcExtIdIncluded, 10));
    m_config->setValue("rxFcExtId", QString("0x") + QString::number(m_isotpSettings->rxFcExtId, 16));

    m_config->setValue("isTxFramePadding", QString::number(m_isotpSettings->isTxFramePadding, 10));
    m_config->setValue("txFramingPaddingValue", QString("0x") + QString::number(m_isotpSettings->txFramingPaddingValue, 16));

    m_config->setValue("isOverwriteRxFcStMin", QString::number(m_isotpSettings->isOverwriteRxFcStMin, 10));
    m_config->setValue("stMinValue", QString("0x") + QString::number(m_isotpSettings->stMinValue, 16));

    m_config->setValue("isTxOnlyIsotpMsgDisplayed", QString::number(m_isotpSettings->isTxOnlyIsotpMsgDisplayed, 10));

    //RX
    m_config->setValue("rxId", QString("0x") + QString::number(m_isotpSettings->rxId, 16));
    m_config->setValue("rxIdMask", QString("0x") + QString::number(m_isotpSettings->rxIdMask, 16));
    m_config->setValue("isRxExtIdIncluded", QString::number(m_isotpSettings->isRxExtIdIncluded, 10));

    m_config->setValue("rxExtId", QString("0x") + QString::number(m_isotpSettings->rxExtId, 16));
    m_config->setValue("rxExtIdMask", QString("0x") + QString::number(m_isotpSettings->rxExtIdMask, 16));

    m_config->setValue("isRxOnlyIsotpMsgDisplayed", QString::number(m_isotpSettings->isRxOnlyIsotpMsgDisplayed, 10));

    //TX FLW CTRL
    m_config->setValue("txFcId", QString("0x") + QString::number(m_isotpSettings->txFcId, 16));

    m_config->setValue("isTxFcExtIdIncluded", QString::number(m_isotpSettings->isTxFcExtIdIncluded, 10));
    m_config->setValue("txFcExtId", QString("0x") + QString::number(m_isotpSettings->txFcExtId, 16));
    m_config->setValue("isTxFcPadding", QString::number(m_isotpSettings->isTxFcPadding, 10));
    m_config->setValue("txFcPaddingValue", QString("0x") + QString::number(m_isotpSettings->txFcPaddingValue, 16));

    m_config->setValue("txFcFsValue", QString::number(m_isotpSettings->txFcFsValue, 10));
    m_config->setValue("txFcBlockSize", QString("0x") + QString::number(m_isotpSettings->txFcBlockSize, 16));
    m_config->setValue("txFcStMin", QString("0x") + QString::number(m_isotpSettings->txFcStMin, 16));
    m_config->endGroup();
}

void DiagnosticSettingDialog::backupDoIPConfig()
{
    const QString DOIPGroup = "DOIP";
    m_config->beginGroup(DOIPGroup);
    m_config->setValue("NetInterface", QString::number(m_doip->getInterfaceIndex()));
    m_config->setValue("SourceAddress", QString::number(m_doip->getSourceAddress(), 16));
    m_config->setValue("TargetAddress", QString::number(m_doip->getTargetAddress(), 16));

    m_config->setValue("Audetect",ui->autoDetect->isChecked());
    //check ip and port if valid
    if(ui->manuset->isChecked())
    {
        QString str=getManualIp();
        m_config->setValue("RemoteAddrManuset",str);
        m_config->setValue("RemotePortMunuset",ui->port->text());
    }
    m_config->setValue("ManuSetting",ui->manuset->isChecked());

    m_config->endGroup();
}

void DiagnosticSettingDialog::backupTransportLayer()
{
    QString groupName = "TransportLayer";
    m_config->beginGroup(groupName);
    m_config->setValue("TransportLayerType", QString::number(m_tplayerType));
    m_config->endGroup();

    if (m_tplayerType == UDSTPType::UDSOverCan) {
        backupISOTPConfig();
    } else {
        backupDoIPConfig();
    }
}

void DiagnosticSettingDialog::backupUdsConfig()
{
    // get service list from model
    // for every service save the raw data
    feedbackUdsConfig();
}

void DiagnosticSettingDialog::backupConfig()
{
    backupTransportLayer();
    backupUdsConfig();
}

void DiagnosticSettingDialog::initUiDefaultValue()
{
    fillISO15765Settings();
//    fillDoIPSettings();
    fillTesterPresentSettingsWidget();
}

void DiagnosticSettingDialog::fillTransportLayerConfig()
{
    QString groupName = "TransportLayer";
    m_config->beginGroup(groupName);                        //TransportLayerType
    m_tplayerType = static_cast<UDSTPType>(m_config->value("TransportLayerType").toString().toUInt());
    m_config->endGroup();

    if (m_tplayerType == UDSTPType::UDSOverCan) {
        QString group = "ISOTP";
        bool ok = false;
        m_config->beginGroup(group);
        m_isotpSettings->rxFcId = m_config->value("rxFcId").toString().toUInt(&ok, 16);
        m_isotpSettings->isTxExtIdIncluded = m_config->value("isTxExtIdIncluded").toString().toUInt(&ok, 10);
        m_isotpSettings->txExtId = m_config->value("txExtId").toString().toUInt(&ok, 16);

        m_isotpSettings->isRxFcExtIdIncluded = m_config->value("isRxFcExtIdIncluded").toString().toUInt(&ok, 10);
        m_isotpSettings->rxFcExtId = m_config->value("rxFcExtId").toString().toUInt(&ok, 16);

        m_isotpSettings->isTxFramePadding = m_config->value("isTxFramePadding").toString().toUInt(&ok, 10);
        m_isotpSettings->txFramingPaddingValue = m_config->value("txFramingPaddingValue").toString().toUInt(&ok, 16);

        m_isotpSettings->isOverwriteRxFcStMin = m_config->value("isOverwriteRxFcStMin").toString().toUInt(&ok, 16);
        m_isotpSettings->stMinValue = m_config->value("stMinValue").toString().toUInt(&ok, 16);

        m_isotpSettings->isTxOnlyIsotpMsgDisplayed = m_config->value("isTxOnlyIsotpMsgDisplayed").toString().toUInt(&ok, 10);

        //RX
        m_isotpSettings->rxId = m_config->value("rxId").toString().toUInt(&ok, 16);

        m_isotpSettings->rxIdMask = m_config->value("rxIdMask").toString().toUInt(&ok, 16);
        m_isotpSettings->isRxExtIdIncluded = m_config->value("isRxExtIdIncluded").toString().toUInt(&ok, 10);

        m_isotpSettings->rxExtId = m_config->value("rxExtId").toString().toUInt(&ok, 16);
        m_isotpSettings->rxExtIdMask = m_config->value("rxExtIdMask").toString().toUInt(&ok, 16);
        m_isotpSettings->isRxOnlyIsotpMsgDisplayed = m_config->value("isRxOnlyIsotpMsgDisplayed").toString().toUInt(&ok, 10);

        //TX FLW CTRL
        m_isotpSettings->txFcId = m_config->value("txFcId").toString().toUInt(&ok, 16);

        m_isotpSettings->isTxFcExtIdIncluded = m_config->value("isTxFcExtIdIncluded").toString().toUInt(&ok, 10);
        m_isotpSettings->txFcExtId = m_config->value("txFcExtId").toString().toUInt(&ok, 16);
        m_isotpSettings->isTxFcPadding = m_config->value("isTxFcPadding").toString().toUInt(&ok, 10);
        m_isotpSettings->txFcPaddingValue = m_config->value("txFcPaddingValue").toString().toUInt(&ok, 16);

        m_isotpSettings->txFcFsValue = m_config->value("txFcFsValue").toString().toUInt(&ok, 10);

        m_isotpSettings->txFcBlockSize = m_config->value("txFcBlockSize").toString().toUInt(&ok, 16);
        m_isotpSettings->txFcStMin =  m_config->value("txFcStMin").toString().toUInt(&ok, 16);
        m_config->endGroup();
        fillISO15765Settings();
        class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tpLayer);
        if (setting != nullptr) {
            setting->setSettings(*m_isotpSettings);
        }
        ui->cmbTransportLayer->setCurrentIndex(0); // select isotp
        ui->stkWidgetTransportLayer->setCurrentIndex(0);
    } else if(m_tplayerType == UDSTPType::UDSOverIP) {
        bool ok = false;

        QString group = "DOIP";
        //TX
        m_config->beginGroup(group);
        m_doip->setSourceAddress(m_config->value("SourceAddress").toString().toUShort(&ok, 16));
        m_doip->setTargetAddress(m_config->value("TargetAddress").toString().toUShort(&ok, 16));
        on_pbRefreshBtn_clicked();
        m_doip->setInterfaceIndex(m_config->value("NetInterfaceIndex").toString().toUInt(&ok, 16));

        /// @date: 2022.11.30 change by mahg
        /// @brief:add remote ip read
        bool b=m_config->value("ManuSetting").toBool();
        //UI
        ui->autoDetect->setChecked(!b);
        ui->manuset->setChecked(b);
        rdbtclicked(b);
        QString port=m_config->value("RemotePortMunuset").toString();
        ui->port->setText(port);
        QString str=m_config->value("RemoteAddrManuset").toString();
        if(b&&!str.isEmpty()&&!port.isEmpty())
        {
           m_doip->setRemotePort(port.toInt());
           m_doip->setRemoteIp(str);
           m_doip->setUseManuset(b);
        }
        if(!str.isEmpty())
        {
            QStringList list=str.split(".");
            ui->ip1->setText(list.at(0));
            ui->ip2->setText(list.at(1));
            ui->ip3->setText(list.at(2));
            ui->ip4->setText(list.at(3));
        }

        m_config->endGroup();
        //fill interface
        fillDoIPSettings();

        ui->cmbTransportLayer->setCurrentIndex(1); // select isotp
        ui->stkWidgetTransportLayer->setCurrentIndex(1);
    } else {
        qInfo() << "other transport layers not supported!";
    }
}

void DiagnosticSettingDialog::fillDoIPSettings()
{
        m_tplayerType = UDSOverIP;
        ui->leTxReqId->setText(QString("0x") + QString::number(m_doip->getTargetAddress(), 16));
        ui->leRxId->setText(QString("0x") + QString::number(m_doip->getSourceAddress(), 16));
//        ui->cmbInterface->setCurrentIndex(m_doip->getInterfaceIndex());
        ui->cmbTransportLayer->setCurrentIndex(1);
        on_protocalBox_currentIndexChanged(2);
//        ui->cmbNetWorkInterfaces->setCurrentIndex(m_doip->getInterfaceIndex());
//        on_cmbNetWorkInterfaces_currentIndexChanged(m_doip->getInterfaceIndex());
}

void DiagnosticSettingDialog::fillISO15765Settings()
{
    ui->leTxReqId->setText(QString("0x") + QString::number(m_isotpSettings->txFcId, 16));
//    QString txReqId = QString("0x%1").arg(m_isotpSettings->txFcId, 8, 16, QChar('0'));
//    ui->leTxReqId->setText(txReqId);
//    ui->leTxReqId ->setInputMask("H" + QString("x").repeated(7));
    ui->leTxReqId->setMaxLength(10);
    ui->leRxFcId->setText(QString("0x") + QString::number(m_isotpSettings->rxFcId, 16));
    ui->leRxFcId->setMaxLength(4);
//    QRegExp regExp("[0][xX][A-Fa-f0-9][A-Fa-f0-9]");
    QRegExp regExp("[0][xX][0-9A-Fa-f]{8}");//长度变长
    ui->leTxReqId->setValidator(new QRegExpValidator(regExp, this));
    ui->leRxFcId->setValidator(new QRegExpValidator(regExp, this));

    // Tx options
    ui->ckIsTxExtIdIncluded->setChecked(m_isotpSettings->isTxExtIdIncluded);
    ui->leTxExtId->setText(QString("0x%1").arg(m_isotpSettings->txExtId, 2, 16, QChar('0')));
    ui->leTxExtId->setMaxLength(4);
    ui->leTxExtId->setValidator(new QRegExpValidator(regExp, this));
    ui->ckIsRxFcExtIdIncluded->setChecked(m_isotpSettings->isRxFcExtIdIncluded);
    ui->leRxFcExtId->setText(QString("0x%1").arg(m_isotpSettings->rxFcExtId, 2, 16, QChar('0')));
    ui->leRxFcExtId->setMaxLength(4);
    ui->leRxFcExtId->setValidator(new QRegExpValidator(regExp, this));
    ui->ckIsTxFramePadding->setChecked(m_isotpSettings->isTxFramePadding);
//    ui->leTxPaddingValue->setText(QString("0x%1").arg(m_isotpSettings->txFramingPaddingValue, 2, 16, QChar('0')));
    ui->leTxPaddingValue->setText(QString("0xcc"));
    ui->leTxPaddingValue->setMaxLength(4);
    ui->leTxPaddingValue->setValidator(new QRegExpValidator(regExp, this));

    ui->ckIsOverwriteRxFcStMin->setChecked(m_isotpSettings->isOverwriteRxFcStMin);
    ui->leStMinValue->setText(QString("0x%1").arg(m_isotpSettings->stMinValue, 2, 16, QChar('0')));
    ui->leStMinValue->setMaxLength(4);
    ui->leStMinValue->setValidator(new QRegExpValidator(regExp, this));
    ui->ckIsTxOnlyIsotpMsgDisplayed->setChecked(m_isotpSettings->isTxOnlyIsotpMsgDisplayed);

    // RX options
    ui->leRxId->setText(QString("0x") + QString::number(m_isotpSettings->rxId, 16));
    ui->leRxId->setMaxLength(10);
    ui->leRxId->setValidator(new QRegExpValidator(regExp, this));
    ui->leRxIdMask->setText(QString("0x%1").arg(m_isotpSettings->rxIdMask, 2, 16, QChar('0')));
    ui->ckIsRxExtIdIncluded->setChecked(m_isotpSettings->isRxExtIdIncluded);
    ui->leRxExtId->setText(QString("0x%1").arg(m_isotpSettings->rxExtId, 2, 16, QChar('0')));
    ui->leRxExtId->setMaxLength(4);
    ui->leRxExtId->setValidator(new QRegExpValidator(regExp, this));

    if (m_isotpSettings->rxExtIdMask != 0) {
        ui->leRxExtIdMask->setText(QString("0x%1").arg(m_isotpSettings->rxExtIdMask, 2, 16, QChar('0')));
    } else {
        ui->leRxExtIdMask->setText("0xFF");
    }

    ui->ckIsRxOnlyIsotpMsgDisplayed->setChecked(m_isotpSettings->isRxOnlyIsotpMsgDisplayed);

    // TX flow control
    ui->leTxFcId->setText(QString("0x") + QString::number(m_isotpSettings->txFcId, 16));
    ui->leTxFcId->setMaxLength(4);
    ui->leTxFcId->setValidator(new QRegExpValidator(regExp, this));
    ui->ckIsTxFcExtIdIncluded->setChecked(m_isotpSettings->isTxFcExtIdIncluded);
    ui->leTxFcExtId->setText(QString("0x%1").arg(m_isotpSettings->txFcExtId, 2, 16, QChar('0')));
    ui->leTxFcExtId->setMaxLength(4);
    ui->leTxFcExtId->setValidator(new QRegExpValidator(regExp, this));
    ui->ckIsTxFcPadding->setChecked(m_isotpSettings->isTxFcPadding);
    ui->leTxFcPaddingValue->setText(QString("0x%1").arg(m_isotpSettings->txFcPaddingValue, 2, 16, QChar('0')));
    ui->leTxFcPaddingValue->setMaxLength(4);
    ui->leTxFcPaddingValue->setValidator(new QRegExpValidator(regExp, this));
    if (m_isotpSettings->txFcFsValue) {
        ui->rbTxFcFsValueWT->setChecked(true);
    } else {
        ui->rbTxFcFsValueCTS->setChecked(true);
    }
    ui->leTxFcBlockSize->setText(QString("0x%1").arg(m_isotpSettings->txFcBlockSize, 2, 16, QChar('0')));
    ui->leTxFcBlockSize->setMaxLength(4);
    ui->leTxFcBlockSize->setValidator(new QRegExpValidator(regExp, this));
    ui->leTxFcStMin->setText(QString("0x%1").arg(m_isotpSettings->txFcStMin, 2, 16, QChar('0')));
    ui->leTxFcStMin->setMaxLength(4);
    ui->leTxFcStMin->setValidator(new QRegExpValidator(regExp, this));
}



void DiagnosticSettingDialog::feedbackUdsConfig()
{
    ServiceTreeItem *rootItem = m_model->rootItem();
    QList<ServiceObject *> sl;
    for (int i = 0; i < rootItem->childCount(); i++) {
        ServiceTreeItem *group = rootItem->child(i);
        sl.append(group->itemData());
        for (int j = 0; j < group->childCount(); j++) {
            if (group->child(j)->itemData()->getType() != ServiceMenu) {
                sl.append(group->child(j)->itemData());
            }
        }
    }

    // for every service in service model group save in the array;
    m_config->beginWriteArray("SERVICES");
    m_config->remove("");
    for (int i = 0; i < sl.size(); ++i) {
        // service group
        ServiceObject *service = sl.at(i);
        m_config->setArrayIndex(i);
        m_config->setValue("SERVICE_TYPE", QString::number((quint8)service->getType(), 10));

        if (service->getType() == ServiceGroup) {
            GroupServiceObject *group = static_cast<GroupServiceObject *>(service);
            if (group == nullptr) continue;
            // group name
            // child size
            // delay ms
            m_config->setValue("SERVICE_NAME", group->serviceName());
            m_config->setValue("SIZE", group->size());
            m_config->setValue("SERVICE_INTERVALS", group->serviceIntervals());
        } else {
            UdsServiceObject *service = static_cast<UdsServiceObject *>(sl.at(i));
            if (service == nullptr) {
                break;
            }

            quint8 serviceId = static_cast<quint8>(service->getType());
            quint32 requestId = service->getRequestID();
            quint32 responseId = service->getResponseID();
            QByteArray rawData = service->getRawData();

            m_config->setValue("SERVICE_ID", QString("0x") + QString::number(serviceId, 16));
            m_config->setValue("REQUEST_ID", QString("0x") + QString::number(requestId, 16));
            m_config->setValue("RESPONSE_ID", QString("0x") + QString::number(responseId, 16));
            m_config->setValue("RAWDATA", Utils::Base::formatByteArray(&rawData));
            m_config->setValue("SERVICE_NAME", service->serviceName());
            m_config->setValue("ENABLED", QString::number(service->isEnabled(), 10));
            m_config->setValue("PHYSCIAL_REQUEST", QString::number(service->getPhyRequest(), 10));
            if (service->getType() == CustomizedService) {
                m_config->setValue("SUPPRESS_POSTIVE_RESPONSE", QString::number(service->getSuppressPosRspMsgIndicationBit()));
            }
        }

    }
    m_config->endArray();


    // TESTPRESET
    QString groupName = "TESTPRESENT";
    m_config->beginGroup(groupName);
    m_config->setValue("REQUEST_ID", QString::number(m_testerPresentSettings->getRequestID(), 16));
    m_config->setValue("RESPONSE_ID", QString::number(m_testerPresentSettings->getResponseID(), 16));
    m_config->setValue("IS_ENABLED", QString::number(m_testerPresentSettings->isEnabled(), 10));
    m_config->setValue("PHYSCIAL_REQUEST", QString::number(m_testerPresentSettings->getPhyRequest(), 10));
    m_config->setValue("INTERVAL", QString::number(m_testerPresentSettings->getInterval(), 10));
    QByteArray rawData = m_testerPresentSettings->getRawData();
    m_config->setValue("RAW_DATA", Utils::Base::formatByteArray(&rawData));
    m_config->endGroup();
}

void DiagnosticSettingDialog::on_listWidget_currentRowChanged(int currentRow)
{
    ui->stackedWidget->setCurrentIndex(currentRow);
}

void DiagnosticSettingDialog::on_pbISOTPAdvancedSetting_clicked(bool checked)
{
    if (checked) {
        ui->gp15765AdvSettings->show();
    } else {
        ui->gp15765AdvSettings->hide();
    }
}

void DiagnosticSettingDialog::on_pbRefreshBtn_clicked()
{
    ui->cmbNetWorkInterfaces->blockSignals(true);
    m_doip->scanNetWorkInterfaces();
    QList<QHostAddress> l = m_doip->getAllIPv4Addresses();
    ui->cmbNetWorkInterfaces->clear();
    for (int i = 0; i < l.size(); i++) {
        ui->cmbNetWorkInterfaces->addItem(l.at(i).toString());
    }
    ui->cmbNetWorkInterfaces->blockSignals(false);
}

void DiagnosticSettingDialog::on_pbLoadUdsCfg_clicked()
{
    static QString filePath = QDir::currentPath();

    QString fileName = QFileDialog::getOpenFileName(this, tr("Load CFG"), filePath, tr("Cfg file(*.ini)"));

    if (fileName.isEmpty()) return;

    QFileInfo fi(fileName);
    filePath = fi.path();

    ui->leCfgPath->setText(fileName);

    if (m_config != nullptr) {
        delete m_config;
        m_config = nullptr;
    }
    m_config = new QSettings(fileName, QSettings::IniFormat);
    initUiDefaultValue();
}

void DiagnosticSettingDialog::feedbackConfig()
{

}

UDSTPType &DiagnosticSettingDialog::tplayerType()
{
    return m_tplayerType;
}

void DiagnosticSettingDialog::readRemoteAddressConfig()
{

}

int DiagnosticSettingDialog::getInterface()
{
    return ui->cmbInterface->currentIndex();
}

QString DiagnosticSettingDialog::getCddFileName() const
{
    return ui->leCddPath->text();
}

QString DiagnosticSettingDialog::getCfgFileName() const
{
    return ui->leCfgPath->text();
}

UdsTesterPresentCyclic *DiagnosticSettingDialog::getTesterPresentSettings() const
{
    return m_testerPresentSettings;
}

UDSTPLayerBase *DiagnosticSettingDialog::getTpLayer() const
{
    return m_tpLayer;
}

class ISO15765 *DiagnosticSettingDialog::getIso15765() const
{
    return m_iso15765;
}

DoIPClient *DiagnosticSettingDialog::getDoip() const
{
    return m_doip;
}

DoLIN *DiagnosticSettingDialog::getDolin() const
{
    return m_dolin;
}

ISO15765Settings *DiagnosticSettingDialog::getIsotpSettings() const
{
    return m_isotpSettings;
}

void DiagnosticSettingDialog::setTpLayer(UDSTPLayerBase *tpLayer)
{
    m_tpLayer = tpLayer;
}

void DiagnosticSettingDialog::setIsotpSettings(ISO15765Settings *isotpSettings)
{
    m_isotpSettings = isotpSettings;
}

void DiagnosticSettingDialog::on_pbSaveUdsCfgBtn_clicked()
{

    // create config file

    if (m_config == nullptr) {

        static QString filePath = QDir::currentPath();
        QString name = QFileDialog::getSaveFileName(this, tr("Save Config"), filePath, tr("Config File (*.ini)"));
        if (name.isEmpty()) return;

        QFileInfo fi(filePath);
        filePath = fi.path();

        QFile file(name);
        if (!file.exists()) {
            if (file.open(QIODevice::ReadWrite)) {
                qInfo() << "open successfully";
                file.close();
            }
        }
        m_config = new QSettings(name, QSettings::IniFormat);

        ui->leCfgPath->setText(name);
    }

    // save config file
//    backupConfig();
}

void DiagnosticSettingDialog::on_cmbNetWorkInterfaces_currentIndexChanged(int index)
{
    m_doip->setInterfaceIndex(index);
}

void DiagnosticSettingDialog::updateTransportLayerSettigns()
{
    // req id
    // res id
    ECU_info info = m_cddData->getEcuInfo();

    ui->leTxReqId->setText("0x" + QString::number(info.requestCanID.value.toInt(), 16).toUpper());
    ui->leRxId->setText("0x" + QString::number(info.responseCanId.value.toInt(), 16).toUpper());

    on_leTxReqId_editingFinished();
    on_leRxId_editingFinished();

    // stmin
    ui->leTxFcStMin->setText(info.stmin.value);
    on_leTxFcStMin_editingFinished();

    // block size
    ui->leTxFcBlockSize->setText(info.blockSize.value);
    on_leTxFcBlockSize_editingFinished();
}

void DiagnosticSettingDialog::updateDiagnosticSettings()
{
    // tester present internal s3client
    // can not predict whether enable testerPresent or not, disable by default

    ECU_info info = m_cddData->instance()->getEcuInfo();
    ui->leTPRInterval->setText(info.s3Client.value);
}

void DiagnosticSettingDialog::showwarn()
{
    QMessageBox::information(this, "Warning", "Please input correct STmin value between 00-7F");
}

void DiagnosticSettingDialog::updateOvercan()
{
    bool o =true;
    //发送选项
    QString mn = m_truename;
    QString mn1 = mn.split('.').at(0);
    QString reqsetextid = ui->leTxExtId->text().mid(2,-1);
    QString reqsetpad = ui->leTxPaddingValue->text().mid(2,-1);
    char extischecked = ui->ckIsTxExtIdIncluded->isChecked();
    bool framepadchecked = ui->ckIsTxFramePadding->isChecked();
    //wbSetDoCanFlowControlRecvId(const wb_uint8_t *chnName,wb_uint32_t fcId,bool enable);
    //wbSetDoCanFlowControlId(const wb_uint8_t *chnName,wb_uint32_t fcid,bool enable);      //流控帧ID
    //wbSetDoCanFlowControlExtId(const wb_uint8_t *chnName,wb_uint8_t fcExtId,wb_uint8_t enable);   //流控帧扩展ID
    wbSetDoCanReqExtId((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)reqsetextid.toUInt(&o,16),(wb_uint8_t)extischecked);  //扩展ID
    wbSetDoCanReqPaddingData((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)reqsetpad.toUInt(&o,16),framepadchecked);

    //回复选项
    QString recextid = ui->leRxExtId->text().mid(2,-1);
    char recischecked = ui->ckIsRxExtIdIncluded->isChecked();
    wbSetDoCanRespExtId((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)recextid.toUInt(&o,16),(wb_uint8_t)recischecked);

    //流控帧选项
    QString flpad = ui->leTxFcPaddingValue->text().mid(2,-1);
    QString flblock = ui->leTxFcBlockSize->text().mid(2,-1);
    QString flstmin = ui->leTxFcStMin->text().mid(2,-1);

    int decstmin = flstmin.toUInt(&o,16);
    if (decstmin >= 241 && decstmin <=249)
    {
        ui->leTxFcStMin->setText("0x00");
        flstmin = "00";
    }
    if (flstmin >=138 && flstmin <=240)
    {
        ui->leTxFcStMin->setText("0x00");
        flstmin = "00";
    }
    if (flstmin >= 250 && flstmin <= 255)
    {
        ui->leTxFcStMin->setText("0x00");
        flstmin = "00";
    }

    char recflischecked = ui->ckIsTxFcPadding->isChecked();
    //wbSetDoCanFlowControlId(const wb_uint8_t *chnName,wb_uint32_t fcid,bool enable);
    //wbSetDoCanFlowControlExtId(const wb_uint8_t *chnName,wb_uint8_t fcExtId,wb_uint8_t enable);
    wbSetDoCanFlowControlPaddingData((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)flpad.toUInt(&o,16),(wb_uint8_t)recflischecked);
    wbSetDoCanFlowControlBlockSize((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)flblock.toUInt(&o,16));
    wbSetDoCanFlowControlSTmin((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)flstmin.toUInt(&o,16));

    //CANFD DLC setting
    char canfdischecked = ui->canfdDlc->isChecked();
    QString canfddlclen = ui->canfdDlcSet->currentText();
    wbEnableDoCanCanfd((wb_int8_t *)mn1.toUtf8().constData(),(wb_uint8_t)canfdischecked,(wb_uint8_t)canfddlclen.toInt());

}

void DiagnosticSettingDialog::updateOverLIN()
{
    /// @date: 2024-01-10  14:44 change by ly
    /// @brief:update lin configuration
//    ConnObject &con = AppSingleton<ConnObject>::instance();
    QString channelname = m_truename;

    ui->padding->text();
    ui->p2time->text();
    ui->servicetype->currentIndex();
    ui->stmin->text();
    wbEnableDoLin((wb_int8_t*)channelname.toUtf8().constData(),ui->linenable->checkState());
    if (ui->linenable->isChecked())
    {
        wbSetDoLinMode((wb_int8_t*)channelname.toUtf8().constData(),ui->master->isChecked());
        if(ui->master->isChecked())
        {
            wbSetDoLinMasterNad((wb_int8_t*)channelname.toUtf8().constData(),*ui->nad->text().toUtf8().data());
        }
        else
        {
            wbSetDoLinSlaveNad((wb_int8_t*)channelname.toUtf8().constData(),*ui->nad->text().toUtf8().data());
        }
        if(ui->padding2->isChecked())
        {
            wbSetDoLinPadding((wb_int8_t*)channelname.toUtf8().constData(),ui->padding2->checkState(),*ui->padding->text().toUtf8().data());
        }
        wbSetDoLinStMin((wb_int8_t*)channelname.toUtf8().constData(),*ui->stmin->text().toUtf8().data());

    }

}


void DiagnosticSettingDialog::on_applybtn_clicked()
{
    /// @date: 2024-01-10  13:41 change by ly
    /// @brief:This code is only for hints, it does not take effect on the program.
    dialog = new QProgressDialog(tr("Downling"), tr("Cancel"), 0,0,this);
    dialog->setAttribute(Qt::WA_DeleteOnClose, true);
    dialog->setWindowTitle(tr("Processing"));
    dialog->setWindowModality(Qt::NonModal);
    dialog->resize(250,150);
    dialog->show();
    QTimer *timer = new QTimer(this);
    timer->start(1000);
    timer->setSingleShot(true);
    connect(timer,&QTimer::timeout,dialog,&QProgressDialog::cancel);

    updateOvercan();
    updateOverLIN();

    m_reqandresID mreqres;
    mreqres.reqid = ui->leTxReqId->text().mid(2,-1);
    mreqres.resid = ui->leRxId->text().mid(2,-1);
    mreqres.brsCheck = ui->canfdbrs->isChecked();
    emit passdata(mreqres);

    bool o =true;

    QString mn = m_truename;
    QString mn1 = mn.split('.').at(0);
    wb_uint16_t m_len =1000;
    wbOpenChn((wb_int8_t*)mn1.toUtf8().constData(),m_len);
    wbEnableDoCanByChn((wb_int8_t*)mn1.toUtf8().constData(),true);
    QString reqid1= ui->leTxReqId->text();
    quint32 reqid11 = reqid1.mid(2,-1).toUInt(&o,16);
    QString reid1= ui->leRxId->text();
    quint32 reid11 = reid1.mid(2,-1).toUInt(&o,16);
    wbSetDoCanIds((wb_int8_t*)mn1.toUtf8().constData(),(wb_uint32_t)reqid11,(wb_uint32_t)reid11);
    emit reqIdAndRespIdChanged();
    QString mm =ui->lineEdit->text();
    emit displayData(mm);

}

void DiagnosticSettingDialog::linNumchange(int nums)
{
    m_linnums = nums;

    ui->bustype->clear();
    for (int i= 0; i<m_cannums;i++)
    {
        ui->bustype->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i= 0; i<m_linnums;i++)
    {
        ui->bustype->addItem(QString("LIN-%1").arg(i+1));
    }
}

void DiagnosticSettingDialog::canNumchange(int nums)
{
    m_cannums = nums;

    ui->bustype->clear();
    for (int i= 0; i<m_cannums;i++)
    {
        ui->bustype->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i= 0; i<m_linnums;i++)
    {
        ui->bustype->addItem(QString("LIN-%1").arg(i+1));
    }
}

void DiagnosticSettingDialog::onbustypeIndexChanged(int index)
{
    ConnObject &connObj =  AppSingleton<ConnObject>::instance();
    QString m_virtualname = ui->bustype->currentText();
    qDebug() << "m_virtualname name: "<<m_virtualname;
    m_truename = connObj.getRealName(m_virtualname);

    if(m_virtualname.left(3) == "CAN")
    {
        ui->protocalBox->setCurrentIndex(0);
    }else if(m_virtualname.left(3) == "LIN")
    {
        ui->protocalBox->setCurrentIndex(1);
    }else
        ui->protocalBox->setCurrentIndex(2);

    emit passbusname(m_truename);
}

void DiagnosticSettingDialog::onprotocaltypeIndexChanged(int index)
{
    QList<QString> canProtocal = {"ISO15765-2"};
    QList<QString> ehernetProtocal = {"ISO13400-2"};
    QList<QString> linProtocal = {"ISO17987-2"};

    if (index ==0 )
    {
        ui->cmbTransportLayer->clear();
        foreach(QString mProtocal,canProtocal)
        {

            ui->cmbTransportLayer->addItem(mProtocal);
            ui->stkWidgetTransportLayer->setCurrentIndex(0);
        }
    }
    else if (index == 1)
    {
        ui->cmbTransportLayer->clear();
        foreach(QString mProtocal,linProtocal)
        {
            ui->cmbTransportLayer->addItem(mProtocal);
            ui->stkWidgetTransportLayer->setCurrentIndex(1);
        }
    }
    else
    {
        ui->cmbTransportLayer->clear();
        foreach(QString mProtocal,ehernetProtocal)
        {
            ui->cmbTransportLayer->addItem(mProtocal);
            ui->stkWidgetTransportLayer->setCurrentIndex(2);
        }
    }
}

void DiagnosticSettingDialog::onUpdateChnList(const QList<Channel> &chnList)
{
    m_chnEnList = chnList;

}

void DiagnosticSettingDialog::on_buttonBox_clicked(QAbstractButton *button)
{

    /// @date: 2024-01-10  10:02 change by ly
    /// @brief:add LIN configuration
    /// Decide whether to issue a configuration based on the current page
        updateOvercan();
        QString channelname = m_channelName;

        QString tchannelname = channelname.split('.').at(0);
        wb_uint16_t m_len =1000;
        wbOpenChn((wb_int8_t*)tchannelname.toUtf8().constData(),m_len);
        wbEnableDoCanByChn((wb_int8_t*)tchannelname.toUtf8().constData(),true);
        QString reqid1= ui->leTxReqId->text();
        bool o =true;
        quint32 reqid = reqid1.mid(2,-1).toUInt(&o,16);
        QString reid1= ui->leRxId->text();
        quint32 reid = reid1.mid(2,-1).toUInt(&o,16);
        wbSetDoCanIds((wb_int8_t*)tchannelname.toUtf8().constData(),(wb_uint32_t)reqid,(wb_uint32_t)reid);
        QString mm =ui->lineEdit->text();

        if (mm == NULL)
        {

            return;
        }
        emit displayData(mm);
        int ll  =mm.length();
        wb_uint8_t m = ui->canfdbrs->isChecked();
        wbSendDoCanData((wb_int8_t*)tchannelname.toUtf8().constData(),(wb_uint8_t*)mm.toUtf8().constData(),(wb_uint16_t)ll,m);
        emit reqIdAndRespIdChanged();

}


void DiagnosticSettingDialog::callbackrecdata()
{
    QString m_revname = m_channelName.split('.').at(0);
    QString rm ="";
    dl.resize(100);
    int dll = 100;
    int dt = 0;
    wbRecvDoCanData((wb_int8_t*)m_revname.toUtf8().constData(),(wb_uint8_t*)dl.data(),(wb_uint16_t*)dll,dt);
}

void DiagnosticSettingDialog::recedata()
{
    QString m_revname = m_channelName.split('.').at(0);
    QString rm ="";
    dl.resize(100);
    int dll = 100;
    int dt = 0;
    wbRecvDoCanData((wb_int8_t*)m_revname.toUtf8().constData(),(wb_uint8_t*)dl.data(),(wb_uint16_t*)dll,dt);
    emit sigshow();
}

void DiagnosticSettingDialog::showdata()
{

//    ui->plainTextEdit->setPlainText(dl.data());
}

void DiagnosticSettingDialog::on_leTxReqId_editingFinished()
{
    ui->leTxFcId->setText(ui->leTxReqId->text());
    bool ok = false;
    quint32 id = ui->leTxFcId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }

    //set testerPresent request id
    ui->leReqId0x3E_Cyclic->setText("0x" + QString::number(id, 16));
    m_testerPresentSettings->setRequestID(id);
    quint32 idMask = 0x7ff;
    if (IS_EXTENDED(id)) {
        idMask = 0x1FFFFFFF; //29 bits
    }
    if (m_tplayerType == UDSOverCan) {
        m_isotpSettings->txFcId = id;
        m_isotpSettings->rxIdMask = idMask;
    } else {
        m_doip->setSourceAddress(id);
    }
    ui->leReqId0x3E_Cyclic->setText("0x" + QString::number(id, 16));
    emit reqIdAndRespIdChanged();
}

void DiagnosticSettingDialog::on_leRxId_editingFinished()
{
    ui->leRxFcId->setText(ui->leRxId->text());
    bool ok = false;
    quint32 id = ui->leRxFcId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (m_tplayerType == UDSOverCan) {
        ui->leRxFcId->setText(ui->leRxId->text());

        m_isotpSettings->rxId = id;
        m_isotpSettings->rxFcId = id;
        quint32 idMask = 0x7ff;
        if (IS_EXTENDED(id)) {
            idMask = 0x1FFFFFFF; //29 bits
        }
        m_isotpSettings->rxIdMask = idMask;
        ui->leRxIdMask->setText("0x" + QString::number(idMask, 16));
    } else if (m_tplayerType == UDSOverIP) {
		m_doip->setTargetAddress(id);
    }

    ui->leResponseId0x3E_Cyclic->setText("0x" + QString::number(id, 16));
    m_testerPresentSettings->setResponseID(id);
    emit reqIdAndRespIdChanged();
}

void DiagnosticSettingDialog::on_leRxFcId_editingFinished()
{
    bool ok = false;
    quint32 id = ui->leRxFcId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    m_isotpSettings->rxFcId = id;
}

void DiagnosticSettingDialog::on_leRxFcExtId_editingFinished()
{
    bool ok = false;
    quint32 id = ui->leRxFcExtId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (isValidInput(0, 0xff, id, 16)) {
        m_isotpSettings->rxFcExtId = id;
        ui->leRxFcExtId->setText("0x" + QString::number(id, 16));
    }
}

void DiagnosticSettingDialog::on_leTxExtId_editingFinished()
{
    bool ok = false;
    quint32 id = ui->leTxExtId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (isValidInput(0, 0xff, id, 16)) {
        m_isotpSettings->txExtId = id;
        ui->leTxExtId->setText("0x" + QString::number(id, 16).toUpper());
    }
}

void DiagnosticSettingDialog::on_leStMinValue_editingFinished()
{
    bool ok = false;
    quint32 value = ui->leStMinValue->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }

    if (isValidInput(0, 0xFF, value, 16)) {
        m_isotpSettings->stMinValue = value;
        ui->leStMinValue->setText("0x" + QString::number(value, 16).toUpper());
    }
}

void DiagnosticSettingDialog::on_ckIsTxOnlyIsotpMsgDisplayed_toggled(bool checked)
{
    m_isotpSettings->isTxOnlyIsotpMsgDisplayed = checked;
}

void DiagnosticSettingDialog::on_ckIsRxFcExtIdIncluded_toggled(bool checked)
{
    m_isotpSettings->isRxFcExtIdIncluded = checked;
}

void DiagnosticSettingDialog::on_ckIsTxExtIdIncluded_toggled(bool checked)
{
    m_isotpSettings->isTxExtIdIncluded = checked;
}

void DiagnosticSettingDialog::on_ckIsOverwriteRxFcStMin_toggled(bool checked)
{
    m_isotpSettings->isOverwriteRxFcStMin = checked;
}

void DiagnosticSettingDialog::on_ckIsTxFramePadding_toggled(bool checked)
{
    m_isotpSettings->isTxFramePadding = checked;
}

void DiagnosticSettingDialog::on_leTxPaddingValue_editingFinished()
{
    bool ok = false;
    quint32 id = ui->leTxPaddingValue->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (isValidInput(0, 0xff, id, 16)) {
        m_isotpSettings->txFramingPaddingValue = id;
        ui->leTxPaddingValue->setText("0x" + QString::number(id, 16).toUpper());
        // updateTesterPresent padding
        m_testerPresentSettings->setPadding(id);
    }
}

void DiagnosticSettingDialog::on_leRxIdMask_editingFinished()
{
    bool ok = false;
    quint32 mask = ui->leRxIdMask->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    m_isotpSettings->rxIdMask = mask;
}

void DiagnosticSettingDialog::on_ckIsRxExtIdIncluded_toggled(bool checked)
{
    m_isotpSettings->isRxExtIdIncluded = checked;
}

void DiagnosticSettingDialog::on_leRxExtId_editingFinished()
{
    bool ok = false;
    quint32 id = ui->leRxExtId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (isValidInput(0, 0xff, id, 16)) {
        m_isotpSettings->rxExtId = id;
        ui->leRxExtId->setText("0x" + QString::number(id, 16).toUpper());
    }
}

void DiagnosticSettingDialog::on_leRxExtIdMask_editingFinished()
{
    bool ok = false;
    quint32 value = ui->leRxExtIdMask->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    m_isotpSettings->rxExtIdMask = value;
}

void DiagnosticSettingDialog::on_ckIsRxOnlyIsotpMsgDisplayed_toggled(bool checked)
{
    m_isotpSettings->isRxOnlyIsotpMsgDisplayed = checked;
}

void DiagnosticSettingDialog::on_leTxFcId_editingFinished()
{
    //flow control options
    bool ok = false;
    quint32 id = ui->leTxFcId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    m_isotpSettings->txFcId = id;
}

void DiagnosticSettingDialog::on_ckIsTxFcExtIdIncluded_toggled(bool checked)
{
    m_isotpSettings->isTxFcExtIdIncluded = checked;
}

void DiagnosticSettingDialog::on_leTxFcExtId_editingFinished()
{
    bool ok = false;
    quint32 id = ui->leTxFcExtId->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (isValidInput(0, 0xff, id, 16)) {
        m_isotpSettings->txFcExtId = id;
        ui->leTxFcExtId->setText("0x" + QString::number(id, 16).toUpper());
    }
}

void DiagnosticSettingDialog::on_ckIsTxFcPadding_toggled(bool checked)
{
    m_isotpSettings->isTxFcPadding = checked;
}

void DiagnosticSettingDialog::on_leTxFcPaddingValue_editingFinished()
{
    bool ok = false;
    quint8 v = ui->leTxFcPaddingValue->text().toUInt(&ok, 16);
    m_isotpSettings->txFcPaddingValue = v;
}

void DiagnosticSettingDialog::on_leTxFcBlockSize_editingFinished()
{
    bool ok = false;
    quint32 blockSize = ui->leTxFcBlockSize->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (isValidInput(0, 0xff, blockSize, 16)) {
        m_isotpSettings->txFcBlockSize = blockSize;
        ui->leTxFcBlockSize->setText("0x" + QString::number(blockSize, 16).toUpper());
    }
}

void DiagnosticSettingDialog::on_leTxFcStMin_editingFinished()
{
    bool ok = false;
    bool o =true;
    quint32 stMin = ui->leTxFcStMin->text().toUInt(&ok, 16);
//    if (!ok) {
//        return;
//    }
//    if (isValidInput(0, 0xff, stMin, 16)) {
////        m_isotpSettings->txFcStMin = stMin;
//        ui->leTxFcStMin->setText("0x" + QString::number(stMin, 16).toUpper());
//    }

    int flstmin = ui->leTxFcStMin->text().mid(2,-1).toUInt(&o,16);
//    if (QString::compare(flstmin, "F1", Qt::CaseInsensitive) && QString::compare(flstmin, "F9", Qt::CaseInsensitive))
//    {
//        flstmin = "00";
//    }
    if (flstmin >=138 && flstmin <=240)
    {
        emit showbox();
        ui->leTxFcStMin->setText("0x00");
        flstmin = 0;
    }
    if (flstmin >= 250 && flstmin <= 255)
    {
        emit showbox();
        ui->leTxFcStMin->setText("0x00");
        flstmin = 0;
    }
}

void DiagnosticSettingDialog::on_rbTxFcFsValueCTS_toggled(bool checked)
{

}

void DiagnosticSettingDialog::on_rbTxFcFsValueWT_toggled(bool checked)
{

}


bool DiagnosticSettingDialog::isValidInput(quint32 low, quint32 up, quint32 input, int decimal)
{
    if (input > up || input < low) {
        QString prefix = (decimal == 16) ? "0x" : "";
        QString arg0 = prefix + QString::number(low, decimal);
        QString arg1 = prefix + QString::number(up, decimal);
        QString arg2 = prefix + QString::number(input, decimal);
        QString warning = QString("This Value Range is Limitted frome %0 to %1, You Input %2").arg(arg0, arg1, arg2);
        QMessageBox::warning(this, QString("Warning:"), warning);
        return false;
    }
    return true;
}

void DiagnosticSettingDialog::on_protocalBox_currentIndexChanged(int index)
{
    m_tplayerType = static_cast<UDSTPType>(index);
    if (m_tplayerType == UDSTPType::UDSOverCan)
    {
        m_tpLayer = m_iso15765;
        ui->canfdsetting->show();
        ui->pbISOTPAdvancedSetting->setVisible(true);
        ui->canfdsetting->move(canfdpos);
        ui->stkWidgetTransportLayer->move(propos);

    }
    else if (m_tplayerType == UDSTPType::UDSOverIP)
    {
        m_tpLayer = m_doip;
        ui->pbISOTPAdvancedSetting->setVisible(false);
        ui->canfdsetting->hide();
        ui->stkWidgetTransportLayer->move(canfdpos);
    }
    else if (m_tplayerType == UDSTPType::UDSOverLIN)
    {
//        m_tpLayer = m_lin;
        ui->pbISOTPAdvancedSetting->setVisible(false);
        ui->canfdsetting->hide();
        ui->stkWidgetTransportLayer->move(canfdpos);
    }
    // emit transportlayer changed to diagnostic window
    emit sigTransportLayerChanged(m_tplayerType);
    ui->stkWidgetTransportLayer->setCurrentIndex(index);
}

void DiagnosticSettingDialog::on_cmbInterface_currentIndexChanged(int index)
{
    /* available
     * 0 can1
     * 1 can2
     */
    if (index == 0 || index == 1) {
        m_bus = index;
        m_tpLayer->setBus(m_bus);
    }

}

void DiagnosticSettingDialog::updateISO15765WidgetSettings()
{
//    ui->leTxReqId->setText(QString("0x") + QString::number(m_isotpSettings->txFcId, 16));
//    ui->leRxFcId->setText(QString("0x") + QString::number(m_isotpSettings->rxFcId, 16));

//    // Tx options
//    ui->ckIsTxExtIdIncluded->setChecked(m_isotpSettings->isTxExtIdIncluded);
//    ui->leTxExtId->setText(QString("0x%1").arg(m_isotpSettings->txExtId, 2, 16, QChar('0')));
//    ui->ckIsRxFcExtIdIncluded->setChecked(m_isotpSettings->isRxFcExtIdIncluded);
//    ui->leRxFcExtId->setText(QString("0x%1").arg(m_isotpSettings->rxFcExtId, 2, 16, QChar('0')));
//    ui->ckIsTxFramePadding->setChecked(m_isotpSettings->isTxFramePadding);
//    ui->leTxPaddingValue->setText(QString("0x%1").arg(m_isotpSettings->txFramingPaddingValue, 2, 16, QChar('0')));

//    ui->ckIsOverwriteRxFcStMin->setChecked(m_isotpSettings->isOverwriteRxFcStMin);
//    ui->leStMinValue->setText(QString::number(m_isotpSettings->stMinValue));
//    ui->ckIsTxOnlyIsotpMsgDisplayed->setChecked(m_isotpSettings->isTxOnlyIsotpMsgDisplayed);

//    // RX options
//    ui->leRxId->setText(QString("0x") + QString::number(m_isotpSettings->rxId, 16));
//    ui->leRxIdMask->setText(QString("0x%1").arg(m_isotpSettings->rxIdMask, 2, 16, QChar('0')));
//    ui->ckIsRxExtIdIncluded->setChecked(m_isotpSettings->isRxExtIdIncluded);
//    ui->leRxExtId->setText(QString("0x%1").arg(m_isotpSettings->rxExtId, 2, 16, QChar('0')));

//    if (m_isotpSettings->rxExtIdMask != 0) {
//        ui->leRxExtIdMask->setText(QString("0x%1").arg(m_isotpSettings->rxExtIdMask, 2, 16, QChar('0')));
//    } else {
//        ui->leRxExtIdMask->setText("0xFF");
//    }

//    ui->ckIsRxOnlyIsotpMsgDisplayed->setChecked(m_isotpSettings->isRxOnlyIsotpMsgDisplayed);

//    // TX flow control
//    ui->leTxFcId->setText(QString("0x") + QString::number(m_isotpSettings->txFcId, 16));
//    ui->ckIsTxFcExtIdIncluded->setChecked(m_isotpSettings->isTxFcExtIdIncluded);
//    ui->leTxFcExtId->setText(QString("0x%1").arg(m_isotpSettings->txFcExtId, 2, 16, QChar('0')));
//    ui->ckIsTxFcPadding->setChecked(m_isotpSettings->isTxFcPadding);
//    ui->leTxFcPaddingValue->setText(QString("0x%1").arg(m_isotpSettings->txFcPaddingValue, 2, 16, QChar('0')));
//    if (m_isotpSettings->txFcFsValue) {
//        ui->rbTxFcFsValueWT->setChecked(true);
//    } else {
//        ui->rbTxFcFsValueCTS->setChecked(true);
//    }
//    ui->leTxFcBlockSize->setText(QString::number(m_isotpSettings->txFcBlockSize));
//    ui->leTxFcStMin->setText(QString::number(m_isotpSettings->txFcStMin));
}


void DiagnosticSettingDialog::on_gbTestPresentCyclic_toggled(bool arg1)
{
    m_testerPresentSettings->setEnabled(arg1);
}


void DiagnosticSettingDialog::on_leTPRInterval_editingFinished()
{
    m_testerPresentSettings->setInterval(ui->leTPRInterval->text().toUInt());
}


void DiagnosticSettingDialog::on_ckSuppressPosRes0x3E_Cyclic_toggled(bool checked)
{
    m_testerPresentSettings->setSuppressPosRspMsgIndicationBit(checked);
}


void DiagnosticSettingDialog::on_cmbSubFunction0x3E_Cyclic_currentIndexChanged(const int index)
{
    m_testerPresentSettings->setSubFunction(index);
}


void DiagnosticSettingDialog::on_rbPhysicalRequest0x3E_Cyclic_toggled(bool checked)
{
    m_testerPresentSettings->setPhyRequest(checked);
}

void DiagnosticSettingDialog::on_pushButton_clicked()
{
    m_tcpsocket = new QTcpSocket(this);
//    m_tcpSocket->bind(m_bindAddress);
//    m_tcpsocket->connectToHost("192.168.0.124",13400);
//    m_tcpsocket->write(ui->textEdit->toPlainText().toLatin1().data());
    emit sigTCPdata();
}

void DiagnosticSettingDialog::on_pbReqVehicleId_clicked()
{
    if (m_doip) {
        if(ui->manuset->isChecked())
        {
            QHostAddress addr;
            QString str=getManualIp();
            if(!addr.setAddress(str))
            {
                QMessageBox::critical(this,"Error","Invalid IP address!");
                return;
            }
            if(ui->port->text().isEmpty())
            {
                QMessageBox::critical(this,"Error","Port ss not set!");
                return;
            }
            m_doip->setRemoteIp(str);
            m_doip->setRemotePort(ui->port->text().toUInt());
            m_doip->setUseManuset(true);
        }
        if(ui->multicast->isChecked())
        {
            QHostAddress addr;
            QString str=getMulticastIp();
            if(!addr.setAddress(str))
            {
                QMessageBox::critical(this,"Error","Invalid IP address!");
                return;
            }
            if(ui->port->text().isEmpty())
            {
                QMessageBox::critical(this,"Error","Port ss not set!");
                return;
            }
            m_doip->setRemoteIp(str);
            m_doip->setRemotePort(ui->lineEdit_3->text().toUInt());
            m_doip->setUseManuset(true);
        }

        emit sigSendRequestVehicleId();
    }
}

void DiagnosticSettingDialog::on_pbUnLoadCdd_clicked()
{
    ui->leCddPath->clear();
    m_cddData->clearAllService();
    emit unloadCdd();
}

void DiagnosticSettingDialog::rdbtclicked(int id)
{
//    ui->verticalLayout->setEnabled(id==1);
    ui->port->setEnabled(id==1);
    ui->ip1->setEnabled(id==1);
    ui->ip2->setEnabled(id==1);
    ui->ip3->setEnabled(id==1);
    ui->ip4->setEnabled(id==1);


    m_doip->setUseManuset(id==1);

    /// @date: 2023.09.15 change by ly
    /// @brief:UDP multicast fuction
    ui->lineEdit_3->setEnabled(id==2);
    ui->lineEdit_2->setEnabled(id==2);
    ui->lineEdit_4->setEnabled(id==2);
    ui->lineEdit_5->setEnabled(id==2);
    ui->lineEdit_6->setEnabled(id==2);

//    ui->label_24->setVisible(id==2);
//    ui->label_25->setVisible(id==2);
//    ui->label_26->setVisible(id==2);
//    ui->label_15->setVisible(id==1);
//    ui->label_16->setVisible(id==1);
//    ui->label_17->setVisible(id==1);


    if (id == 2)
    {
        m_doip->multcastsig = true;
    }
    else
    {
        m_doip->multcastsig = false;
    }
}

void DiagnosticSettingDialog::loadCddClicked()
{
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();

    QString fileName = QFileDialog::getOpenFileName(this, QString("Load CDD"), appconfig.m_cddFilePath, "*.cdd");
    if (fileName.isEmpty()) return;
    QFileInfo fi(fileName);
    appconfig.m_cddFilePath = fi.path();

    ui->leCddPath->setText(fileName);

    //parse cdd
    m_cddData->parseCddFile(fileName);

    //fill service in cdd file
    if (m_cddData->getCddIsLoaded()) {
        updateTransportLayerSettigns();
        updateDiagnosticSettings();
    }
}


