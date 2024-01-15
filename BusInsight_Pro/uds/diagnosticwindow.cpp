#include "diagnosticwindow.h"
#include "ui_diagnosticwindow.h"
#include <QToolBar>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QContextMenuEvent>
#include <QDebug>
#include <QMenu>
#include <QTreeView>
#include <QDesktopWidget>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QMimeData>
#include "cdddata.h"
#include "cddmenumodel.h"
#include "appconfig.h"
#include "databasemanager.h"
/// @date: 2023.08.30 change by ly
/// @brief:
#include "wizbus_docan.h"
#include "servicemodel.h"
//#include "ui_diagnosticdialog.h"
#include "projectmanager.h"
#include "projectobject.h"
#include "connobject.h"
#include "appmessagebox.h"


/// @date: 2023.08.30 change by name
/// @brief:

#define INFO() qInfo() << __func__
extern bool isChinese;
DiagnosticWindow::DiagnosticWindow(QString name/*, IniNode &sectionConfig*//* IProject *p, int bus*/,int canNum ,int linNum,QWidget *parent, UDSTPType type) :
//    QMainWindow(parent),
    QWidget(parent),
    m_name(name),
    m_cannums(canNum),
    m_linnums(linNum),
    ui(new Ui::DiagnosticWindow),
//    m_pro(p),
//    m_sectionConfig(sectionConfig),
    m_serviceListState(STOPPED),
    m_windowTitle(name),
    m_readDIDModel(new QStandardItemModel(0, 3, this)),
    m_writeDIDFBModel(new QStandardItemModel(0, 3, this)),
    m_tplayerType(type)
{
//    ui->setupUi(this);
    initUi();

    initDiagnosticSettingDialog();

    initToobars();

    initCanConnection();//wj

    initServiceListTreeView();

    initTraceView();

    initWidgetIndexTable();

    initResponseIdConnections();

    enableServiceNameEditFunction();

    initRequestIdConnections();

    initComboxSubFunctions();

    initPhyscialRequestAndFunctionalRequestRadioBox();

    initSuppressPosResConnections();

    initReadDIDService();

    initWriteDIDService();

    initReadDTCInformationDTCStatusMaskBitsConnections();

    initHexInputWidgetsValidator();

    createUdsTraceContexMenu();

    initLaunchServiceConnections();

    initSecurityAccessFunctionBlock();

    ui->udsServiceManageTreeView->setColumnWidth(0,280);
//    ui->udsServiceManageTreeView->setContentsMargins(5,0,0,0);
    ui->udsServiceSubWidget->setCurrentIndex(1);
    QFont font = ui->udsServiceSubWidget->font();
    font.setPointSize(8); // 设置字体大小为14
    ui->udsServiceSubWidget->setFont(font);
    ui->udsServiceManageTreeView->setFont(font);
    connect(ui->udsCddMenuServiceView, &QTreeView::doubleClicked, this, &DiagnosticWindow::cddMenuDoubleClicked);
    connect(ui->udsStdMenuListWidget, &QListWidget::doubleClicked, this, &DiagnosticWindow::stdMenuDoubleClicked);
    connect(m_testerPresentSettings, &UdsTesterPresentCyclic::sigServiceLog, m_udsTraceModel, &UdsTraceModel::handleUdsLogInfo);


    m_cddData = CddData::instance();
    connect(m_cddData, &CddData::sigCddIsLoaded, this, &DiagnosticWindow::cddFileIsLoaded);
    ui->udsMenuWidget->setCurrentIndex(0);
    connect(this,&DiagnosticWindow::m_play,this,&DiagnosticWindow::newdiagnoseservice);
    fillConfig();
    if (m_model->getGroupServiceList().size() == 0)
        addNewServiceGroupItem(); //the default group

    addNewDisplayGroupItem();   //the display group
    qRegisterMetaType<m_reqandresID>("m_reqandresID&");
    showUdsSettingDialog();
    ui->stackedWidget->setCurrentIndex(1);
    connect(this,&DiagnosticWindow::showdatalen,this,&DiagnosticWindow::showDatalenError);

    connect(m_settingDialog,&DiagnosticSettingDialog::servicetypechange,m_udsClient,&UDSClient::curservicetype);
    ui->load->hide();
    ui->groupBox->hide();
}

void DiagnosticWindow::showDatalenError()
{
    QMessageBox::warning(this,"Warnning","Please select the correct device channel",QMessageBox::Yes);
}

/// @date: 2023.08.30 change by ly
/// @brief:
void DiagnosticWindow::passdata(m_reqandresID &mreqres)
{
    qid = mreqres.reqid;
    pid = mreqres.resid;
}

void DiagnosticWindow::updatedata(wb_uint8_t *datalen,wb_uint16_t dll)
{
    int length = int(dll);
    m_rrdata = QByteArray(reinterpret_cast<char*>(datalen), length);

    if (!m_rrdata.isEmpty())
    {
        emit passRecdata(m_rrdata);
    }
//    emit updaterecdata();
}

void DiagnosticWindow::updateLINdata(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen)
{
    unsigned char mlinid = linId;
    unsigned char mnad = nad;
    int len = int(datalen);
    m_lindata = QByteArray(reinterpret_cast<char*>(data), len);
}


void DiagnosticWindow::initDiagnosticSettingDialog()
{
    if (m_settingDialog == nullptr) {
        m_settingDialog = new DiagnosticSettingDialog(m_name,m_pro, m_model, nullptr);
        m_settingDialog->canNumchange(m_cannums);
        m_settingDialog->linNumchange(m_linnums);
        ProjectObject &obj = AppSingleton<ProjectObject>::instance();
        connect(&obj,&ProjectObject::canNumChange,m_settingDialog,&DiagnosticSettingDialog::canNumchange);
        connect(&obj,&ProjectObject::linNumChange,m_settingDialog,&DiagnosticSettingDialog::linNumchange);
        connect(m_settingDialog,&DiagnosticSettingDialog::passbusname,this,&DiagnosticWindow::updatebusname);

//        m_settingDialog->mmname = mname;
        m_isotpSettings = m_settingDialog->getIsotpSettings();
        m_doip = m_settingDialog->getDoip();
        connect(this, &DiagnosticWindow::sigCloseDoiPConnection, m_doip, &DoIPClient::closeConnection);
        connect(m_settingDialog, &DiagnosticSettingDialog::sigTransportLayerChanged, this, &DiagnosticWindow::updateTransportLayer);
        connect(m_settingDialog,&DiagnosticSettingDialog::passdata,m_doip,&DoIPClient::passdata);
//        m_iso15765 = m_settingDialog->getIso15765();
        m_tplayer = m_settingDialog->getTpLayer();
        m_testerPresentSettings = m_settingDialog->getTesterPresentSettings();
        connect(m_settingDialog, &DiagnosticSettingDialog::reqIdAndRespIdChanged, this, &DiagnosticWindow::updateServiceInfo);
        connect(m_settingDialog, &DiagnosticSettingDialog::unloadCdd, this, &DiagnosticWindow::unloadCdd);
        connect(m_settingDialog,&DiagnosticSettingDialog::passdata,this,&DiagnosticWindow::passdata);
        connect(m_settingDialog,&DiagnosticSettingDialog::passdata,this,&DiagnosticWindow::passid);
        connect(m_settingDialog,&DiagnosticSettingDialog::displayData,this,&DiagnosticWindow::updateCustomizeddata);

        m_dolin = m_settingDialog->getDolin();
    }
}

void DiagnosticWindow::updatebusname(QString &m_busName)
{
    m_busname = m_busName;

//    wbSetDoCanRecvDataCallBackObj((const wb_int8_t *)m_busname.toLatin1().data(),std::bind(&DiagnosticWindow::updatedata,this,std::placeholders::_1,std::placeholders::_2));
}

void DiagnosticWindow::updateTransportLayer(int i)
{
    m_tplayerType = static_cast<UDSTPType>(i);
    m_tplayer = m_settingDialog->getTpLayer();
    m_udsClient->setTpLayer(m_tplayer);
    emit transtptype(m_tplayerType);
}

void DiagnosticWindow::setGroupControlEnabled(bool enabled)
{
    ui->leGroupServiceName->setEnabled(enabled);
    ui->leGroupServicesDelay->setEnabled(enabled);
    ui->pbLaunchGroupServices->setEnabled(enabled);
}

void DiagnosticWindow::createCddServiceData(QString itemText, ServiceData &cddServiceData)
{
    if (itemText != "Create raw value") {  //not "Create raw value"
        QString idAndRawData = itemText.mid(0, itemText.indexOf('-') - 1);
        QStringList text = idAndRawData.simplified().split(' ');
        cddServiceData.serviceId = text[0].toUInt(nullptr, 16);
        cddServiceData.rawData.clear();
        cddServiceData.serviceName = itemText.mid(itemText.indexOf('-') + 2);
        for (int i = 1; i < text.size(); i++) {
            cddServiceData.rawData.append(text[i]);
        }
    } else {
        cddServiceData.serviceName = itemText;
        cddServiceData.serviceId = CustomizedService;
        cddServiceData.rawData.clear();
    }
   if (m_isotpSettings) {
//       cddServiceData.requestId = m_isotpSettings->rxExtId;
//       cddServiceData.responseId = m_isotpSettings->rxId;
   }
}

void DiagnosticWindow::createStdServiceData(QString itemText, ServiceData &stdServiceData)
{
    QStringList itemTextList = itemText.simplified().split('-');
    bool ok = false;
    stdServiceData.serviceId = itemTextList[0].mid(1, itemTextList[0].length() - 2).toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    if (m_isotpSettings) {
//        stdServiceData.requestId = m_isotpSettings->rxExtId;
//        stdServiceData.responseId = m_isotpSettings->rxId;
    } else if (m_doip){
        stdServiceData.requestId = m_doip->getTargetAddress();
        stdServiceData.responseId = m_doip->getSourceAddress();
    }
    stdServiceData.serviceName = itemTextList[1].mid(1);
}


void DiagnosticWindow::stdMenuDoubleClicked(const QModelIndex &index)
{
    if (!index.isValid()) {
        return;
    }
    QListWidgetItem *item =  static_cast<QListWidgetItem*>(index.internalPointer());
    if (item == nullptr) return;
    QString itemData = item->data(index.column()).toString().simplified();
    ServiceData stdServiceData;
    createStdServiceData(itemData, stdServiceData);
    if (stdServiceData.serviceName.isEmpty()) return;
    addServiceToGroup(stdServiceData, m_curGroupItem->childCount() - 1);
//    m_rootItem = m_curGroupItem;
}


void DiagnosticWindow::cddMenuDoubleClicked(const QModelIndex &index)
{
    if (!index.isValid() || !index.parent().isValid()) {
        return;
    }
    cddMenuTreeItem *item = static_cast<cddMenuTreeItem*>(index.internalPointer());
    if (item == nullptr) return;
    QString itemData = item->data(index.column()).toString().simplified();
    ServiceData cddServiceData;
    createCddServiceData(itemData, cddServiceData);
    if (cddServiceData.serviceName.isEmpty()) return;
    addServiceToGroup(cddServiceData, m_curGroupItem->childCount() - 1);
}

void DiagnosticWindow::addServiceToGroup(ServiceData &serviceData, int row)
{
    // create uds service, add it to cur group service
    if (m_curGroupItem == nullptr) return;
    // standard and cdd
    m_tplayerType = m_settingDialog->tplayerType();
    if (m_tplayerType == UDSOverCan) {
//        if (m_isotpSettings != nullptr && serviceData.requestId != m_isotpSettings->txFcId) {
//            serviceData.requestId = m_isotpSettings->txFcId;
//        }
//        if (m_isotpSettings != nullptr && serviceData.responseId != m_isotpSettings->rxId) {
//            serviceData.responseId = m_isotpSettings->rxId;
//        }
    } else if (m_tplayerType == UDSOverIP) {
        if (m_doip != nullptr && serviceData.requestId != m_doip->getTargetAddress()) {
            serviceData.requestId = m_doip->getTargetAddress();
        }
        if (m_doip != nullptr && serviceData.responseId != m_doip->getSourceAddress()) {
            serviceData.responseId = m_doip->getSourceAddress();
        }
    }
    qInfo()<<"service data:"<<serviceData.rawData;
    m_model->handleAddNewServiceItem(serviceData, m_curGroupItem, row);
    ui->udsServiceManageTreeView->expandAll();
}

void DiagnosticWindow::cddFileIsLoaded(bool state)
{
    // enable cdd menu radio button
    ui->rbMenuCdd->setEnabled(state);
    QAbstractItemModel *model = ui->udsCddMenuServiceView->model();
    if (model != nullptr) {
        delete model;
    }
    model = new CddMenuModel(m_cddData);
    addCddServiceInfo(qobject_cast<CddMenuModel *>(model));
    ui->udsCddMenuServiceView->setHeaderHidden(true);
    ui->udsCddMenuServiceView->setModel(model);
    ui->udsCddMenuServiceView->expandAll();
}

void DiagnosticWindow::addCddServiceInfo(CddMenuModel *model)
{
   m_model->m_serviceInfo.clear();
   QHash<QString, ServiceType> tempServiceInfo = model->getServiceInfo();
   for (auto iter = tempServiceInfo.cbegin(); iter != tempServiceInfo.cend(); iter++) {
       m_model->m_serviceInfo.insert(iter.key(), iter.value());
   }
}

void DiagnosticWindow::initTraceView()
{
    m_udsTraceModel = new UdsTraceModel(this);
    ui->udsTraceTblView->setModel(m_udsTraceModel);
    ui->udsTraceTblView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->udsTraceTblView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->udsTraceTblView->horizontalHeader()->setStretchLastSection(true);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::eCOL_DIRECTION, 60);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::eCOL_TIMESTAMP, 100);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::eCOL_STATE, 100);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::eCOL_SERVICEDATA, 450);
    connect(m_model, &ServiceModel::sighandleServiceLogInfo, [&](const UdsLogFormat &logData){
        m_udsTraceModel->handleUdsLogInfo(logData);
        if ((logData.dir == RECEIVE) && (logData.service->getType() == ReadDataByID)) {
            handReadDataIdentifiersResponse(logData);
        }
        ui->udsTraceTblView->scrollToBottom();
    });
    connect(ui->udsTraceTblView, &QWidget::customContextMenuRequested, this, &DiagnosticWindow::handleUdsTraceTblViewCustomContextMenu);
}

void DiagnosticWindow::initUi()
{
    ui->setupUi(this);

    Qt::WindowFlags flags = Qt::Dialog;
    flags |= (Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    setWindowFlags(flags);

    const QRect availableGeometry =  QApplication::desktop()->availableGeometry(this);
    int h = availableGeometry.height() * 3 / 4;
    int w = h * 850 / 600;
    resize(w, h);

    QList<int> sizes;
    sizes << this->width() * 0.382 << this->width() * 0.618;
    ui->splitter->setSizes(sizes);

    ui->lbSeedAndKeySize0x27->hide();
    ui->spSizeOfKeyAndSeed0x27->hide();
    ui->labelControlEnableMask0x2F->setVisible(false);
    ui->pteControlEnableMask0x2F->setVisible(false);
    ui->labelControlState0x2F->setVisible(false);
    ui->pteControlState0x2F->setVisible(false);

//    ui->stackedWidget->setCurrentIndex(1);

//    ui->setting->setFixedSize(50, 50);
//    ui->setting->setStyleSheet("QPushButton { border-radius: 25px;}");
//    ui->setting->setFlat(true);
//    ui->setting->setText(QString(""));
//    ui->setting->setIcon(QIcon(":/images/setting.png"));
}

void DiagnosticWindow::initServiceListTreeView()
{
    // 1. init service group model
    // 2. init service group view
    ui->udsServiceManageTreeView->header()->setDefaultAlignment(Qt::AlignCenter);
    ui->udsServiceManageTreeView->header()->setHidden(true);
    ui->udsServiceManageTreeView->expandAll();

    m_udsClient = new UDSClient(m_tplayer, this,m_busname,m_tplayerType);
    connect(this,&DiagnosticWindow::passid,m_udsClient,&UDSClient::passid);
    connect(this,&DiagnosticWindow::passRecdata,m_udsClient,&UDSClient::revData,Qt::QueuedConnection);
    connect(this,&DiagnosticWindow::transtptype,m_udsClient,&UDSClient::updatetptype);
    // test code

    m_model = new ServiceModel(m_udsClient, m_curGroupItem, this);

    ui->udsServiceManageTreeView->setModel(m_model);
    ui->udsServiceManageTreeView->setAnimated(true);
    ui->udsServiceManageTreeView->header()->setVisible(true);
    ui->udsServiceManageTreeView->expandAll();
    ui->udsServiceManageTreeView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->udsServiceManageTreeView->setColumnWidth(0, 200);
    ui->udsServiceManageTreeView->setColumnWidth(1, 50);
    ui->udsServiceManageTreeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    connect(m_model, &ServiceModel::allServiceSent, this, &DiagnosticWindow::handleAllServicesSent);
    connect(this, &DiagnosticWindow::intervalChanged, m_model, &ServiceModel::intervalChanged);
    connect(ui->udsServiceManageTreeView, &QTreeView::customContextMenuRequested, this, &DiagnosticWindow::handleUdsServiceTreeViewCustomContextMenu);
}

void DiagnosticWindow::initToobars()
{
//    QToolBar *toolBar = addToolBar("Diagnostic Window");
////    m_topBtnGroup = new QButtonGroup(this);
////    m_topBtnGroup->addButton(ui->pushButton,0);
////    m_topBtnGroup->addButton(ui->pushButton_2,1);
//    toolBar->setMovable(false);
//    cfgWindow = toolBar->addAction(" Diagnostic Settings");
//    cfgWindow->setIcon(QIcon(":/images/setting.png"));
////    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked), this, &DiagnosticWindow::showUdsSettingDialog);
//    connect(cfgWindow, &QAction::triggered, this, &DiagnosticWindow::showUdsSettingDialog);

//    loadCddWindow = toolBar->addAction(" Load Cdd");
//    loadCddWindow->setIcon(QIcon(":/images/load.png"));
//    connect(loadCddWindow, &QAction::triggered, m_settingDialog, &DiagnosticSettingDialog::loadCddClicked);
    /// @date: 2023.10.10 change by ly
    /// @brief:replace toolbar by pushbutton
    connect(ui->setting,&QPushButton::clicked,this, &DiagnosticWindow::showUdsSettingDialog);
    connect(ui->load,&QPushButton::clicked,m_settingDialog, &DiagnosticSettingDialog::loadCddClicked);

}

void DiagnosticWindow::launchAllServices()
{
    INFO();
}

void DiagnosticWindow::handleUdsServiceTreeViewCustomContextMenu(const QPoint &point)
{
    QModelIndex index = ui->udsServiceManageTreeView->indexAt(point);
    if (!index.isValid())
        return;
    ServiceTreeItem *treeItem =  static_cast<ServiceTreeItem *>(index.internalPointer());
    bool addDeleteBtn = false;
    if (treeItem->itemData()->getType() == ADD_NEW_SERVICE){
        return;
    }
    else if(treeItem->itemData()->getType() == ServiceGroup)
    {
        if(treeItem->childCount()==0) return;
        else addDeleteBtn = true;
    }

    QAction *enableAction = 0;
    QAction *disableAction = 0;

    m_serviceContexMenu = new QMenu(this);
    m_serviceContexMenu->setAttribute(Qt::WA_DeleteOnClose);    //Ensure that the menu is deconstructed after closing
    if(addDeleteBtn)
    {
        m_deleteGroupAction = m_serviceContexMenu->addAction("delete Services Group");
        connect(m_deleteGroupAction,&QAction::triggered,[&](){
            m_model->removeGroup(index);
            ui->udsServiceManageTreeView->expandAll();
            setGroupControlEnabled(false);
        });
    }

    m_newGroupAction = m_serviceContexMenu->addAction("New Services Group");
    m_newGroupAction->setVisible(false);
    connect(m_newGroupAction, &QAction::triggered, this, &DiagnosticWindow::addNewServiceGroup);


    enableAction = m_serviceContexMenu->addAction(tr("&Enable"));
    connect(enableAction, &QAction::triggered, this, &DiagnosticWindow::handleServiceIsAble);

    disableAction = m_serviceContexMenu->addAction(tr("&Disable"));
    connect(disableAction, &QAction::triggered, this, &DiagnosticWindow::handleServiceIsAble);

    m_remove = m_serviceContexMenu->addAction("Delete Service");
    connect(m_remove, &QAction::triggered, this, &DiagnosticWindow::removeService);

    m_clear = m_serviceContexMenu->addAction("Delete All");
    connect(m_clear, &QAction::triggered, this, &DiagnosticWindow::removeAllServices);

    m_addMenu = new UdsAddServiceMenu(this);
    m_addMenu->setTitle(tr("&Insert"));
    connect(m_addMenu, &UdsAddServiceMenu::triggered, this, [&](QAction *action){
        handleInsertServiceAction(index, action);
    });
    m_serviceContexMenu->addMenu(m_addMenu);

    m_serviceContexMenu->exec(QCursor::pos());
}

void DiagnosticWindow::updateServiceId(ServiceObject *service1)
{
    UdsServiceObject *service = static_cast<UdsServiceObject *>(service1);
    bool o =true;
    service->setRequestID(qid.toUInt(&o,16));
    service->setResponseID(pid.toUInt(&o,16));
    if (service->getType() == ServiceGroup)
        return;
    m_tplayerType = m_settingDialog->tplayerType();
    if (m_tplayerType == UDSOverCan) {
        if (service->getRequestID() != m_isotpSettings->txFcId && !service->isReqIdCustomized()) {
//            service->setRequestID(m_isotpSettings->txFcId);
            bool o =true;
            service->setRequestID(qid.toUInt(&o,16));
        }

        if (service->getResponseID() != m_isotpSettings->rxId) {
            bool o =true;
//            service->setResponseID(m_isotpSettings->rxId);
            service->setResponseID(pid.toUInt(&o,16));
        }
    } else if (m_tplayerType == UDSOverIP) {
        if (service->getRequestID() != m_doip->getTargetAddress() && !service->isReqIdCustomized()) {
            service->setRequestID(m_doip->getTargetAddress());
        }

        if (service->getResponseID() != m_doip->getSourceAddress()) {
            service->setResponseID(m_doip->getSourceAddress());
        }
    }
}


void DiagnosticWindow::handleInsertServiceAction(QModelIndex index, QAction *action)
{
    ServiceTreeItem *treeItem =  static_cast<ServiceTreeItem *>(index.internalPointer());
    if (treeItem->itemData()->getType() == ADD_NEW_SERVICE)
        return;
    int row = index.row() + 1;
    if (treeItem->itemData()->getType() == ServiceGroup) {
        row = 0;
    }
    QString text = action->text();
    ServiceData stdServiceData;
    createStdServiceData(text, stdServiceData);
    addServiceToGroup(stdServiceData, row);
}

void DiagnosticWindow::handleServiceIsAble()
{
    QAction *action = qobject_cast<QAction *>(sender());
    bool enable = false;
    if (action->text() == "&Enable") {
        enable = true;
    } else {
        enable = false;
    }
    m_curItem->itemData()->setEnabled(enable);
    m_curItem->setIsChecked(enable);
    emit m_model->dataChanged(m_curModelIndex, m_curModelIndex);
}

DiagnosticWindow::~DiagnosticWindow()
{
    delete m_settingDialog;
    delete ui;
}

void DiagnosticWindow::on_diagsession_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void DiagnosticWindow::showUdsSettingDialog()
{
    if (m_settingDialog == nullptr)
    {
        m_settingDialog = new DiagnosticSettingDialog(m_name,m_pro, m_model, nullptr);
        m_settingDialog->resize(800,1000);
        connect(m_settingDialog,&DiagnosticSettingDialog::passdata,this,&DiagnosticWindow::passdata);
//        m_settingDialog->mmname = mname;
        m_isotpSettings = m_settingDialog->getIsotpSettings();
        m_doip = m_settingDialog->getDoip();
        m_iso15765 = m_settingDialog->getIso15765();
        m_doip = m_settingDialog->getDoip();
        connect(this, &DiagnosticWindow::sigCloseDoiPConnection, m_doip, &DoIPClient::closeConnection);
        connect(m_settingDialog, &DiagnosticSettingDialog::sigTransportLayerChanged, this, &DiagnosticWindow::updateTransportLayer);
//        m_iso15765 = m_settingDialog->getIso15765();
        m_tplayer = m_settingDialog->getTpLayer();
        m_testerPresentSettings = m_settingDialog->getTesterPresentSettings();
        connect(m_settingDialog, &DiagnosticSettingDialog::reqIdAndRespIdChanged, this, &DiagnosticWindow::updateServiceInfo);
        connect(m_settingDialog, &DiagnosticSettingDialog::unloadCdd, this, &DiagnosticWindow::unloadCdd);

    }
    ui->stackedWidget->insertWidget(1,m_settingDialog);
    QHBoxLayout *layout = new QHBoxLayout;
    layout->setContentsMargins(0,0,0,0);
    ui->stackedWidget->setCurrentIndex(1);
    ui->stackedWidget->widget(1)->setLayout(layout);



//    m_settingDialog->show();
}

void DiagnosticWindow::on_rbMenuStandard_toggled(bool checked)
{
    // 0 standard uds service
    if (checked) {
        ui->udsMenuWidget->setCurrentIndex(0);
    }
}


void DiagnosticWindow::on_rbMenuCdd_toggled(bool checked)
{
    // 1 cdd uds service
    if (checked) {
        ui->udsMenuWidget->setCurrentIndex(1);
    }
}

const ServiceType udsServiceItemIndex[] = {
    ServiceGroup,
    ServiceMenu,
    DiagSessionCtrl,
    ECU_RESET,
    SecurityAccess,
    CommunicationCtrl,
    TesterPresent,
    AccessTimeParam,
    SecuredDataTransmission,
    ControlDTCSetting,
    ResponseOnEvent,
    LinkCtrl,
    ReadDataByID,
    ReadMemByAddr,
    ReadScaleDataByID,
    ReadDataByPeriodicID,
    DynamicDefDataID,
    WriteDataByID,
    WriteMemByAddr,
    ClearDiagInfo,
    ReadDTCInfo,
    InOutCtrlByID,

    RoutineCtrl,
    ReqDownload,
    ReqUpload,
    TransferData,
    ReqTransferExit,

    DelayService,
    CustomizedService,

    WriteDataByIDFuncBlock,
    SecurityAccessFunctionBlock,
    DownloadFunctionBlock
};

void DiagnosticWindow::initWidgetIndexTable()
{
    for (unsigned int i = 0; i < sizeof(udsServiceItemIndex)/sizeof(udsServiceItemIndex[0]); i++) {
        m_udsWidgetTable[udsServiceItemIndex[i]] = i;
    }
}

void DiagnosticWindow::initHexInputWidgetsValidator()
{
    //Memory Size: can only can input hex value
    QRegExp rx_hex("(0[xX])?[0-9a-fA-F\\s+]*");
    QValidator *validator_hex = new QRegExpValidator(rx_hex, this);
    ui->leReqId0x10->setValidator(validator_hex);

    ui->leResponseId0x10->setValidator(validator_hex);

    ui->cmbStartMemoryAddress0x23->setValidator(validator_hex);

    ui->leMemorySize0x23->setValidator(validator_hex);

    ui->leCustomDTCGroup0x14->setValidator(validator_hex);

    ui->leDataIdentifier0x2F->setValidator(validator_hex);

    ui->leRoutineIdentifier0x31->setValidator(validator_hex);

    ui->leMemoryAddress0xFD->setValidator(validator_hex);

    ui->leMemorySize0xFD->setValidator(validator_hex);

    ui->leDataIdentifier0x24->setValidator(validator_hex);

    //Data Size : can only input dec value
    QRegExp rx_dec("[0-9]*");
    QValidator *validator_dec = new QRegExpValidator(rx_dec, this);
    ui->leMemorySize0x23->setValidator(validator_dec);

    ui->leDelay0xFE->setValidator(validator_dec);
}


void DiagnosticWindow::on_cmbMemorySelection0x17_0x19_currentIndexChanged(int index)
{
    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setMemSelection(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbFunctionalGroupIdentifier0x42_0x19_currentIndexChanged(int index)
{
    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setFunctionalGroupIdentifier(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDTCSettingType0x85_currentIndexChanged(int index)
{
    UdsControlDTCSetting *service = static_cast<UdsControlDTCSetting *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setSubFunction(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDiagSession0x10_currentIndexChanged(int index)
{
    UdsDiagSessionCtrl *dscService = static_cast<UdsDiagSessionCtrl*>(m_curService);
    if (nullptr == dscService) {
        return;
    }

    dscService->setSessionType(index + 1);

    fillPteRawDataDisplay(dscService);
}

void DiagnosticWindow::on_cmbResetType0x11_currentIndexChanged(int index)
{
    UdsEcuReset *ecuResetService = static_cast<UdsEcuReset*>(m_curService);
    if (nullptr == ecuResetService) {
        return;
    }
    ecuResetService->setResetType(index);
    fillPteRawDataDisplay(ecuResetService);
}

void DiagnosticWindow::updateCustomizeddata(QString displayData)
{
    ui->pteRawData0xFF->setPlainText(displayData);
//    ui->pteRawDataDisplay0xFF->setPlainText(displayData);
}

void DiagnosticWindow::on_pbLaunchService0xFF_clicked()
{
    UdsCustomizedService *service = static_cast<UdsCustomizedService *>(m_curService);
    if (nullptr == service) {
        return;
    }
    QString strRawData = ui->pteRawData0xFF->toPlainText();
    strRawData = strRawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(strRawData.toLatin1());
    if (rawData.size() > 4095) {
        QMessageBox::warning(this, "TooLargeWarning", QString("Input Data Limit <= 4095, You input %1").arg(QString::number(rawData.size())));
    }
    service->setRawData(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0xFF_textChanged()
{
    UdsCustomizedService *service = static_cast<UdsCustomizedService *>(m_curService);
    if (nullptr == service) {
        return;
    }
    QString strRawData = ui->pteRawData0xFF->toPlainText();
    strRawData = strRawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(strRawData.toLatin1());
    if (rawData.size() > 4095) {
        QMessageBox::warning(this, "TooLargeWarning", QString("Input Data Limit <= 4095, You input %1").arg(QString::number(rawData.size())));
    }
    service->setRawData(rawData);
    fillPteRawDataDisplay(service);
}


void DiagnosticWindow::doipEntityRoutineActivationChanged(bool isReady)
{
//    if (m_tplayerType == UDSOverIP) {
//        if (isReady) {
//            ui->lbDoIPRoutineActtiveStatus->setText("Available");
//            ui->lbDoIPRoutineActtiveStatus->setStyleSheet("color: rgb(85, 255, 127);");
//        } else {
//            ui->lbDoIPRoutineActtiveStatus->setText("Not Available");
//            ui->lbDoIPRoutineActtiveStatus->setStyleSheet("color: rgb(255, 0, 0);");
//        }
    //    }
}

void DiagnosticWindow::addNewServiceGroup(bool toggled)
{
    addNewServiceGroupItem();
}

void DiagnosticWindow::addNewServiceGroupItem(QString groupName, quint32 interval)
{
    m_curGroupItem = m_model->addGroup(groupName+QString::number(taskNum,10), interval);
    m_currentServiceGroup = dynamic_cast<GroupServiceObject *>(m_curGroupItem->itemData());
    ui->udsServiceManageTreeView->expandAll();
    taskNum += 1;
}

void DiagnosticWindow::insertNewServiceGroupItem(QString groupName, quint32 interval)
{
    m_curGroupItem = m_model->insertGroup(groupName+QString::number(taskNum,10),m_model->rootItem()->childCount()-1, interval);
    m_currentServiceGroup = dynamic_cast<GroupServiceObject *>(m_curGroupItem->itemData());
    ui->udsServiceManageTreeView->expandAll();
    taskNum += 1;
}

void DiagnosticWindow::addNewDisplayGroupItem(QString groupName, quint32 interval)
{
    m_curGroupItem = m_model->addDisplayGroup(groupName, interval);
    m_currentServiceGroup = dynamic_cast<GroupServiceObject *>(m_curGroupItem->itemData());
    ui->udsServiceManageTreeView->expandAll();
}

void DiagnosticWindow::removeAllServices(bool toggled)
{
//    QMessageBox::StandardButton button = QMessageBox::information(this, "Notification", "Are you sure to remove all services?", QMessageBox::Yes, QMessageBox::No);
//    if (button == QMessageBox::No) {
//        return;
//    }
    QString curresult;
    if (isChinese)
    {
        curresult = AppMessageBox::warning(this,"删除服务","全部服务将删除，是否继续？",{"确定","取消"});
    }
    else
    {
        curresult = AppMessageBox::warning(this,"Delete All","Services will be deleted.Continue?",{"Yes","Cancel"});
    }
    if (curresult == "取消" || curresult == "Cancel")
    {
        return;
    }
    else
    {
        for (int i = m_curGroupItem->childItems().size() - 2; i >= 0; i--) {
            m_model->removeServiceItem(m_curGroupItem->childItems().at(i));
        }
        ui->udsServiceManageTreeView->expandAll();
    }
}

void DiagnosticWindow::removeService(bool toggled)
{
    QString curresult;
    if (isChinese)
    {
        curresult = AppMessageBox::warning(this,"删除服务","服务将删除，是否继续？",{"确定","取消"});
    }
    else
    {
        curresult = AppMessageBox::warning(this,"Delete Service","Service will be deleted.Continue?",{"Yes","Cancel"});
    }
    if (curresult == "取消" || curresult == "Cancel")
    {
        return;
    }
    else
    {
        m_model->removeServiceItem(m_curItem);
        m_curItem = nullptr;
        ui->udsServiceManageTreeView->expandAll();
    }
}

void DiagnosticWindow::updateDoIPSettings()
{
    if (m_doip) {
        QByteArray m_vin = m_doip->getVIN();
        QByteArray m_logicAddress = m_doip->getLogicAddress();
        QByteArray m_eid = m_doip->getEID();
        QByteArray m_gid = m_doip->getGID();

//        ui->lbDoIPVIN->setText(QString::fromLatin1(m_vin.data()));
//        ui->lbDoIPGID->setText(Utils::Base::formatByteArrayWithNoSpace(&m_gid));
//        ui->lbDoIPEID->setText(Utils::Base::formatByteArrayWithNoSpace(&m_eid));
//        ui->lbDoIPLogicAddress->setText(Utils::Base::formatByteArrayWithNoSpace(&m_logicAddress));
//        ui->leTxReqId->setText("0x" + QString::number(m_doip->gotTargetAddress(), 16).toUpper());
    }
}

UdsServiceObject *DiagnosticWindow::getCurrentUdsService()
{
    return static_cast<UdsServiceObject*>(m_curService);
}

void DiagnosticWindow::handleRequestTypeChanged(bool checked)
{
    UdsServiceObject *service = static_cast<UdsServiceObject*>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setPhyRequest(checked);
}

void DiagnosticWindow::on_udsServiceManageTreeView_pressed(const QModelIndex &index)
{
    // 1. get current group item
    // 2. fill widiget info
    // 2.1 fill group
    // 2.2 fill menu
    // 2.3 fill service

    m_curModelIndex = index.sibling(index.row(), 0);
    ServiceTreeItem *item = static_cast<ServiceTreeItem *>(index.internalPointer());

    if (item == nullptr) {
        return;
    }
    ServiceType type = item->itemData()->getType();
    if (type == ServiceGroup) {
        if(item->childCount()==0) return;
        setGroupControlEnabled(true);
        m_curGroupItem = item;
        m_currentServiceGroup = dynamic_cast<GroupServiceObject *>(m_curGroupItem->itemData());
    } else {
        m_curGroupItem = item->parentItem();
        m_currentServiceGroup = dynamic_cast<GroupServiceObject *>(m_curGroupItem->itemData());
    }
    m_model->updateCurrentGroupItem(m_curGroupItem);

    // 2. fill widget
    int idx = m_udsWidgetTable[type];
    if (type == ADD_NEW_SERVICE) {
        idx = m_udsWidgetTable[ServiceMenu];
    }
    ui->udsServiceSubWidget->setCurrentIndex(idx);

    // group or service
    if (type != ADD_NEW_SERVICE){
        m_curService = item->itemData();
        m_curItem = item;
        fillServiceData(m_curService);
    }
    return;
}

bool DiagnosticWindow::isPreDefinedGrouptOfDtc(const QByteArray &groupOfDtc)
{
    if (groupOfDtc.size() != 3) {
        return false;
    }
    quint8 byteVal = groupOfDtc.at(0);
    if (byteVal != 0xff && byteVal != 0x0) {
        return false;
    }
    for (int i = 1; i < groupOfDtc.size(); i++) {
        if (quint8(groupOfDtc.at(i)) == byteVal) {
            continue;
        } else {
            return false;
        }
    }

    return true;
}

void DiagnosticWindow::on_pb_AddDataIdentifier_RDByIdentifier_clicked()
{
    QList<QStandardItem *> standardItem;

    QStandardItem *index = new QStandardItem("");
    QStandardItem *id = new QStandardItem("");
    QStandardItem *value = new QStandardItem("");

    index->setEditable(false);
    index->setTextAlignment(Qt::AlignCenter);
    id->setTextAlignment(Qt::AlignCenter);
    value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    value->setEditable(false);

    standardItem.append(index);
    standardItem.append(id);
    standardItem.append(value);

    //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
    m_readDIDModel->insertRow(m_readDIDModel->rowCount(), standardItem);

    updateReadDIDTableblViewIndex();
}

void DiagnosticWindow::updateReadDIDTableblViewIndex()
{
    int rowCount = m_readDIDModel->rowCount();
    int index = 0;
    while (index < rowCount) {
        QStandardItem *item = m_readDIDModel->item(index, 0);
        item->setText(QString::number(index));
        index++;
    }
}

void DiagnosticWindow::on_pb_DeleteIdentifier_clicked()
{
    int curRow = ui->tblViewDataIdentifierList0x22->currentIndex().row();
    if (curRow != -1) {
        //this function will not call dataChanged, so call the m_readDIDModel dataChanged slot
        m_readDIDModel->removeRow(curRow);
    }
    handleReadDataIdentifierModelDataChanged();
    updateReadDIDTableblViewIndex();
}

void DiagnosticWindow::on_leDelay0xFE_editingFinished()
{
    if (nullptr == m_curService)
        return;
    UdsDelayService *service = qobject_cast<UdsDelayService *>(m_curService);

    bool ok = false;
    quint32 ms = ui->leDelay0xFE->text().toUInt(&ok, 10);
    if (ok) {
        service->setDelayMs(ms);
    }
}

void DiagnosticWindow::on_cmbAccessType0x27_currentIndexChanged(int index)
{
    UdsSecurityAccess *service = static_cast<UdsSecurityAccess *>(m_curService);
    if (service == nullptr) {
        return;
    }

    service->setAccessType(index);

    fillServiceData(service);
}

void DiagnosticWindow::on_cmbControlType0x28_currentIndexChanged(int index)
{

    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setControlType(index);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cbNormalComm0x28_toggled(bool checked)
{
    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setEnableNormalCommunication(checked);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cbNetworkManagement0x28_toggled(bool checked)
{
    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setEnableNetworkManagement(checked);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_rbAllNetworks0x28_toggled(bool checked)
{
    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    if (checked) {
        service->setNetWorkType(0);
    }
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_rbSpecificNetwork0x28_toggled(bool checked)
{
    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    if (checked) {
        quint8 index = ui->cbSpecificNetwork0x28->currentIndex() + 1;
        service->setNetWorkType(index);
    }
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cbSpecificNetwork0x28_currentIndexChanged(int index)
{
    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setNetWorkType(index + 1);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_rbThisNetwork0x28_toggled(bool checked)
{
    UdsCommunicationCtrl *service = static_cast<UdsCommunicationCtrl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    if (checked) {
        service->setNetWorkType(0xF);
    }

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leSeedAndKey0x27_editingFinished()
{
    if (ui->cmbAccessType0x27->currentIndex() == 0) {
        return;
    }
    QString text = ui->leSeedAndKey0x27->text();
//    if (text.isEmpty()) {
//        return;
//    }
    //convert keyText to QByteArray, set to the SecurityAccess service
    UdsSecurityAccess *service = static_cast<UdsSecurityAccess *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QByteArray data = Utils::Base::hexString2ByteArray(text);
    if (ui->cmbAccessType0x27->currentIndex() % 2 == 0) {
        service->setKeyData(data);
    } else {
        service->setDataRecord(data);
    }


    fillPteRawDataDisplay(service);
}

//Memory Size QByteArray
void DiagnosticWindow::on_leMemorySize0x23_editingFinished()
{
    UdsReadMemoryByAddress *service = static_cast<UdsReadMemoryByAddress *>(m_curService);
    if (service == nullptr) {
        return;
    }

    QByteArray baMemSize = Utils::Base::hexString2ByteArray(ui->leMemorySize0x23->text());
    service->setMemorySize(baMemSize);
    fillPteRawDataDisplay(service);
}

//Memory Addr Length
void DiagnosticWindow::on_cmbMemoryAddrLength0x23_currentIndexChanged(int index)
{
    UdsReadMemoryByAddress *service = static_cast<UdsReadMemoryByAddress *>(m_curService);
    if (service == nullptr) {
        return;
    }
    quint8 memAddrLength = ui->cmbMemoryAddrLength0x23->currentIndex() + 1;
    service->setMemoryAddressLength(memAddrLength);
    fillPteRawDataDisplay(service);
}

//Memory size length
void DiagnosticWindow::on_cmbMemorySizeLength0x23_currentIndexChanged(int index)
{
    UdsReadMemoryByAddress *service = static_cast<UdsReadMemoryByAddress *>(m_curService);
    if (service == nullptr) {
        return;
    }
    //set memory size length
    quint8 memSizeLength = index + 1;

    service->setMemorySizeLen(memSizeLength);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbStartMemoryAddress0x23_currentTextChanged(const QString &arg1)
{
    //1. add the value to combobox if the box doesn't contain it
    //2. set service start address to this address
    UdsReadMemoryByAddress *service = static_cast<UdsReadMemoryByAddress *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QByteArray baMemAddr = Utils::Base::hexString2ByteArray(arg1);
    service->setMemoryAddress(baMemAddr);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leDataIdentifier0x24_editingFinished()
{
    UdsReadScalingDataByIdentifier *service = static_cast<UdsReadScalingDataByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString strDid = ui->leDataIdentifier0x24->text();
    if (strDid.isEmpty()) {
        return;
    }
    QByteArray baDid = Utils::Base::hexString2ByteArray(strDid);
    service->setDataIdentifier(baDid);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbTransmissionMode0x2A_currentIndexChanged(int index)
{
    UdsReadDataByPeriodicIdentifier *service = static_cast<UdsReadDataByPeriodicIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setTransmissionMode(index + 1);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pbAddPeriodicIdentifier0x2A_clicked()
{
    int curRow = ui->tblPeriodicIdentifier0x2A->currentRow();
    if (curRow == -1) {
        ui->tblPeriodicIdentifier0x2A->insertRow(0);
    } else {
        ui->tblPeriodicIdentifier0x2A->insertRow(curRow + 1);
    }
    updatePeriodicIdentifierTableWidgetIndexColumn();
}

void DiagnosticWindow::on_pbDelPeriodicIdentifier0x2A_clicked()
{
    int curRow = ui->tblPeriodicIdentifier0x2A->currentRow();
    if (curRow != -1) {
        ui->tblPeriodicIdentifier0x2A->removeRow(curRow);
    }
    on_tblPeriodicIdentifier0x2A_cellChanged(0, 0);
    updatePeriodicIdentifierTableWidgetIndexColumn();
}

void DiagnosticWindow::updatePeriodicIdentifierTableWidgetIndexColumn()
{
    for (int i = 0; i < ui->tblPeriodicIdentifier0x2A->rowCount(); i++) {
        QTableWidgetItem *itemIndex = ui->tblPeriodicIdentifier0x2A->item(i, 0);
        if (nullptr == itemIndex) {
            itemIndex = new QTableWidgetItem();
        }
        itemIndex->setText(QString::number(i));
        itemIndex->setTextAlignment(Qt::AlignCenter);
        itemIndex->setFlags(itemIndex->flags() & ~Qt::ItemIsEditable);
        ui->tblPeriodicIdentifier0x2A->setItem(i, 0, itemIndex);
    }
}

void DiagnosticWindow::on_tblPeriodicIdentifier0x2A_cellChanged(int row, int column)
{
    UdsReadDataByPeriodicIdentifier *service = dynamic_cast<UdsReadDataByPeriodicIdentifier *>(m_curService);
    if (nullptr == service) {
        return;
    }
    QByteArray periodIdentifier;
    for (int row = 0; row < ui->tblPeriodicIdentifier0x2A->rowCount(); row++) {
        QTableWidgetItem *item = ui->tblPeriodicIdentifier0x2A->item(row, 1);
        if (nullptr == item) {
            continue;
        }
        QString itemStr = item->text();

        bool ok = false;
        quint8 id = itemStr.toUShort(&ok, 16);
        if (!ok) {
            continue;
        }
        periodIdentifier.append(id);
    }

    service->setPeriodicDataIdentifiers(periodIdentifier);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leDataIdentifier0x2E_editingFinished()
{
    UdsWriteDataByIdentifier *service = static_cast<UdsWriteDataByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    bool ok = false;
    quint16 did = ui->leDataIdentifier0x2E->text().toUShort(&ok, 16);
    if (!ok) {
        return;
    }
    service->setDataIdentifier(did);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leDataRecord0x2E_editingFinished()
{
    UdsWriteDataByIdentifier *service = static_cast<UdsWriteDataByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString strDataRecord = ui->leDataRecord0x2E->text();
    QByteArray baDataRecord = Utils::Base::hexString2ByteArray(strDataRecord);
    service->setDataRecord(baDataRecord);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbPreDefinedClearType0x14_currentIndexChanged(int index)
{
    UdsClearDiagnosticInformation *service = static_cast<UdsClearDiagnosticInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QByteArray rawData;
    quint8 val = 0;
    if (index == 0) {
        val = 0;
    } else {
        val = 0xff;
    }
    rawData.append(val);
    rawData.append(val);
    rawData.append(val);
    service->setGroupOfDTC(rawData);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leCustomDTCGroup0x14_editingFinished()
{
    UdsClearDiagnosticInformation *service = static_cast<UdsClearDiagnosticInformation *>(m_curService);
    if (nullptr == service) {
        return;
    }

    QString str = ui->leCustomDTCGroup0x14->text();
    if (str.isEmpty()) {
        return;
    }
    QByteArray baCustomDTCGroup = Utils::Base::hexString2ByteArray(str);
    service->setGroupOfDTC(baCustomDTCGroup);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_rbPreDefinedClear0x14_toggled(bool checked)
{
    UdsClearDiagnosticInformation *service = static_cast<UdsClearDiagnosticInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setIsPreDefinedClear(checked);

    if (checked) {
        int index = ui->cmbPreDefinedClearType0x14->currentIndex();
        on_cmbPreDefinedClearType0x14_currentIndexChanged(index);
    }

}

void DiagnosticWindow::on_pteRawData0x34_textChanged()
{
    UdsRequestDownload *service = static_cast<UdsRequestDownload *>(m_curService);
    if (service == nullptr) {
        return;
    }

    QString str_rawData = ui->pteRawData0x34->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    if (str_rawData.size() % 2 != 0) {
        str_rawData += '0';
    }
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());
    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x35_textChanged()
{
    UdsRequestUpload *service = static_cast<UdsRequestUpload *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x35:" << ui->pteRawData0x35->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x35->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x36_textChanged()
{
    UdsTransferData *service = static_cast<UdsTransferData *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x36:" << ui->pteRawData0x36->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x36->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    if (str_rawData.size() % 2 != 0) {
        str_rawData += '0';
    }
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x37_textChanged()
{
    UdsReqTransferExit *service = static_cast<UdsReqTransferExit *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x37:" << ui->pteRawData0x37->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x37->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x3D_textChanged()
{
    //UdsWriteMemoryByAddress
    UdsWriteMemoryByAddress *service = static_cast<UdsWriteMemoryByAddress *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x3D:" << ui->pteRawData0x3D->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x3D->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x83_textChanged()
{
    //UdsAccessTimingParameter
    UdsAccessTimingParameter *service = dynamic_cast<UdsAccessTimingParameter *>(m_curService);
    if (nullptr == service) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x83:" << ui->pteRawData0x83->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x83->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());
    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x84_textChanged()
{
    //UdsSecuredDataTransmission
    UdsSecuredDataTransmission *service = static_cast<UdsSecuredDataTransmission *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x84:" << ui->pteRawData0x84->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x84->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());
    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x86_textChanged()
{
    //UdsResponseOnEvent
    UdsResponseOnEvent *service = static_cast<UdsResponseOnEvent *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x86:" << ui->pteRawData0x86->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x86->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x87_textChanged()
{
    //UdsResponseOnEvent
    UdsLinkControl *service = static_cast<UdsLinkControl *>(m_curService);
    if (service == nullptr) {
        return;
    }
#ifdef F_NO_DEBUG
    qDebug() << "pteRawData0x87:" << ui->pteRawData0x87->toPlainText();
#endif
    QString str_rawData = ui->pteRawData0x87->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRequestBytes(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbSubFunction0x3E_currentIndexChanged(int index)
{
    //UdsAccessTimingParameter
    UdsTesterPresent *service = static_cast<UdsTesterPresent *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setSubFunction(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leRoutineIdentifier0x31_editingFinished()
{
    UdsRoutineControl *service = static_cast<UdsRoutineControl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString strRoutineIdentifier = ui->leRoutineIdentifier0x31->text();
    if (strRoutineIdentifier.startsWith("0x") || strRoutineIdentifier.startsWith("0X")) {
        strRoutineIdentifier = strRoutineIdentifier.mid(2);
    }
    bool ok = false;
    quint32 id = 0;
    id = strRoutineIdentifier.toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    service->setRoutineIdentifier(id);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbRoutineControlType0x31_currentIndexChanged(int index)
{
    UdsRoutineControl *service = static_cast<UdsRoutineControl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setSubFunction(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteRawData0x31_textChanged()
{
    UdsRoutineControl *service = static_cast<UdsRoutineControl *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString str_rawData = ui->pteRawData0x31->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setRoutineControlOptionRecord(rawData);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_ckDataIdentifier0x2F_toggled(bool checked)
{
    UdsInputOutputControlByIdentifier *service = static_cast<UdsInputOutputControlByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }

    ui->labelIoControlParameter0x2F->setVisible(checked);
    ui->cmbIoControlParameter0x2F->setVisible(checked);
    ui->ckControlMaskBits0x2F->setEnabled(checked);

    if (ui->cmbIoControlParameter0x2F->currentIndex() == 3) {
        ui->labelControlState0x2F->setVisible(checked);
        ui->pteControlState0x2F->setVisible(checked);
    }

    ui->labelControlEnableMask0x2F->setVisible(checked && ui->ckControlMaskBits0x2F->isChecked());
    ui->pteControlEnableMask0x2F->setVisible(checked && ui->ckControlMaskBits0x2F->isChecked());

    service->setIoControlParameter(checked);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbIoControlParameter0x2F_currentIndexChanged(int index)
{
    ui->labelControlState0x2F->setVisible(index == 3);
    ui->pteControlState0x2F->setVisible(index == 3);
    UdsInputOutputControlByIdentifier *service = static_cast<UdsInputOutputControlByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setControlOptionRecord(index);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_leDataIdentifier0x2F_editingFinished()
{
    UdsInputOutputControlByIdentifier *service = static_cast<UdsInputOutputControlByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString strRoutineIdentifier = ui->leDataIdentifier0x2F->text();
    bool ok = false;
    quint32 id = 0;
    id = strRoutineIdentifier.toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    service->setDataIdentifier(id);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteControlState0x2F_textChanged()
{
    UdsInputOutputControlByIdentifier *service = static_cast<UdsInputOutputControlByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString str_rawData = ui->pteControlState0x2F->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());
    service->setControlState(rawData);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_ckControlMaskBits0x2F_toggled(bool checked)
{
    ui->labelControlEnableMask0x2F->setVisible(checked);
    ui->pteControlEnableMask0x2F->setVisible(checked);

    UdsInputOutputControlByIdentifier *service = static_cast<UdsInputOutputControlByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setAddControlMask(checked);
}

void DiagnosticWindow::on_pteControlEnableMask0x2F_textChanged()
{
    UdsInputOutputControlByIdentifier *service = static_cast<UdsInputOutputControlByIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString str_rawData = ui->pteControlEnableMask0x2F->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setControlEnableMask(rawData);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDefineByIdentifier0x2C_currentIndexChanged(int index)
{
    UdsDynamicallyDefineDataIdentifier *service = static_cast<UdsDynamicallyDefineDataIdentifier *>(m_curService);
    if (nullptr == service) {
        return;
    }
    UdsDynamicallyDefineDataIdentifier::DEFINITION_TYPE type = static_cast<UdsDynamicallyDefineDataIdentifier::DEFINITION_TYPE>(index + 1);

    switch(type) {
    case UdsDynamicallyDefineDataIdentifier::defineByIdentifier:
    case UdsDynamicallyDefineDataIdentifier::defineByMemoryAddress:
        ui->lbDataRecords0x2C->setVisible(true);
        ui->pteDataRecords0x2C->setVisible(true);
        break;
    case UdsDynamicallyDefineDataIdentifier::clearDynamicallyDefinedDataIdentifier:
        ui->lbDataRecords0x2C->setVisible(false);
        ui->pteDataRecords0x2C->setVisible(false);
        break;
    default:
        break;
    }
    service->setDefinitionType(type);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDidNumberUpper0x2C_currentIndexChanged(int index)
{
    UdsDynamicallyDefineDataIdentifier *service = static_cast<UdsDynamicallyDefineDataIdentifier *>(m_curService);
    if (nullptr == service) {
        return;
    }
    quint16 dataIdentifier = 0;
    if (index == 0) {
        dataIdentifier |= (0xF2 << 8);
    } else if(index == 1) {
        dataIdentifier |= (0xF3 << 8);
    }
    quint8 lowByte = ui->cmbDidNumberLower0x2C->currentIndex();
    dataIdentifier |= lowByte;
    service->setDynamicallyDefinedDataIdentifier(dataIdentifier);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDidNumberLower0x2C_currentIndexChanged(int index)
{
    UdsDynamicallyDefineDataIdentifier *service = static_cast<UdsDynamicallyDefineDataIdentifier *>(m_curService);
    if (nullptr == service) {
        return;
    }
    quint16 dataIdentifier = 0;
    if (ui->cmbDidNumberUpper0x2C->currentIndex() == 0) {
        dataIdentifier = (0xF2 << 8);
    } else if(ui->cmbDidNumberUpper0x2C->currentIndex() == 1) {
        dataIdentifier = (0xF3 << 8);
    }
    dataIdentifier |= index;
    service->setDynamicallyDefinedDataIdentifier(dataIdentifier);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_pteDataRecords0x2C_textChanged()
{
    //1. add the value to combobox if the box doesn't contain it
    //2. set service start address to this address
    UdsDynamicallyDefineDataIdentifier *service = static_cast<UdsDynamicallyDefineDataIdentifier *>(m_curService);
    if (service == nullptr) {
        return;
    }
    QString str_rawData = ui->pteDataRecords0x2C->toPlainText();
    str_rawData = str_rawData.simplified().replace(" ", "");
    QByteArray rawData = QByteArray::fromHex(str_rawData.toLatin1());

    service->setDataRecords(rawData);

    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbSubFunction0x19_currentIndexChanged(int index)
{
    int stkWidgetIndex = 0;
    UdsReadDTCInformation::SUB_FUNCTION_TYPE type = static_cast<UdsReadDTCInformation::SUB_FUNCTION_TYPE>(index);
    switch (type) {
    case UdsReadDTCInformation::reportDTCReserved:
    case UdsReadDTCInformation::reportSupportedDTC:
    case UdsReadDTCInformation::reportFirstTestFailedDTC:
    case UdsReadDTCInformation::reportFirstConfirmedDTC:
    case UdsReadDTCInformation::reportMostRecentTestFailedDTC:
    case UdsReadDTCInformation::reportMostRecentConfirmedDTC:
    case UdsReadDTCInformation::reportDTCFaultDetectionCounter:
    case UdsReadDTCInformation::reportDTCWithPermanentStatus:
        stkWidgetIndex = 0;
        break;
    case UdsReadDTCInformation::reportDTCExtDataRecordByRecordNumber:
        stkWidgetIndex = 2;
        break;
    case UdsReadDTCInformation::reportNumberOfDTCByStatusMask:
    case UdsReadDTCInformation::reportDTCByStatusMask:
    case UdsReadDTCInformation::reportMirrorMemoryDTCByStatusMask:
    case UdsReadDTCInformation::reportNumberOfMirrorMemoryDTCByStatusMask:
    case UdsReadDTCInformation::reportNumberOfEmissionsOBDDTCByStatusMask:
    case UdsReadDTCInformation::reportEmissionsOBDDTCByStatusMask:
        stkWidgetIndex = 17;
        break;
    case UdsReadDTCInformation::reportDTCStoredDataByRecordNumber:
        stkWidgetIndex = 4;
        break;
    case UdsReadDTCInformation::reportDTCSnapshotIdentification:
        stkWidgetIndex = 0;
        break;
    case UdsReadDTCInformation::reportDTCSnapshotRecordByDTCNumber:
        stkWidgetIndex = 3;
        break;
    case UdsReadDTCInformation::reportDTCExtDataRecordByDTCNumber:
    case UdsReadDTCInformation::reportMirrorMemoryDTCExtDataRecordByDTCNumber:
        stkWidgetIndex = 16;
        break;
    case UdsReadDTCInformation::reportNumberOfDTCBySeverityMaskRecord:
    case UdsReadDTCInformation::reportDTCBySeverityMaskRecord:
        stkWidgetIndex = 8;
        break;
    case UdsReadDTCInformation::reportSeverityInformationOfDTC:
        stkWidgetIndex = 9;
        break;
    case UdsReadDTCInformation::reportUserDefMemoryDTCSnapshotRecordByDTCNumber:
        stkWidgetIndex = 6;
        break;
    case UdsReadDTCInformation::reportUserDefMemoryDTCExtDataRecordByDTCNumber:
        stkWidgetIndex = 7;
        break;
    case UdsReadDTCInformation::reportWWHOBDDTCByMaskRecord:
        stkWidgetIndex = 10;
        break;
    case UdsReadDTCInformation::reportWWHOBDDTCWithPermanentStatus:
        stkWidgetIndex = 11;
        break;
    case UdsReadDTCInformation::reportUserDefMemoryDTCByStatusMask:
        stkWidgetIndex = 5;
        break;
    default:
        stkWidgetIndex = 0;
    }
    ui->stkWidgetReadDTC->blockSignals(true);
    ui->stkWidgetReadDTC->setCurrentIndex(stkWidgetIndex);
    ui->stkWidgetReadDTC->blockSignals(false);

    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setSubFunction(type);
    //fillServiceData(service);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDTCStatusMask0x19_currentIndexChanged(int index)
{
    ui->cbDTCStatusMaskBit0->setChecked(index & (1 << 0));
    ui->cbDTCStatusMaskBit1->setChecked(index & (1 << 1));
    ui->cbDTCStatusMaskBit2->setChecked(index & (1 << 2));
    ui->cbDTCStatusMaskBit3->setChecked(index & (1 << 3));
    ui->cbDTCStatusMaskBit4->setChecked(index & (1 << 4));
    ui->cbDTCStatusMaskBit5->setChecked(index & (1 << 5));
    ui->cbDTCStatusMaskBit6->setChecked(index & (1 << 6));
    ui->cbDTCStatusMaskBit7->setChecked(index & (1 << 7));

    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setDtcStatusMask(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDTCSnapShotRecord0x19_currentIndexChanged(int index)
{
    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setSnapshotRecordNumber(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDTCStoredDataRecordNumber0x19_currentIndexChanged(int index)
{
    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setStoredDataRecordNumber(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDTCBytesHighExtDataRecord0x19_currentIndexChanged(int index)
{
    handleReadDTCInformationDTCBytesExtDataRecordChanged();
}

void DiagnosticWindow::on_cmbDTCExtendedDataRecord0x19_currentIndexChanged(int index)
{
    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setExtDataRecord(index);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::on_cmbDTCBytesLowExtDataRecord0x19_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    handleReadDTCInformationDTCBytesExtDataRecordChanged();
}

void DiagnosticWindow::on_cmbDTCBytesMediumExtDataRecord0x19_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    handleReadDTCInformationDTCBytesExtDataRecordChanged();
}

void DiagnosticWindow::on_cmbDTCSeverityMask0x19_currentIndexChanged(int index)
{
    ui->cbDTCSeverityMaskBit0->setChecked((index >> 0) & 0x01);
    ui->cbDTCSeverityMaskBit1->setChecked((index >> 1) & 0x01);
    ui->cbDTCSeverityMaskBit2->setChecked((index >> 2) & 0x01);
    ui->cbDTCSeverityMaskBit3->setChecked((index >> 3) & 0x01);
    ui->cbDTCSeverityMaskBit4->setChecked((index >> 4) & 0x01);
    ui->cbDTCSeverityMaskBit5->setChecked((index >> 5) & 0x01);
    ui->cbDTCSeverityMaskBit6->setChecked((index >> 6) & 0x01);
    ui->cbDTCSeverityMaskBit7->setChecked((index >> 7) & 0x01);

    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setDtcSeverityMask(index);

    fillPteRawDataDisplay(service);
}

bool DiagnosticWindow::isValidInput(quint32 low, quint32 up, quint32 input, int decimal)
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

void DiagnosticWindow::on_pbLoadDIDFromCsv_clicked()
{
    QList<DIDInfo> list;
    DIDInfo didElement;
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"));
    if (fileName.isEmpty()) {
#if F_NO_DEBUG
        qDebug() << "load file failed";
#endif
        return;
    } else {
        QFile file(fileName);
        if (!file.open(QFile::ReadOnly | QFile::Text)) {
#if F_NO_DEBUG
            qDebug() << "open file failed!";
#endif
            return;
        } else {
            QTextStream in(&file);
            while (!in.atEnd()) {
                QString line = in.readLine();
                quint16 did;
                QString strId;
                bool ok = false;
                if (line.contains('\"')) {
                    QStringList lineList = line.split(("\",\""));
                    strId = lineList.at(0).mid(1);
                    did = strId.toUInt(&ok, 16);
                } else {
                    QStringList lineList = line.split((","));
                    strId = lineList.at(0);
                    did = strId.toUInt(&ok, 16);
                }
                if (!ok) {
                    continue;
                }
                didElement.did = did;
                list.append(didElement);
            }
        }
        file.close();
    }
    UdsReadDataByIdentifier *service = static_cast<UdsReadDataByIdentifier *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setDataIdentifiers(list);
    fillServiceData(service);
}

void DiagnosticWindow::handleReadDataIdentifierModelDataChanged()
{
    UdsReadDataByIdentifier *service = static_cast<UdsReadDataByIdentifier *>(m_curService);
    if (nullptr == service) {
        return;
    }
    QList<DIDInfo> list;
    DIDInfo didElement;
    for (int row = 0; row < m_readDIDModel->rowCount(); row++) {
        QStandardItem *itemId = m_readDIDModel->item(row, 1);
        if (nullptr == itemId) {
            return;
        }
        QString idStr = itemId->text();

        bool ok = false;
        quint16 id = idStr.toUShort(&ok, 16);
        if (!ok) {
            continue;
        }

        QString str = "0x" + QString("%1").arg(id, 4, 16, QLatin1Char('0')).toUpper();
        itemId->setText(str);

        didElement.did = id;
        list.append(didElement);
    }

    service->setDataIdentifiers(list);
    fillPteRawDataDisplay(service);
}

// fill the DIDs in list to m_readDIDModel and update the tableView
void DiagnosticWindow::updateReadDIDModelData(const QList<DIDInfo> &list)
{
    for (int i = 0; i < list.size(); i++) {
        QList<QStandardItem*> standardItemList;

        QStandardItem *index = new QStandardItem(QString::number(i));
        index->setTextAlignment(Qt::AlignCenter);
        index->setEditable(false);

        QString did = "0x" + QString("%1").arg(list.at(i).did, 4, 16, QLatin1Char('0')).toUpper();
        QStandardItem *id = new QStandardItem(did);
        id->setTextAlignment(Qt::AlignCenter);

        QByteArray valueBa = Utils::Base::hexString2ByteArray(list.at(i).value);
        QStandardItem *value = new QStandardItem(Utils::Base::formatByteArray(&valueBa));
        value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        value->setEditable(false);

        standardItemList.append(index);
        standardItemList.append(id);
        standardItemList.append(value);

        m_readDIDModel->insertRow(m_readDIDModel->rowCount(), standardItemList);
    }
}

void DiagnosticWindow::initCanConnection()
{
//    ProjectManager *m_p = ProjectManager::instance();
    ConnObject &conobject= AppSingleton<ConnObject>::instance();
    m_devIsConnected = conobject.m_devConnected;
    connect(&conobject, &ConnObject::devConnectStateChanged, this, [&](bool isConnected){
        m_devIsConnected = isConnected;
    });


    if (m_tplayerType == UDSTPType::UDSOverCan) {

        class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tplayer);
        if (setting != nullptr) {
            connect(m_pro, &IProject::devConfigIsotpUpdated, this, [&](){
                class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tplayer);
                // We should update settings whenever device isotp settings has been updated
                if (setting != nullptr) {
                    setting->setSettings(*m_isotpSettings, true);
                }
            });
            connect(&conobject, &ConnObject::devConnectStateChanged, this, [&](bool isConnected){
//            connect(m_pro, &IProject::devConnectStateChanged, this, [&](bool isConnected){
                if (!isConnected) {
                    // clean the isotp config when device is disconnected
                    class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tplayer);
                    if (setting != nullptr) {
                        ISO15765Settings s;
                        setting->setSettings(s);
                    }
                }
                m_devIsConnected = isConnected;
            });
        }
//        m_devIsConnected = m_pro->getHwReady();
    }
}

bool DiagnosticWindow::messageBoxInfoDevIsConnected()
{
    if (!m_devIsConnected) {
        QString name;
        QString info;
        if (isChinese)
        {
            name = "连接错误";
            info = "请检查设备连接！";
        }
        else
        {
            name = "Connection Error";
            info = "Connection with device is lost, please check the connection!";
        }
        AppMessageBox::warning(this,name,info,{"确定"});

        return false;
    }
    return true;
}
void DiagnosticWindow::on_pbExportToCsv0x22_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"), QDir::currentPath(), tr("Files (*.csv)"));
    if (fileName.isEmpty()) {
        return;
    }

    QtCSV::StringData strData;
    QStringList strHeader;
    strHeader << "DID" << "Value";
    strData.addRow(strHeader);

    collectDataToStrData(strData);
    QtCSV::Notifier notifier;
    notifier.setMaxCount(50);

    //connect(&notifier, &QtCSV::Notifier::progressUpdated, this, &DiagnosticWindow::sigCurrentWriteProgress);
    if (QtCSV::Writer::write(fileName, strData, notifier) > 0) {
        QMessageBox::information(this, tr("Output Finished!"), tr("output:%1").arg(fileName));
    } else {
        QMessageBox::information(this, tr("Output Failed!"), QString("output:%1 Failed!").arg(fileName));
    }
}

void DiagnosticWindow::collectDataToStrData(QtCSV::StringData &strData)
{
    QString id;
    QString value;
    QStringList row;
    for (int i = 0; i < m_readDIDModel->rowCount(); i++) {
        row.clear();
        id = m_readDIDModel->item(i, 1)->text();
        value = m_readDIDModel->item(i, 2)->text();
        row << id << value;
        strData.addRow(row);
    }
}

void DiagnosticWindow::updateWriteDataByIdentifiersFuncBlockTableView()
{
    UdsWriteDIDsFunctionBlock *service = dynamic_cast<UdsWriteDIDsFunctionBlock*>(m_curService);
    if (nullptr == service) {
        return;
    }
    m_writeDIDFBModel->removeRows(0, m_writeDIDFBModel->rowCount());
    QList<DIDData> didlist = service->didList();
    for (int i = 0; i < didlist.size(); i++) {
        QList<QStandardItem*> list;

        QStandardItem *index = new QStandardItem(QString::number(i));
        index->setTextAlignment(Qt::AlignCenter);
        index->setEditable(false);

        QString str = "0x" + QString("%1").arg(didlist.at(i).id, 4, 16, QLatin1Char('0')).toUpper();
        QStandardItem *id = new QStandardItem(str);
        id->setTextAlignment(Qt::AlignCenter);

        QByteArray ba = didlist.at(i).data;
        QStandardItem *data = new QStandardItem(Utils::Base::formatByteArray(&ba));
        data->setTextAlignment(Qt::AlignCenter);

        list.append(index);
        list.append(id);
        list.append(data);
        m_writeDIDFBModel->insertRow(i, list);
    }

}

void DiagnosticWindow::on_pbReadDIDDeleteAll_clicked()
{
    m_readDIDModel->removeRows(0, m_readDIDModel->rowCount());
    handleReadDataIdentifierModelDataChanged();
}

void DiagnosticWindow::on_pbAddDataIdentifier0xFB_clicked()
{
    QList<QStandardItem*> list;
    QStandardItem *index = new QStandardItem();
    QStandardItem *did = new QStandardItem();
    QStandardItem *data = new QStandardItem();

    list.append(index);
    list.append(did);
    list.append(data);

    m_writeDIDFBModel->insertRow(m_writeDIDFBModel->rowCount(), list);
    updateWriteDataByIdentifiersFuncBlockTableViewIndex();
}

void DiagnosticWindow::on_pbDeleteIdentifier0xFB_clicked()
{
    int row = ui->tblViewDataIdentifierList0xFB->currentIndex().row();
    if (row == -1) {
        return;
    }
    m_writeDIDFBModel->removeRow(row);

    UdsWriteDIDsFunctionBlock *service = dynamic_cast<UdsWriteDIDsFunctionBlock*>(m_curService);
    if (nullptr == service) {
        qDebug() << "m_curService cast to WriteDidFunctionBlock failed!4";
        return;
    }

    service->removeDidAt(row);
    updateWriteDataByIdentifiersFuncBlockTableView();
}

void DiagnosticWindow::on_pbDeleteAllIdentifiers0xFB_clicked()
{
    //delete all dids in the model
    int rowCount = m_writeDIDFBModel->rowCount();
    if (rowCount > 0) {
        m_writeDIDFBModel->removeRows(0, rowCount);
    }

    UdsWriteDIDsFunctionBlock *service = dynamic_cast<UdsWriteDIDsFunctionBlock*>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->clearDidList();
}

void DiagnosticWindow::on_pbLoadDIDFromCsv0xFB_clicked()
{
    //delete exists dids in the model, and load dids to the model
    UdsWriteDIDsFunctionBlock *service = dynamic_cast<UdsWriteDIDsFunctionBlock*>(m_curService);
    if (nullptr == service) {
        return;
    }

    QList<DIDData> list;
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), QCoreApplication::applicationDirPath(), tr("CSV Files(*.csv)"));
    if (fileName.isEmpty()) {
#if F_NO_DEBUG
        qDebug() << "load file failed";
#endif
        return;
    } else {
        QFile file(fileName);
        if (!file.open(QFile::ReadOnly | QFile::Text)) {
#if F_NO_DEBUG
            qDebug() << "open file failed!";
#endif
            return;
        } else {
            QTextStream in(&file);
            while (!in.atEnd()) {
                DIDData cell;
                QString line = in.readLine();
                QString strId;
                QString strData;
                 bool ok = false;
                if (line.contains('\"')) {
                    QStringList lineList = line.split("\",\"");
                    strId = lineList.at(0).mid(1);
                    strData = lineList.at(1);
                    strData.remove('\"');
                } else {
                    QStringList lineList = line.split(",");
                    strId = lineList.at(0);
                    strData = lineList.at(1);
                }
                quint16 did = strId.toUInt(&ok, 16);
                if (!ok) {
                    continue;
                }
                QByteArray data = Utils::Base::hexString2ByteArray(strData);
                cell.id = did;
                cell.data = data;
                list.append(cell);
            }
        }
        file.close();
    }
    service->setDidList(list);
    updateWriteDataByIdentifiersFuncBlockTableView();
}

void DiagnosticWindow::updateWriteDataByIdentifiersFuncBlockModel()
{
    //get data from model
    QList<DIDData> list;
    for (int i = 0; i < m_writeDIDFBModel->rowCount(); i++) {
        QStandardItem *itemId = m_writeDIDFBModel->item(i, 1);
        if (nullptr == itemId) {
            continue;
        }
        itemId->setTextAlignment(Qt::AlignCenter);
        QString str = "0x" + QString("%1").arg(itemId->text().toUShort(nullptr, 16), 4, 16, QLatin1Char('0')).toUpper();
        itemId->setText(str);
        QStandardItem *itemData = m_writeDIDFBModel->item(i, 2);
        if (nullptr == itemData) {
            continue;
        }
        QString strData = itemData->text();
        QByteArray ba = Utils::Base::hexString2ByteArray(strData);
        itemData->setText(Utils::Base::formatByteArray(&ba));
        itemData->setTextAlignment(Qt::AlignCenter);
        DIDData didData;
        bool ok = false;
        didData.id = itemId->text().toUShort(&ok, 16);
        if (!ok) {
            continue;
        }
        didData.data = Utils::Base::hexString2ByteArray(itemData->text());
        list.append(didData);
    }

    //save to service
    UdsWriteDIDsFunctionBlock *service = dynamic_cast<UdsWriteDIDsFunctionBlock*>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setDidList(list);
}

void DiagnosticWindow::updateWriteDataByIdentifiersFuncBlockTableViewIndex()
{
    int rowCount = m_writeDIDFBModel->rowCount();
    int index = 0;
    while (index < rowCount) {
        QStandardItem *item = m_writeDIDFBModel->item(index, 0);
        item->setText(QString::number(index));
        item->setTextAlignment(Qt::AlignCenter);
        index++;
    }
}

void DiagnosticWindow::on_pbLoadAlgrthmScript0xFC_clicked()
{
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), appconfig.m_secAccFuncBlockScriptPath, tr("Load SecurityAccess Alogrithm (*)"));
    if (fileName.isEmpty()) {
#if F_NO_DEBUG
        qDebug() << "load file failed";
#endif
        return;
    }
    QFileInfo fileInfo(fileName);
//    appconfig.m_secAccFuncBlockScriptPath = fileInfo.path();
    ui->leScriptFileName0xFC->setText(fileName);
    UdsSecurityAccessFuncBlock *service = dynamic_cast<UdsSecurityAccessFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    int ret = service->setScriptFileName(fileName);
    setSecurityAccessScriptLoadStatus(ret);
}

void DiagnosticWindow::setSecurityAccessScriptLoadStatus(int ret)
{
    QString message = "";
    QString style;
    if (ret == 0){
        message = tr("Load Success");
        style = tr("color:green");
    } else if (ret == -1) {
        message =  tr("Load Fail");
        style = tr("color:red");
    } else if (ret == -2) {
        message =  tr("Parse function Fail");
        style = tr("color:red");
    }
    ui->labelParseState->setText(message);
    ui->labelParseState->setStyleSheet(style);
}

void DiagnosticWindow::on_leDataRecord0xFC_editingFinished()
{
    QString strDataRecord = ui->leDataRecord0xFC->text();

    QByteArray dataRecord = Utils::Base::hexString2ByteArray(strDataRecord);
    UdsSecurityAccessFuncBlock *service = dynamic_cast<UdsSecurityAccessFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setDataRecord(dataRecord);
}

void DiagnosticWindow::on_leKey0xFC_editingFinished()
{
    QString strKey = ui->leKey0xFC->text();

    UdsSecurityAccessFuncBlock *service = dynamic_cast<UdsSecurityAccessFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setKey(Utils::Base::hexString2ByteArray(strKey));
}

void DiagnosticWindow::handleSecurityAccessFuncBlockAccessTypeChanged(int accessType)
{
    UdsSecurityAccessFuncBlock *service = dynamic_cast<UdsSecurityAccessFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }

    service->setReqSeedType(accessType);
}

void DiagnosticWindow::on_cmbDataFormatIdentifier0xFD_currentIndexChanged(int index)
{
    UdsDownloadFuncBlock *service = dynamic_cast<UdsDownloadFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setDataFormatIdentifier(index);
}

void DiagnosticWindow::on_cmbAddressAndLengthFormatIdentifier0xFD_currentIndexChanged(int index)
{
    UdsDownloadFuncBlock *service = dynamic_cast<UdsDownloadFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setAddressAndLengthFormatIdentifier(index);
}

void DiagnosticWindow::on_leMemoryAddress0xFD_editingFinished()
{
    UdsDownloadFuncBlock *service = dynamic_cast<UdsDownloadFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    QString memAddrStr = ui->leMemoryAddress0xFD->text();
    if (memAddrStr.isEmpty()) {
        return;
    }

    if (memAddrStr.startsWith("0x")) {
        memAddrStr = memAddrStr.right(memAddrStr.size() - 2);
    }

    QByteArray memAddrBa = Utils::Base::hexString2ByteArray(memAddrStr);

    service->setMemoryAddress(memAddrBa);
    fillServiceData(service);
}

void DiagnosticWindow::on_leMemorySize0xFD_editingFinished()
{
    UdsDownloadFuncBlock *service = dynamic_cast<UdsDownloadFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    QString memSizeStr = ui->leMemorySize0xFD->text();
    if (memSizeStr.isEmpty()) {
        return;
    }

    if (memSizeStr.startsWith("0x")) {
        memSizeStr = memSizeStr.right(memSizeStr.size() - 2);
    }

    QByteArray memSizeBa = Utils::Base::hexString2ByteArray(memSizeStr);

    service->setMemorySize(memSizeBa);
    fillServiceData(service);
}

void DiagnosticWindow::on_pbLoadFirmware0xFD_clicked()
{
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open Firmware"),
                                                    appconfig.m_downloadfuncBlockFilePath,
                                                    tr("Firmware (*.hex *.bin *.s19)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFileInfo fileInfo(fileName);
    appconfig.m_downloadfuncBlockFilePath = fileInfo.path();

    ui->leBinFileFullName0xFD->setText(fileName);
    UdsDownloadFuncBlock *service = dynamic_cast<UdsDownloadFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setFileName(fileName);
}

void DiagnosticWindow::on_cmbLoadKeyBy0xFC_currentIndexChanged(int index)
{
    ui->stkWidget0xFC->setCurrentIndex(index);
    UdsSecurityAccessFuncBlock *service = qobject_cast<UdsSecurityAccessFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setIsManual(index == 0);
}

void DiagnosticWindow::on_leBinFileFullName0xFD_editingFinished()
{
    QString fileName = ui->leBinFileFullName0xFD->text();
    if (fileName.isEmpty()) {
        return;
    }

    UdsDownloadFuncBlock *service = dynamic_cast<UdsDownloadFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    service->setFileName(fileName);
}

void DiagnosticWindow::on_leScriptFileName0xFC_editingFinished()
{
    QString fileName = ui->leScriptFileName0xFC->text();
    UdsSecurityAccessFuncBlock *service = dynamic_cast<UdsSecurityAccessFuncBlock *>(m_curService);
    if (nullptr == service) {
        return;
    }
    int ret = service->setScriptFileName(fileName);
    //setSecurityAccessScriptLoadStatus(ret);
}

void DiagnosticWindow::on_leGroupServicesDelay_editingFinished()
{
    int intervals = ui->leGroupServicesDelay->text().toInt();
    GroupServiceObject *service = static_cast<GroupServiceObject *>(m_curGroupItem->itemData());
    if (service != nullptr) {
        service->setServiceIntervals(intervals);
    }
    emit intervalChanged(intervals);
}

void DiagnosticWindow::initWriteDIDService()
{
    m_writeDIDFBModel->setHeaderData(0, Qt::Horizontal, tr("Index"));
    m_writeDIDFBModel->setHeaderData(1, Qt::Horizontal, tr("ID"));
    m_writeDIDFBModel->setHeaderData(2, Qt::Horizontal, tr("Data"));
    ui->tblViewDataIdentifierList0xFB->setModel(m_writeDIDFBModel);
    connect(m_writeDIDFBModel, &QStandardItemModel::dataChanged, [&](const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &roles){
        //qDebug() << "data changed writeDIDModel!";
        updateWriteDataByIdentifiersFuncBlockModel();
        //updateWriteDataByIdentifiersFuncBlockTableView();
    });
}

void DiagnosticWindow::initSecurityAccessFunctionBlock()
{
    connect<void(QComboBox::*)(int)>(ui->cmbAccessTypeReqSeed0xFC, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(index);
        /*              index
         * reqSeed 1  --- 0
         * reqSeed 3  --- 1
         * reqSeed 5  --- 2
         * reqSeed 7  --- 3
         */
        handleSecurityAccessFuncBlockAccessTypeChanged(2 * index + 1);
    });

    connect<void(QComboBox::*)(int)>(ui->cmbAccessTypeSendKey0xFC, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(index);
        /*              index
         * sendKey 2  --- 0
         * sendKey 4  --- 1
         * sendKey 6  --- 2
         * sendKey 8  --- 3
         * sendKey 10 --- 4
         */
        handleSecurityAccessFuncBlockAccessTypeChanged(2 * (index + 1) - 1);
    });

}

void DiagnosticWindow::updateServiceInfo()
{
    ServiceTreeItem *rootItem = m_model->rootItem();
    const QList<ServiceTreeItem *> &groupList = rootItem->childItems();
    for(int i = 0; i < groupList.size(); i++) {
        const QList<ServiceTreeItem *> &serviceList = groupList[i]->childItems();
        for(int j = 0; j < serviceList.size() - 1; j++) {
            updateServiceId(serviceList[j]->itemData());
        }
    }
    if(m_curService == nullptr)
        return;
    if (m_curService->getType() != ADD_NEW_SERVICE)  // update curservice widget
        fillServiceData(m_curService);
}

void DiagnosticWindow::unloadCdd()
{
   ui->rbMenuCdd->setEnabled(false);
   ui->rbMenuStandard->setChecked(true);
}

void DiagnosticWindow::createUdsTraceContexMenu()
{
    m_udsTraceContexMenu = new QMenu(QLatin1String(""), this);

    m_udsTraceClearAction = m_udsTraceContexMenu->addAction(tr("&Clear"));
    m_udsTraceCopyAction = m_udsTraceContexMenu->addAction(tr("&Copy Text"));
    m_udsTraceCopyAction->setShortcuts(QKeySequence::Copy);

//    m_udsTraceLogAction = m_udsTraceContexMenu->addAction(tr("&Log"));
//    m_udsTraceLogAction->setCheckable(true);

    connect(m_udsTraceClearAction, &QAction::triggered, [=](){
        m_udsTraceModel->clearData();
    });

    connect(m_udsTraceCopyAction, &QAction::triggered, [=](){
        traceTblContextCopy();
    });

//    connect(m_udsTraceLogAction, &QAction::changed, [=](){
//        if (m_udsTraceLogAction->isChecked()) {
//            //pop up a window to set the log file name
//            QString udsLogFileName = QFileDialog::getSaveFileName(this, tr("Save Uds Log File"),
//                                                                  QDir::currentPath(),
//                                                                  tr("UdsLogFiles (*.uds)"));

//            quint32 maxBackupFiles = (m_pro->getLogMsgFiles() > 0) ? (m_pro->getLogMsgFiles() - 1) : 0;
//            quint32 maxFileSize = (m_pro->getLogSizePerFile() > 0) ? (m_pro->getLogSizePerFile() * 1024 * 1024) : 0;
//            m_udsTraceModel->logger()->startLog(udsLogFileName, maxFileSize, maxBackupFiles);

//        } else {
//            //stop logging
//            m_udsTraceModel->logger()->stopLog();
//        }

//    });
}

void DiagnosticWindow::handleUdsTraceTblViewCustomContextMenu(const QPoint &point)
{
    m_udsTraceContexMenu->exec(QCursor::pos());
}

void DiagnosticWindow::diagSettingIsotp()
{
    if (m_tplayerType == UDSOverCan && !messageBoxInfoDevIsConnected()) {
        return;
    }

    if (m_tplayerType == UDSTPType::UDSOverCan) {
//        ISO15765 *setting = qobject_cast<ISO15765 *>(m_tplayer);
//        if (setting != nullptr) {
//            setting->setSettings(*m_isotpSettings);
//        }
    }
}

void DiagnosticWindow::on_udsServiceManageTreeView_doubleClicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    ServiceTreeItem *treeItem =  static_cast<ServiceTreeItem *>(index.internalPointer());
    if(treeItem->itemData()->getType() == ServiceGroup && treeItem->childCount() == 0)
        insertNewServiceGroupItem();
}

void DiagnosticWindow::play()
{


}






