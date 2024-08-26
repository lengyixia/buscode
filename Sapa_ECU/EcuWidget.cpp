#include"EcuWidget.h"
#include"ui_EcuWidget.h"
#include"wizbus_basic_c++.h"
#include"wizbus_basic.h"
#include"lasaLog.h"
#include"wizbus_can.h"
#include"wizbus_error.h"
#include"wizbus_docan.h"
#include"wizbus_dolin.h"
#include"wizbus_lin.h"
#include"DataReceiver.h"
#include<QMenu>
#include<QAction>
#include<QMouseEvent>
#include<QMessageBox>
#include<QFileDialog>
#include<QTimer>
#include<QNetworkInterface>
#include<QNetworkDatagram>
#include<QHostInfo>

#define DataRole Qt::UserRole+1

EcuWidget::EcuWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EcuWidget)
    ,mp_cellEdtorDialog{new CellEditorDialog{this}}
    ,mp_setting{new QSettings{QApplication::applicationDirPath()+"/Sapa_Ecu setting.ini",QSettings::IniFormat,this}}
{
    ui->setupUi(this);
    setWindowTitle(tr("Sapa_ECU"));
    ui->tableWidget_canData->setContextMenuPolicy(Qt::CustomContextMenu);
//    ui->tableWidget_linData->setContextMenuPolicy(Qt::CustomContextMenu);
//    ui->tableWidget_ipData->setContextMenuPolicy(Qt::CustomContextMenu);

    initUi();
    initConnect();
    loadSetting();
    initDevice();
    connect(&m_udpSocket,&QUdpSocket::readyRead,this,&EcuWidget::onUdpReadyRead);
    connect(&m_tcpServer,&QTcpServer::newConnection,this,&EcuWidget::onNewConnection);

    ui->checkBox_enableCanFD->setEnabled(true);
    ui->checkBox_enableCanFD->setCheckState(Qt::Unchecked);
    ui->checkBox_enableBrs->setEnabled(false);
    ui->comboBox_canFdDataLen->setEnabled(false);
    ui->comboBox_canFdBaudrate->setEnabled(false);
    ui->label->setEnabled(false);
    ui->label_19->setEnabled(false);
    connect(ui->checkBox_enableCanFD,SIGNAL(clicked()),this,SLOT(on_CanfdcheckboxClicked()));
}

EcuWidget::~EcuWidget()
{
    saveSetting();
    delete mp_setting;
    delete mp_cellEdtorDialog;
    delete ui;
}

void EcuWidget::onGetNewDiagData(const QString &requestData)
{
    int newrowcount=ui->tableWidget_canData->rowCount();
    for(int i=0;i<newrowcount;i++)
    {
        sabug<<"看看怎么个事？"<<rowCheckStateMap;
        if(rowCheckStateMap.keys().contains(requestData)&&rowCheckStateMap[requestData])//只有当rowcheckstatemap中的键中包含回复信息并且对应的复选框被选上的时候触发
        {
            sabug<<"requestData:"<<requestData;
            ui->textBrowser_canData->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+requestData.toLatin1());
            ui->textBrowser_canData->update();
            ++m_canMessageCount;
            if(m_canMessageCount>MAX_LOG_COUNT)
            {
                m_canMessageCount=0;
                ui->textBrowser_canData->clear();
            }
            if(m_responseDataHash.keys().contains(requestData))
            {
                sendResponseData(m_responseDataHash.value(requestData));
            }
            break;
        }
    }
}

void EcuWidget::onGetNewLinDiagData(const QString &requestData)
{

    int newrowcount=ui->tableWidget_canData->rowCount();
    for(int i=0;i<newrowcount;i++)
    {
        sabug<<"看看怎么个事？lin"<<rowCheckStateMap;
        if(rowCheckStateMap.keys().contains(requestData)&&rowCheckStateMap[requestData])//只有当rowcheckstatemap中的键中包含回复信息并且对应的复选框被选上的时候触发
        {
            sabug<<"requestData:"<<requestData;
            ui->textBrowser_canData->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+requestData.toLatin1());
            ui->textBrowser_canData->update();
            ++m_canMessageCount;
            if(m_canMessageCount>MAX_LOG_COUNT)
            {
                m_canMessageCount=0;
                ui->textBrowser_canData->clear();
            }
            if(m_responseDataHash.keys().contains(requestData))
            {
                sendLinResponseData(m_responseDataHash.value(requestData));
            }
            break;
        }
    }

}

void EcuWidget::initUi()
{
    ui->tableWidget_canData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//    ui->tableWidget_linData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//    ui->tableWidget_ipData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    mp_cellEdtorDialog->setFont(this->font());
    ui->comboBox_curIP->addItems(getAvailableIP());
    setLineEditValidator(ui->lineEdit_sourceAddress);
    setLineEditValidator(ui->lineEdit_targetAddress);
    setLineEditValidator(ui->lineEdit_eid);
    setLineEditValidator(ui->lineEdit_gid);
    setLineEditValidator(ui->lineEdit_furtherAction);
}

void EcuWidget::initConnect()
{
    connect(this,&EcuWidget::sigGetCanData,this,&EcuWidget::onGetNewDiagData);
}

void EcuWidget::setLineEditValidator(QLineEdit *lineEdit)
{
    if(lineEdit==nullptr)
        return;
    QRegExp hexRegExp("[0-9a-fA-F]+"); //十六进制数正则表达式
    QRegExpValidator *hexValidator = new QRegExpValidator(hexRegExp, lineEdit);
    lineEdit->setValidator(hexValidator);
}

void EcuWidget::loadSetting()
{
    //can
    auto canID{mp_setting->value("m_responseDataHashID").toStringList()};
    auto canData{mp_setting->value("m_responseDataHashData").toStringList()};
    for (const QString &id : canID) {
        // 将字符串列表中的每个 id 作为键，值为 true 添加到 QMap
        rowCheckStateMap[id] = true;
    }
    sabug<<"821："<<rowCheckStateMap;
    for(int i{0};i!=canID.length();++i)
    {
        int newrowcount=ui->tableWidget_canData->rowCount();
        ui->tableWidget_canData->insertRow(ui->tableWidget_canData->rowCount());
        auto column0item{new QTableWidgetItem{canID[i]}};
        ui->tableWidget_canData->setItem(ui->tableWidget_canData->rowCount()-1,0,column0item);
        auto column1item{new QTableWidgetItem{canData[i]}};
        ui->tableWidget_canData->setItem(ui->tableWidget_canData->rowCount()-1,1,column1item);

        auto selectFileBtn{new QPushButton{tr("打开文件")}};
        connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadResponseFromFile);
        ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1,2,selectFileBtn);

        QCheckBox *checkBox = new QCheckBox;
        checkBox->setChecked(true);
        // 创建一个QWidget作为单元格的容器，并设置布局
        QWidget *checkBoxContainer = new QWidget();
        QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
        checkBoxLayout->addWidget(checkBox);
        checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
        checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
        checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

        checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
        ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1, 3, checkBoxContainer);
            auto item0{ui->tableWidget_canData->item(i,0)->text()};
            rowRequestMap[i]=item0;


//        rowCheckStateMap[newrowcount] = true;
        connect(checkBox, &QCheckBox::clicked, this, [this, newrowcount, checkBox,selectFileBtn]()
        {
                bool isChecked = checkBox->isChecked();
                // 遍历行中的所有单元格并更新状态
                for (int column = 0; column < ui->tableWidget_canData->columnCount(); ++column) {
                    QTableWidgetItem *item = ui->tableWidget_canData->item(newrowcount, column);
                    if (item) {
                        // 如果复选框未选中，禁用单元格并设置为灰色文本
                        item->setFlags(isChecked ? item->flags() | Qt::ItemIsEnabled : item->flags() & ~Qt::ItemIsEnabled);
                        item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
                    }
                }
                rowCheckStateMap[rowRequestMap[newrowcount]]=isChecked;//实时更新Map对应状况
                sabug<<"没存上吗？"<<rowCheckStateMap;
               selectFileBtn->setEnabled(isChecked);//设置文件选择按钮状态
                // 如果需要，也可以在这里添加其他行状态相关的逻辑
            });


    }

    auto requestID{mp_setting->value("requestID",2).toString()};
    ui->lineEdit_canRequestID->setText(requestID);
    auto responseID{mp_setting->value("responseID",1).toString()};
    ui->lineEdit_canResponseID->setText(responseID);
    auto enableCanFD{mp_setting->value("enableCanFD",false).toBool()};
    ui->checkBox_enableCanFD->setChecked(enableCanFD);
    auto enableBrs{mp_setting->value("enableBrs",false).toBool()};
    ui->checkBox_enableBrs->setChecked(enableBrs);

    auto frameLen{mp_setting->value("frameLen","8").toString()};
    ui->comboBox_canFdDataLen->setCurrentText(frameLen);
    auto canExtdID{mp_setting->value("canExtdID","4").toString()};
    ui->lineEdit_extdID->setText(canExtdID);

    auto enableExtdID{mp_setting->value("enableExtdID",false).toBool()};
    ui->checkBox_extdID->setChecked(enableExtdID);

    auto canRespExtdID{mp_setting->value("canRespExtdID","3").toString()};
    ui->lineEdit_respExtdID->setText(canRespExtdID);
    auto enableRespExtdID{mp_setting->value("enableRespExtdID",false).toBool()};
    ui->checkBox_respExtdID->setChecked(enableRespExtdID);
    auto enableCanPadding{mp_setting->value("enableCanPadding",false).toBool()};
    ui->checkBox_canPadding->setChecked(enableCanPadding);
    auto enableCanFlowPadding{mp_setting->value("enableCanFlowPadding",false).toBool()};
    ui->checkBox_canFlowPadding->setChecked(enableCanFlowPadding);

    auto canPadding{mp_setting->value("canPadding","FF").toString()};
    ui->lineEdit_canPadding->setText(canPadding);
    auto canFlowPadding{mp_setting->value("canFlowPadding","FF").toString()};
    ui->lineEdit_canFlowPadding->setText(canFlowPadding);
    auto canBlockSize{mp_setting->value("canBlockSize","32").toString()};
    ui->lineEdit_blockSize->setText(canBlockSize);
    auto canSTmin{mp_setting->value("canSTmin","DD").toString()};
    ui->lineEdit_STmin->setText(canSTmin);

    //lin
 /*
    auto linID{mp_setting->value("m_linResponseDataHashID").toStringList()};
    auto linData{mp_setting->value("m_linResponseDataHashData").toStringList()};

    for (const QString &id : linID) {
        // 将字符串列表中的每个 id 作为键，值为 true 添加到 QMap
        rowCheckStateMap1[id] = true;
    }
    sabug<<"822："<<rowCheckStateMap1;

    for(int i{0};i!=linID.length();++i)
    {
        int newrowcount=ui->tableWidget_linData->rowCount();
        ui->tableWidget_linData->insertRow(ui->tableWidget_linData->rowCount());

        auto column0item{new QTableWidgetItem{linID[i]}};
        ui->tableWidget_linData->setItem(ui->tableWidget_linData->rowCount()-1,0,column0item);
        auto column1item{new QTableWidgetItem{linData[i]}};
        ui->tableWidget_linData->setItem(ui->tableWidget_linData->rowCount()-1,1,column1item);

        auto selectFileBtn{new QPushButton{tr("打开文件")}};
        connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadLinResponseFromFile);
        ui->tableWidget_linData->setCellWidget(ui->tableWidget_linData->rowCount()-1,2,selectFileBtn);

        QCheckBox *checkBox = new QCheckBox;
        checkBox->setChecked(true);
        // 创建一个QWidget作为单元格的容器，并设置布局
        QWidget *checkBoxContainer = new QWidget();
        QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
        checkBoxLayout->addWidget(checkBox);
        checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
        checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
        checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

        checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
        ui->tableWidget_linData->setCellWidget(ui->tableWidget_linData->rowCount()-1, 3, checkBoxContainer);
            auto item0{ui->tableWidget_linData->item(i,0)->text()};
            rowRequestMap1[i]=item0;


//        rowCheckStateMap[newrowcount] = true;
        connect(checkBox, &QCheckBox::clicked, this, [this, newrowcount, checkBox,selectFileBtn]()
        {
                bool isChecked = checkBox->isChecked();
                // 遍历行中的所有单元格并更新状态
                for (int column = 0; column < ui->tableWidget_linData->columnCount(); ++column) {
                    QTableWidgetItem *item = ui->tableWidget_linData->item(newrowcount, column);
                    if (item) {
                        // 如果复选框未选中，禁用单元格并设置为灰色文本
                        item->setFlags(isChecked ? item->flags() | Qt::ItemIsEnabled : item->flags() & ~Qt::ItemIsEnabled);
                        item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
                    }
                }
                rowCheckStateMap1[rowRequestMap1[newrowcount]]=isChecked;//实时更新Map对应状况
                sabug<<"没存上吗？lin"<<rowCheckStateMap1;
               selectFileBtn->setEnabled(isChecked);//设置文件选择按钮状态
                // 如果需要，也可以在这里添加其他行状态相关的逻辑
            });

    }
    */
    auto linPadding{mp_setting->value("linPadding","FF").toString()};
    ui->lineEdit_linPadding->setText(linPadding);
    auto linSTmin{mp_setting->value("linSTmin","DD").toString()};
    ui->lineEdit_linSTmin->setText(linSTmin);
    auto slaveNad{mp_setting->value("slaveNad","DD").toString()};
    ui->lineEdit_slaveNad->setText(linSTmin);
    auto enableLinPadding{mp_setting->value("enableLinPadding",false).toBool()};
    ui->checkBox_linPadding->setChecked(enableLinPadding);

    //ip
    auto ipID{mp_setting->value("m_ipResponseDataHashID").toStringList()};
    auto ipData{mp_setting->value("m_ipResponseDataHashData").toStringList()};

    /*
    for(int i{0};i!=ipID.length();++i)
    {
        ui->tableWidget_ipData->insertRow(ui->tableWidget_ipData->rowCount());

        auto column0item{new QTableWidgetItem{ipID[i]}};
        ui->tableWidget_ipData->setItem(ui->tableWidget_ipData->rowCount()-1,0,column0item);
        auto column1item{new QTableWidgetItem{ipData[i]}};
        ui->tableWidget_ipData->setItem(ui->tableWidget_ipData->rowCount()-1,1,column1item);

        auto selectFileBtn{new QPushButton{tr("打开文件")}};
        connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadIpResponseFromFile);
        ui->tableWidget_ipData->setCellWidget(ui->tableWidget_ipData->rowCount()-1,2,selectFileBtn);
    }
    */
    //    auto linPadding{mp_setting->value("linPadding","FF").toString()};
    //    ui->lineEdit_linPadding->setText(linPadding);
    //    auto linSTmin{mp_setting->value("linSTmin","DD").toString()};
    //    ui->lineEdit_linSTmin->setText(linSTmin);
    //    auto slaveNad{mp_setting->value("slaveNad","DD").toString()};
    //    ui->lineEdit_slaveNad->setText(linSTmin);
    //    auto enableLinPadding{mp_setting->value("enableLinPadding",false).toBool()};
    //    ui->checkBox_linPadding->setChecked(enableLinPadding);

}

void EcuWidget::saveSetting()
{
    //can
    QStringList canID{m_responseDataHash.keys()};
    mp_setting->setValue("m_responseDataHashID",canID);
    QStringList canData{m_responseDataHash.values()};
    mp_setting->setValue("m_responseDataHashData",canData);
    mp_setting->setValue("requestID",ui->lineEdit_canRequestID->text());
    mp_setting->setValue("responseID",ui->lineEdit_canResponseID->text());
    mp_setting->setValue("enableCanFD",ui->checkBox_enableCanFD->isChecked());
    mp_setting->setValue("enableBrs",ui->checkBox_enableBrs->isChecked());
    mp_setting->setValue("frameLen",ui->comboBox_canFdDataLen->currentText());
    mp_setting->setValue("canExtdID",ui->lineEdit_extdID->text());
    mp_setting->setValue("enableExtdID",ui->checkBox_extdID->isChecked());
    mp_setting->setValue("canRespExtdID",ui->lineEdit_respExtdID->text());
    mp_setting->setValue("enableRespExtdID",ui->checkBox_respExtdID->isChecked());
    mp_setting->setValue("enableCanPadding",ui->checkBox_canPadding->isChecked());
    mp_setting->setValue("enableCanFlowPadding",ui->checkBox_canFlowPadding->isChecked());
    mp_setting->setValue("canPadding",ui->lineEdit_canPadding->text());
    mp_setting->setValue("canFlowPadding",ui->lineEdit_canFlowPadding->text());
    mp_setting->setValue("canBlockSize",ui->lineEdit_blockSize->text());
    mp_setting->setValue("canSTmin",ui->lineEdit_STmin->text());
    //lin
//    QStringList linID{m_linResponseDataHash.keys()};
//    mp_setting->setValue("m_linResponseDataHashID",linID);
//    QStringList linData{m_linResponseDataHash.values()};
//    mp_setting->setValue("m_linResponseDataHashData",linData);
//    mp_setting->setValue("linPadding",ui->lineEdit_linPadding->text());
//    mp_setting->setValue("linSTmin",ui->lineEdit_linSTmin->text());
//    mp_setting->setValue("slaveNad",ui->lineEdit_slaveNad->text());
//    mp_setting->setValue("enableLinPadding",ui->checkBox_linPadding->isChecked());

//    //ip
//    QStringList ipID{m_ipResponseDataHash.keys()};
//    mp_setting->setValue("m_ipResponseDataHashID",ipID);
//    QStringList ipData{m_ipResponseDataHash.values()};
//    mp_setting->setValue("m_ipResponseDataHashData",ipData);
}

void EcuWidget::initDevice()
{
    auto setChChangedCallBackRet{wbSetChnsChangeCallBackOBj([&](const char* nameList){onChNamesChanged(nameList);})};
    sainfo<<"wbSetChnsChangeCallBackOBj:"<<setChChangedCallBackRet;
    auto getAvaliabeChnsRet{wbGetAvaliableChns(nullptr,0)};
    sainfo<<"wbGetAvaliableChns:"<<getAvaliabeChnsRet;



}


//void EcuWidget::recvDoCanDataCallBack(const wb_uint8_t* data, wb_uint16_t dataLen)

void EcuWidget::recvDoCanDataCallBack(const wb_uint8_t* data, wb_uint16_t dataLen,int err)

{
    QByteArray byteArray{(char*)data,dataLen};
    //sabug<<"byteArray:"<<byteArray.toHex()<<"dataLen:"<<dataLen;
    QString str(byteArray.toHex());
    sabug<<"str:"<<str;
    emit sigGetCanData(str);
    //onGetNewDiagData(byteArray.toHex());
}

void EcuWidget::recvDoLinDataCallBack(wb_uint8_t id, wb_uint8_t nad, wb_uint8_t *data, wb_uint16_t dataLen,int error)
{
    Q_UNUSED(id);
    Q_UNUSED(nad);
    QByteArray byteArray{(char*)data,dataLen};
    //sabug<<"byteArray:"<<byteArray.toHex();
    sabug<<"linstr:"<<byteArray.toHex();
    onGetNewLinDiagData(byteArray.toHex());
}

void EcuWidget::onIdChanged()
{
    if(ui->lineEdit_canRequestID->text().isEmpty()||ui->lineEdit_canResponseID->text().isEmpty())
    {
        sawarn<<"ID empty.";
        return;
    }
    bool requestOK{false};
    bool responseOK{false};
    auto requestID{ui->lineEdit_canRequestID->text().toUInt(&requestOK,16)};
    auto responseID{ui->lineEdit_canResponseID->text().toUInt(&responseOK,16)};
    if(!(requestOK&&responseOK))
    {
        sawarn<<"Invalide ID.";
        return;
    }
    auto setDoCanIdRet{wbSetDoCanIds(ui->comboBox_curCanPort->currentText().toLatin1().data(),requestID,responseID)};
    sainfo<<"wbSetDoCanIds:"<<setDoCanIdRet;
}

void EcuWidget::sendResponseData(const QString &resp)
{
    if(resp.isEmpty())
    {
        sawarn<<"data empty.";
        return;
    }
    QByteArray tx=QByteArray::fromHex(resp.toLatin1());
    if(tx.isEmpty())
    {
        sawarn<<"converting QString to QBtyeArray failed.";
    }
    int ret=wbSendDoCanData(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                            (wb_uint8_t*)tx.data(),
                            tx.size(),
                            ui->checkBox_enableBrs->isChecked());
    sainfo<<"wbSendDoCanData:"<<ret;
    if(ret==SUCCESS)
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex()+'\n');
        ui->textBrowser_canData->update();
    }
}

void EcuWidget::sendLinResponseData(const QString &resp)
{
    if(resp.isEmpty())
    {
        sawarn<<"data empty.";
        return;
    }
    QByteArray tx=QByteArray::fromHex(resp.toLatin1());
    if(tx.isEmpty())
    {
        sawarn<<"converting QString to QBtyeArray failed.";
    }
    sainfo<<"(wb_uint8_t*)tx.data():"<<tx<<"tx.size():"<<tx.size();
    int ret{wbSendDoLinData(ui->comboBox_curLinPort->currentText().toLatin1().data(),
                            (wb_uint8_t*)tx.data(),
                            tx.size())};
    sainfo<<"wbSendDoLinData:"<<ret;
    if(ret==SUCCESS)
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex()+'\n');
        ui->textBrowser_canData->update();
    }
}

void EcuWidget::onChNamesChanged(const char *nameList)
{
    ui->comboBox_curCanPort->clear();
    ui->comboBox_curLinPort->clear();
    QString portNamesStr{nameList};
    if(portNamesStr.isEmpty())
    {
        sawarn<<"no avaliable port";
        return;
    }
    auto portNameList{portNamesStr.split(',')};
    foreach(const auto& port,portNameList)
    {
        if(port[0]=='c'||port[0]=='C')
        {
            ui->comboBox_curCanPort->addItem(port);
            continue;
        }
        if(port[0]=='l'||port[0]=='L')
        {
            ui->comboBox_curLinPort->addItem(port);
        }
    }
    ui->comboBox_curCanPort->setCurrentIndex(0);
    ui->comboBox_curLinPort->setCurrentIndex(0);
}


void EcuWidget::on_comboBox_curLinPort_currentIndexChange(const QString &portName)
{
    auto const chnName{portName.toLatin1()};
    int ret{wbOpenLinChn(chnName,1000)};
    sainfo<<"wbOpenLinChn:"<<ret;
    if(ret==SUCCESS)
    {
        auto ret0{wbEnableRecvByChn(chnName.data(),1)};
        sainfo<<"wbEnableRecvByChn:"<<ret0;
        auto ret1{wbEnableDoLin(chnName.data(),true)};
        sainfo<<"wbEnableDoLin:"<<ret1;
        for(int i{0};i!=ui->comboBox_curLinPort->count();++i)
        {
            auto ret{wbClearRecvDoLinDataCallBack(ui->comboBox_curLinPort->itemText(i).toLatin1().data())};
            sainfo<<"wbClearRecvDoLinDataCallBack:"<<ret;
        }
        auto ret2{wbSetDoLinRecvDataCallBackObj(chnName.data(),[&](wb_uint8_t id,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t dataLen,int err){
                recvDoLinDataCallBack(id,nad,data,dataLen,err);
            })};
        //sabug<<"wbSetDoLinRecvDataCallBackObj:"<<ret2;
    }
    else
    {
        QMessageBox::warning(this,tr("打开端口警告！"),tr("端口%1打开失败:%2").arg(portName).arg(ret));
    }
    //onIdChanged();
}

void EcuWidget::on_comboBox_curCanPort_currentIndexChange(const QString &portName)
{

    int openCanChRet{wbOpenCanChn(portName.toLatin1().data(),1000)};
    sainfo<<"wbOpenCanChn:"<<openCanChRet;
    if(openCanChRet==SUCCESS)
    {
        int clearRet{wbClearDoCanConfig(portName.toLatin1().data())};
        sainfo<<"wbClearDoCanConfig:"<<clearRet;
        auto enableRecvByChn{wbEnableRecvByChn(portName.toLatin1().data(),1)};
        sainfo<<"wbEnableRecvByChn:"<<enableRecvByChn;
        auto enableDoCanRet{wbEnableDoCanByChn(portName.toLatin1().data(),true)};
        sainfo<<"wbEnableDoCanByChn:"<<enableDoCanRet;
        for(int i{0};i!=ui->comboBox_curCanPort->count();++i)
        {
            wbClearRecvDoCanDataCallBack(ui->comboBox_curCanPort->itemText(i).toLatin1().data());
        }
        auto setCallBackRet{wbSetDoCanRecvDataCallBackObj(portName.toLatin1().data(),

//                                                          [&](const wb_uint8_t* data,wb_uint16_t dataLen){
//                recvDoCanDataCallBack(data,dataLen);

                                                          [&](const wb_uint8_t* data,wb_uint16_t dataLen,int err){
                recvDoCanDataCallBack(data,dataLen,err);

            })};
        sainfo<<"wbSetDoCanRecvDataCallBackObj:"<<setCallBackRet;
    }
    else
    {
        QMessageBox::warning(this,tr("打开端口警告！"),tr("端口%1打开失败:%2").arg(portName).arg(openCanChRet));
    }
}

//void EcuWidget::on_lineEdit_canRequestID_editingFinished()
//{
//    onIdChanged();
//}

//void EcuWidget::on_lineEdit_canResponseID_editingFinished()
//{
//    onIdChanged();
//}


void EcuWidget::on_pushButton_addNewCanResponse_clicked()
{
    int newrowcount=ui->tableWidget_canData->rowCount();
    ui->tableWidget_canData->insertRow(ui->tableWidget_canData->rowCount());
    auto data=new ResponseTableData;
    ResponseDataList.append(data);

    auto column0item{new QTableWidgetItem{data->request}};
    QVariant v;
    v.setValue(data);
    column0item->setData(DataRole,v);
    ui->tableWidget_canData->setItem(ui->tableWidget_canData->rowCount()-1,0,column0item);
    auto column1item{new QTableWidgetItem{data->Resonse}};
    column1item->setData(DataRole,v);
    ui->tableWidget_canData->setItem(ui->tableWidget_canData->rowCount()-1,1,column1item);

    auto selectFileBtn{new QPushButton{tr("打开文件")}};
    connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadResponseFromFile);
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1,2,selectFileBtn);

    QCheckBox *checkBox = new QCheckBox;
    checkBox->setChecked(data->isEnable);
    // 创建一个QWidget作为单元格的容器，并设置布局
    QWidget *checkBoxContainer = new QWidget();
    QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
    checkBoxLayout->addWidget(checkBox);
    checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
    checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
    checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

    checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1, 3, checkBoxContainer);

    rowRequestMap[newrowcount]=ui->tableWidget_canData->item(newrowcount,0)->text();
//    sabug<<"这样村没存上去rowRequestMap:？"<<rowRequestMap;
//        rowRequestMap[newrowcount]=" ";
        rowCheckStateMap[rowRequestMap[newrowcount]] = true;
        sabug<<"难道说没有给新的添加上rowCheckStateMap:？"<<rowCheckStateMap;

    connect(checkBox, &QCheckBox::clicked, this, [this, newrowcount, checkBox,selectFileBtn](){
            bool isChecked = checkBox->isChecked();
            // 遍历行中的所有单元格并更新状态
            for (int column = 0; column < ui->tableWidget_canData->columnCount(); ++column)
            {
                QTableWidgetItem *item = ui->tableWidget_canData->item(newrowcount, column);
                if (item)
                {
                    // 如果复选框未选中，禁用单元格并设置为灰色文本
                    item->setFlags(isChecked ? item->flags() | Qt::ItemIsEnabled : item->flags() & ~Qt::ItemIsEnabled);
                    item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
                }

            }

            rowCheckStateMap[rowRequestMap[newrowcount]]=isChecked;//实时更新Map对应状况
            sabug<<"没存上吗添加这里我看看？？"<<rowCheckStateMap;
           selectFileBtn->setEnabled(isChecked);//设置文件选择按钮状态
            // 如果需要，也可以在这里添加其他行状态相关的逻辑
        });


}

void EcuWidget::on_pushButton_addNewLinResponse_clicked()
{
    /*
    int newrowcount=ui->tableWidget_linData->rowCount();
    ui->tableWidget_linData->insertRow(ui->tableWidget_linData->rowCount());

    QString defaultRequestDada{tr("1001")};
    auto column0item{new QTableWidgetItem{defaultRequestDada}};
    ui->tableWidget_linData->setItem(ui->tableWidget_linData->rowCount()-1,0,column0item);
    QString defaultResponseDada{tr("2233")};
    auto column1item{new QTableWidgetItem{defaultResponseDada}};
    ui->tableWidget_linData->setItem(ui->tableWidget_linData->rowCount()-1,1,column1item);

    auto selectFileBtn{new QPushButton{tr("打开文件")}};
    connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadLinResponseFromFile);
    ui->tableWidget_linData->setCellWidget(ui->tableWidget_linData->rowCount()-1,2,selectFileBtn);

    QCheckBox *checkBox = new QCheckBox;
    checkBox->setChecked(true);
    // 创建一个QWidget作为单元格的容器，并设置布局
    QWidget *checkBoxContainer = new QWidget();
    QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
    checkBoxLayout->addWidget(checkBox);
    checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
    checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
    checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

    checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
    ui->tableWidget_linData->setCellWidget(ui->tableWidget_linData->rowCount()-1, 3, checkBoxContainer);


    rowRequestMap1[newrowcount]=ui->tableWidget_linData->item(newrowcount,0)->text();
        rowCheckStateMap1[rowRequestMap1[newrowcount]] = true;



    connect(checkBox, &QCheckBox::clicked, this, [this, newrowcount, checkBox,selectFileBtn](){
            bool isChecked = checkBox->isChecked();
            // 遍历行中的所有单元格并更新状态
            for (int column = 0; column < ui->tableWidget_linData->columnCount(); ++column)
            {
                QTableWidgetItem *item = ui->tableWidget_linData->item(newrowcount, column);
                if (item)
                {
                    // 如果复选框未选中，禁用单元格并设置为灰色文本
                    item->setFlags(isChecked ? item->flags() | Qt::ItemIsEnabled : item->flags() & ~Qt::ItemIsEnabled);
                    item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
                }

            }

            rowCheckStateMap1[rowRequestMap1[newrowcount]]=isChecked;//实时更新Map对应状况
            sabug<<"没存上吗？？lin"<<rowCheckStateMap1;
           selectFileBtn->setEnabled(isChecked);//设置文件选择按钮状态
        });
    */
}

void EcuWidget::on_tableWidget_canData_customContextMenuRequested(const QPoint &pos)
{
    auto item{ui->tableWidget_canData->itemAt(pos)};
    if(item==nullptr)
    {
        return;
    }
    QMenu menu{ui->tableWidget_canData};
    auto removeItemAction{new QAction{tr("Delete row"),ui->tableWidget_canData}};
    menu.addAction(removeItemAction);
    connect(removeItemAction,&QAction::triggered,[&](){
        QString key=ui->tableWidget_canData->item(item->row(),0)->text();
        sabug<<"看看key多少?"<<key;
        ui->tableWidget_canData->removeRow(item->row());
        rowCheckStateMap.remove(key);
        rowRequestMap.remove(rowRequestMap.lastKey());//每次删除一行后面都会默认向前移动一次，但留着的也没有清除因此需要把后面的一次清除掉
        sabug<<"最后一行清除了吗can?"<<rowRequestMap;
        on_tableWidget_canData_cellChanged(0,0);
        
    });

    auto editItemAction{new QAction{tr("Edit"),ui->tableWidget_canData}};
    menu.addAction(editItemAction);
    connect(editItemAction,&QAction::triggered,[&](){
        on_tableWidget_canData_cellDoubleClicke(item->row(),item->column());
    });

    menu.exec(QCursor::pos());
}

void EcuWidget::on_tableWidget_linData_customContextMenuRequested(const QPoint &pos)
{
    /*
    auto item{ui->tableWidget_linData->itemAt(pos)};
    if(item==nullptr)
    {
        return;
    }
    QMenu menu{ui->tableWidget_linData};
    auto removeItemAction{new QAction{tr("Delete row"),ui->tableWidget_linData}};
    menu.addAction(removeItemAction);
    connect(removeItemAction,&QAction::triggered,[&](){
        QString key=ui->tableWidget_linData->item(item->row(),0)->text();
        sabug<<"看看key多少?lin"<<key;
        ui->tableWidget_linData->removeRow(item->row());
        rowCheckStateMap1.remove(key);
        rowRequestMap1.remove(rowRequestMap1.lastKey());//每次删除一行后面都会默认向前移动一次，但留着的也没有清楚因此需要把后面的一次清除掉
        sabug<<"最后一行清楚了吗can?"<<rowRequestMap1;
        on_tableWidget_linData_cellChanged(0,0);});

    auto editItemAction{new QAction{tr("Edit"),ui->tableWidget_linData}};
    menu.addAction(editItemAction);
    connect(editItemAction,&QAction::triggered,[&](){
        on_tableWidget_linData_cellDoubleClicke(item->row(),item->column());
    });

    menu.exec(QCursor::pos());
    */
}

void EcuWidget::on_tableWidget_canData_cellChanged(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);
    m_responseDataHash.clear();


    for(int i{0};i<ui->tableWidget_canData->rowCount();++i)
    {
        if((ui->tableWidget_canData->item(i,0)==nullptr)||(ui->tableWidget_canData->item(i,1)==nullptr))
            continue;
        auto item0{ui->tableWidget_canData->item(i,0)->text()};
        auto item1{ui->tableWidget_canData->item(i,1)->text()};
        QWidget *cellWidget = ui->tableWidget_canData->cellWidget(i, 3); // 获取第4列的控件
        sabug<<"i"<<i<<":"<<"cellWidget"<<cellWidget;
        if (cellWidget) {
            foreach (QObject *child, cellWidget->children()) {
                if (qobject_cast<QCheckBox*>(child)) {
                    QCheckBox *checkBox = qobject_cast<QCheckBox*>(child);
                    auto item2 = checkBox->checkState(); // 获取复选框状态
                    item0.remove(' ');
                    item1.remove(' ');
                    if (!item0.isEmpty() && !item1.isEmpty()) {
                        m_responseDataHash[item0] = item1;
                        rowRequestMap[i] = item0;
                        rowCheckStateMap[rowRequestMap[i]] = item2;
                        sabug<<"注意一下 m_responseDataHash"<<  m_responseDataHash;
                        sabug<<"看看添加上去没？rowRequestMap"<<rowRequestMap;
                        sabug<<"最关键的rowCheckStateMap:"<<rowCheckStateMap;
                    }
                    break;
                }
            }
        }
    }
}

//        auto checkBox = qobject_cast<QCheckBox*>(checkBoxWidget);
//        auto item2 = checkBox->checkState();
//        item0.remove(' ');
//        item1.remove(' ');
//        if(item0.isEmpty()||item1.isEmpty())
//            continue;
//        m_responseDataHash[item0]=item1;
//        rowRequestMap[i]=item0;
//        rowCheckStateMap[rowRequestMap[i]]=item2;
//        sabug<<"看看添加上去没？"<<rowRequestMap;
//    }

//}

void EcuWidget::on_tableWidget_linData_cellChanged(int row, int column)
{
    /*
    Q_UNUSED(row);
    Q_UNUSED(column);
    m_linResponseDataHash.clear();
    for(int i{0};i<ui->tableWidget_linData->rowCount();++i)
    {
        if((ui->tableWidget_linData->item(i,0)==nullptr)||(ui->tableWidget_linData->item(i,1)==nullptr))
            continue;
        auto item0{ui->tableWidget_linData->item(i,0)->text()};
        auto item1{ui->tableWidget_linData->item(i,1)->text()};
        QWidget *cellWidget = ui->tableWidget_linData->cellWidget(i, 3); // 获取第3列的控件
            foreach (QObject *child, cellWidget->children()) {
                if (qobject_cast<QCheckBox*>(child)) {
                    QCheckBox *checkBox = qobject_cast<QCheckBox*>(child);
                    auto item2 = checkBox->checkState(); // 获取复选框状态
                    item0.remove(' ');
                    item1.remove(' ');
                    if (!item0.isEmpty() && !item1.isEmpty()) {
                        m_linResponseDataHash[item0] = item1;
                        rowRequestMap1[i] = item0;
                        rowCheckStateMap1[rowRequestMap1[i]] = item2;
                        sabug<<"还真没注意 m_linResponseDataHash"<< m_linResponseDataHash;
                        sabug<<"看看添加上去没？rowRequestMap"<<rowRequestMap1;
                        sabug<<"最关键的rowCheckStateMap:"<<rowCheckStateMap1;
                    }
                    break;
                }
            }
        }
        */
    }


void EcuWidget::on_pushButton_clearRecv_clicked()
{
    ui->textBrowser_canData->clear();
}

void EcuWidget::onLoadResponseFromFile()
{
    auto curRow{ui->tableWidget_canData->currentRow()};
    auto filePath{QFileDialog::getOpenFileName(this,tr("Select CAN response file."),QDir::currentPath())};
    if(filePath.isEmpty())
        return;
    QFileInfo info{filePath};
    QDir::setCurrent(info.path());

    QFile responseFile{filePath};
    if(!responseFile.open(QIODevice::ReadOnly))
    {
        QMessageBox::warning(this,tr("Warning!"),tr("Open file %1 failed！！！").arg(info.fileName()));
    }

    QString fileContent{responseFile.readAll()};
    responseFile.close();
    fileContent.remove("\r\n");
    ui->tableWidget_canData->item(curRow,1)->setText(fileContent);
}

void EcuWidget::onLoadLinResponseFromFile()
{
    /*
    auto curRow{ui->tableWidget_linData->currentRow()};
    auto filePath{QFileDialog::getOpenFileName(this,tr("Select LIN response file."),QDir::currentPath())};
    if(filePath.isEmpty())
        return;
    QFileInfo info{filePath};
    QDir::setCurrent(info.path());

    QFile responseFile{filePath};
    if(!responseFile.open(QIODevice::ReadOnly))
    {
        QMessageBox::warning(this,tr("Warning!"),tr("Open file %1 failed！！！").arg(info.fileName()));
    }

    QString fileContent{responseFile.readAll()};
    responseFile.close();
    fileContent.remove("\r\n");
    ui->tableWidget_linData->item(curRow,1)->setText(fileContent);
    */
}

void EcuWidget::on_tableWidget_canData_cellDoubleClicke(int row, int column)
{
    if(mp_cellEdtorDialog==nullptr)
    {
        sawarn<<"dialog null.";
        return;
    }
    mp_cellEdtorDialog->setContent(ui->tableWidget_canData->item(row,column)->text());
    mp_cellEdtorDialog->setWindowTitle(tr("Cell(%1:%2)").arg(row).arg(column));
    auto ret{mp_cellEdtorDialog->exec()};
    if(ret==QDialog::Accepted)
    {
        ui->tableWidget_canData->item(row,column)->setText(mp_cellEdtorDialog->getContent());
    }

}

void EcuWidget::on_tableWidget_linData_cellDoubleClicke(int row, int column)
{
    /*
    if(mp_cellEdtorDialog==nullptr)
    {
        sawarn<<"dialog null.";
        return;
    }
    mp_cellEdtorDialog->setContent(ui->tableWidget_linData->item(row,column)->text());
    mp_cellEdtorDialog->setWindowTitle(tr("Cell(%1:%2)").arg(row).arg(column));
    auto ret{mp_cellEdtorDialog->exec()};
    if(ret==QDialog::Accepted)
    {
        ui->tableWidget_linData->item(row,column)->setText(mp_cellEdtorDialog->getContent());
    }
*/
}

void EcuWidget::on_checkBox_enableCanFD_clicke(bool checked)
{
    if(ui->checkBox_enableCanFD->isChecked())
    {
        auto canFdOptionRet{wbSetCanfdOption(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                             true,
                                             ui->checkBox_enableBrs->isChecked())};
        sainfo<<"brs开没开？"<<ui->checkBox_enableBrs->isChecked();
        sainfo<<"wbSetCanfdOption:"<<canFdOptionRet;
        auto enableDoCanFdRet{wbEnableDoCanCanfd(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                                 checked,
                                                 ui->comboBox_canFdDataLen->currentText().toUShort())};
        sainfo<<"wbEnableDoCanCanfd:"<<enableDoCanFdRet;
        //    auto enableCanfdBaudrate{wbSetCanDataBaudrate(ui->comboBox_curCanPort->currentText().toLatin1().data(),
        //                                                  ui->comboBox_canFdBaudrate->currentText().toULongLong())};
        //    sainfo<<"wbSetCanDataBaudrate:"<<enableCanfdBaudrate;
        setCanfdBaudrate();
    }
}

//void EcuWidget::on_checkBox_enableBrs_clicke(bool checked)
//{
//    auto canFdOptionRet{wbSetCanfdOption(ui->comboBox_curCanPort->currentText().toLatin1().data(),
//                                         ui->checkBox_enableCanFD->isChecked(),
//                                         checked)};
//    sainfo<<"wbSetCanfdOption:"<<canFdOptionRet;
//}

void EcuWidget::on_pushButton_apply_clicked()
{
    on_comboBox_curCanPort_currentIndexChange(ui->comboBox_curCanPort->currentText());
    setCanBaudrate();
    onIdChanged();
    on_checkBox_enableCanFD_clicke(ui->checkBox_enableCanFD->isChecked());
    //on_checkBox_enableBrs_clicke(ui->checkBox_enableBrs->isChecked());
    on_checkBox_canPadding_clicke();
    on_checkBox_extdID_clicke();
    on_checkBox_respExtdID_clicke();
    on_checkBox_canFlowPadding_clicke();
    on_lineEdit_STmin_textChange(ui->lineEdit_STmin->text());
    on_lineEdit_blockSize_textChange(ui->lineEdit_blockSize->text());
    //on_comboBox_canFdDataLen_currentIndexChange(ui->comboBox_canFdDataLen->currentText());
}

void EcuWidget::on_checkBox_canPadding_clicke()
{
    on_lineEdit_canPadding_textChange(ui->lineEdit_canPadding->text());
}

void EcuWidget::on_lineEdit_canPadding_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoCanReqPaddingData(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                          data,
                                          ui->checkBox_canPadding->isChecked())};
        sainfo<<"wbSetDoCanReqPaddingData:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("Padding提示！"),tr("请输入有效十六进制数字！"));
    }

}

void EcuWidget::on_lineEdit_extdID_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoCanReqExtId(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                    data,
                                    ui->checkBox_extdID->isChecked())};
        sainfo<<"wbSetDoCanReqExtId:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("发送扩展ID提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_lineEdit_respExtdID_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoCanRespExtId(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                     data,
                                     ui->checkBox_respExtdID->isChecked())};
        sainfo<<"wbSetDoCanRespExtId:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("回复扩展ID提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_checkBox_extdID_clicke()
{
    on_lineEdit_extdID_textChange(ui->lineEdit_extdID->text());
}

void EcuWidget::on_checkBox_respExtdID_clicke()
{
    on_lineEdit_respExtdID_textChange(ui->lineEdit_respExtdID->text());
}

void EcuWidget::on_lineEdit_STmin_textChange(const QString &arg1)
{
    if(arg1.isEmpty())
        return;
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoCanFlowControlSTmin(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                            data)};
        sainfo<<"wbSetDoCanFlowControlSTmin:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("STmin值提示！"),tr("请输入有效十六进制数字！"));
    }

}

void EcuWidget::on_lineEdit_blockSize_textChange(const QString &arg1)
{
    if(arg1.isEmpty())
        return;
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoCanFlowControlBlockSize(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                                data)};
        sainfo<<"wbSetDoCanFlowControlBlockSize:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("块大小值提示！"),tr("请输入有效十六进制数字！"));
    }
}
void EcuWidget::setCanBaudrate()
{
    bool ok=false;
    QString baudrateText=ui->comboBox_canBaudrate->currentText();
    wb_uint64_t baudrate=0;
    if(baudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=baudrateText.left(baudrateText.length()-1);
        long long baseBaudrate=numberString.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<wb_uint64_t>(baseBaudrate*1000);
            sabug<<"保存了吗can？"<<baudrate;
        }
    }
    else if(baudrateText.endsWith("M",Qt::CaseInsensitive))
    {
        QString numberString1=baudrateText.left(baudrateText.length()-1);
        long long baseBaudrate=numberString1.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<wb_uint64_t>(baseBaudrate*1000000);
            sabug<<"保存了吗can？"<<baudrate;
        }
    }
    auto ret{wbSetCanBaudrate(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                              baudrate)};
    sainfo<<"wbSetCanBaudrate:"<<ret;
    if(ret!=0)
    {
        QMessageBox::information(this,tr("can比特率设置提示"),tr("设置失败，请重试!"));
    }
}

void EcuWidget::setCanfdBaudrate()
{
    bool ok=false;
    QString fdbaudrateText=ui->comboBox_canFdBaudrate->currentText();
    wb_uint64_t baudrate=0;
    if(fdbaudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=fdbaudrateText.left(fdbaudrateText.length()-1);
        long long baseBaudrate=numberString.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<wb_uint64_t>(baseBaudrate*1000);
            sainfo<<"东看看："<<baudrate;
        }
    }
    else if(fdbaudrateText.endsWith("M",Qt::CaseInsensitive))
    {

        QString numberString1=fdbaudrateText.left(fdbaudrateText.length()-1);
        // 检查是否存在小数点，并处理
        int dotIndex = numberString1.indexOf('.');
        if (dotIndex != -1) {
            double baseBaudrate1=numberString1.toDouble(&ok);
            if(ok)
            {
                baudrate=static_cast<wb_uint64_t>(baseBaudrate1*1000000);
                sainfo<<"中看看："<<baudrate;
            }
        }
        else
        {
            long long baseBaudrate=numberString1.toULongLong(&ok);
            if(ok)
            {
                baudrate=static_cast<wb_uint64_t>(baseBaudrate*1000000);
                sainfo<<"西看看："<<baudrate;
            }
        }
    }
    auto ret{wbSetCanDataBaudrate(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                  baudrate)};
    //    sainfo<<"fdbaudrate"<<ret;
    if(ret!=0)
    {
        QMessageBox::information(this,tr("canfd波特率设置提示"),tr("设置失败，请重试!"));
    }
}

void EcuWidget::setLinBaudrate()
{
    QString linbaudrateText=ui->lineEdit_linBaudrate->text();
    bool ok=false;
    wb_uint16_t baudrate=0;
    if(linbaudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=linbaudrateText.left(linbaudrateText.length()-1);
        int dotIndex = numberString.indexOf('.');
        if (dotIndex != -1) {
            double baseBaudrate=numberString.toDouble(&ok);
            if(ok&&baseBaudrate>=1&&baseBaudrate<=20)
            {
                sainfo<<"baseBaudrate:"<<baseBaudrate;
                baudrate=static_cast<wb_uint16_t>(baseBaudrate*1000);
                sainfo<<"大概看看："<<baudrate;
            }
            else
            {
                QMessageBox::information(this,tr("lin波特率范围提示"),tr("请输入有效的波特率!"));
            }
        }
        else
        {
            uint16_t baseBaudrate1=numberString.toUShort(&ok,10);
            if(ok&&baseBaudrate1>=1&&baseBaudrate1<=20)
            {
                sainfo<<"baseBaudrate1:"<<baseBaudrate1;
                baudrate=static_cast<wb_uint16_t>(baseBaudrate1*1000);
                sainfo<<"baudrate呢?:"<<baudrate;
            }
            else
            {
                QMessageBox::information(this,tr("lin波特率范围提示"),tr("请输入有效的波特率!"));
            }
        }
    }
    else
    {
        baudrate=ui->lineEdit_linBaudrate->text().toUShort(&ok);

        if (!ok || baudrate < 1000 || baudrate > 20000) {
            QMessageBox::information(this,tr("lin波特率范围提示"),tr("请输入有效的波特率!"));
        }
    }
    auto ret{wbSetLinBaudrate(ui->comboBox_curLinPort->currentText().toLatin1().data(),
                              baudrate)};
    sainfo<<"br:"<<baudrate;
//            sainfo<<"lin的rate"<<ret;
    if(ret!=0)
    {
        QMessageBox::information(this,tr("lin波特率设置提示"),tr("设置失败，请重试!"));
    }
}

void EcuWidget::on_lineEdit_canFlowPadding_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoCanFlowControlPaddingData(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                                  data,
                                                  ui->checkBox_canFlowPadding->isChecked())};
        sainfo<<"wbSetDoCanFlowControlPaddingData:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("流控填充值提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_checkBox_canFlowPadding_clicke()
{
    on_lineEdit_canFlowPadding_textChange(ui->lineEdit_canFlowPadding->text());
}

void EcuWidget::on_comboBox_canFdDataLen_currentIndexChange(const QString &arg1)
{
    if(arg1.isEmpty())
        return;
    bool ok{false};
    auto data{arg1.toUShort(&ok,10)};
    if(ok)
    {
        auto ret{wbEnableDoCanCanfd(ui->comboBox_curCanPort->currentText().toLatin1().data(),
                                    true,
                                    data)};
        sainfo<<"wbEnableDoCanCanfd:"<<ret;
    }
}

void EcuWidget::setDoLinPadding(const char *chnName)
{
    auto arg1{ui->lineEdit_linPadding->text()};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        //sabug<<"chnName:"<<chnName<<"ui->checkBox_linPadding->isChecked():"<<ui->checkBox_linPadding->isChecked()<<"data:"<<data;
        auto ret1{wbSetDoLinPadding(chnName,ui->checkBox_linPadding->isChecked(),data)};
        sainfo<<"wbSetDoLinPadding:"<<ret1;
    }
    else
    {
        QMessageBox::information(this,tr("流控填充值提示！"),tr("请输入有效十六进制数！"));
    }

}

void EcuWidget::setDoLinStMin(const char *chnName)
{
    auto arg1{ui->lineEdit_linSTmin->text()};
    if(arg1.isEmpty())
        arg1="0";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoLinStMin(chnName,data)};
        sainfo<<"wbSetDoLinStMin:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("STmin值提示！"),tr("请输入有效十六进制数！"));
    }
}

void EcuWidget::setSlaveNad(const char *chnName)
{
    auto arg1{ui->lineEdit_slaveNad->text()};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{wbSetDoLinSlaveNad(chnName,data)};
        sainfo<<"wbSetDoLinSlaveNad:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("SlaveNad值提示！"),tr("请输入有效十六进制数！"));
    }
}

QStringList EcuWidget::getAvailableIP()
{
    QStringList ipv4Andipv6;
    QHostInfo hostInfo = QHostInfo::fromName(QHostInfo::localHostName());
    if (hostInfo.addresses().isEmpty())
    {
        sawarn << "No addresses found";
    }
    else
    {
        foreach (QHostAddress addr, hostInfo.addresses())
        {
            if ((addr.protocol() == QAbstractSocket::IPv4Protocol)&&addr.isGlobal())
            {
                ipv4Andipv6.append(addr.toString());
            }
        }
        foreach (QHostAddress addr, hostInfo.addresses())
        {

            if ((addr.protocol() == QAbstractSocket::IPv6Protocol))
            {
                ipv4Andipv6.append(addr.toString());
            }
        }
    }
    //sabug<<"ipv4Andipv6:"<<ipv4Andipv6;
    return ipv4Andipv6;
}

void EcuWidget::on_tableWidget_ipData_cellDoubleClicke(int row, int column)
{
    /*
    if(mp_cellEdtorDialog==nullptr)
    {
        sawarn<<"dialog null.";
        return;
    }
    mp_cellEdtorDialog->setContent(ui->tableWidget_ipData->item(row,column)->text());
    mp_cellEdtorDialog->setWindowTitle(tr("Cell(%1:%2)").arg(row).arg(column));
    auto ret{mp_cellEdtorDialog->exec()};
    if(ret==QDialog::Accepted)
    {
        ui->tableWidget_ipData->item(row,column)->setText(mp_cellEdtorDialog->getContent());
    }
    */
}

void EcuWidget::on_pushButton_clearLinRecv_clicked()
{
    ui->textBrowser_canData->clear();
}

void EcuWidget::on_pushButton_linApply_clicked()
{
    const auto chnName{ui->comboBox_curLinPort->currentText().toLatin1()};
    on_comboBox_curLinPort_currentIndexChange(ui->comboBox_curLinPort->currentText());
    setLinBaudrate();
    auto openRet{wbOpenLinChn(chnName.data(),1000)};
    sainfo<<"wbOpenLinChn:"<<openRet;
    auto ret{wbEnableDoLin(chnName.data(),true)};
    sainfo<<"wbEnableDoLin:"<<ret;
    auto openRet0{wbOpenLinChn(chnName.data(),1000)};
    sainfo<<"wbOpenLinChn:"<<openRet0;
    auto ret0{wbSetDoLinMode(chnName.data(),ui->radioButton_slave->isChecked())};//slave mode
    sainfo<<"wbSetDoLinMode:"<<ret0;
    setDoLinPadding(chnName.data());
    setDoLinStMin(chnName.data());
    setSlaveNad(chnName.data());
}

void EcuWidget::on_CanfdcheckboxClicked()
{
    if(ui->checkBox_enableCanFD->isChecked()==true)
    {
        ui->checkBox_enableBrs->setEnabled(true);
        ui->comboBox_canFdBaudrate->setEnabled(true);
        ui->comboBox_canFdDataLen->setEnabled(true);
        ui->label_19->setEnabled(true);
        ui->label->setEnabled(true);
    }
    else
    {
        ui->checkBox_enableBrs->setEnabled(false);
        ui->comboBox_canFdBaudrate->setEnabled(false);
        ui->comboBox_canFdDataLen->setEnabled(false);
        ui->label_19->setEnabled(false);
        ui->label->setEnabled(false);
    }
}

void EcuWidget::onLoadIpResponseFromFile()
{
    /*
    auto curRow{ui->tableWidget_ipData->currentRow()};
    auto filePath{QFileDialog::getOpenFileName(this,tr("Select IP response file."),QDir::currentPath())};
    if(filePath.isEmpty())
        return;
    QFileInfo info{filePath};
    QDir::setCurrent(info.path());

    QFile responseFile{filePath};
    if(!responseFile.open(QIODevice::ReadOnly))
    {
        QMessageBox::warning(this,tr("Warning!"),tr("Open file %1 failed！！！").arg(info.fileName()));
    }

    QString fileContent{responseFile.readAll()};
    responseFile.close();
    fileContent.remove("\r\n");
    ui->tableWidget_ipData->item(curRow,1)->setText(fileContent);
    */
}


void EcuWidget::onUdpReadyRead()
{
    auto datagram{m_udpSocket.receiveDatagram(10*1024)};
    auto data{datagram.data()};
    ++m_canMessageCount;
    if(m_canMessageCount>MAX_LOG_COUNT)
    {
        m_canMessageCount=0;
        ui->textBrowser_canData->clear();
    }
    ui->textBrowser_canData->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+data.toHex(' '));
    auto&& senderIP{datagram.senderAddress()};
    auto&& senderPort{datagram.senderPort()};

    if(data.length()<8)
    {
        QString formatErrorStr{"02FD000000000100"};
        auto formatErrorArray{QByteArray::fromHex(formatErrorStr.toLatin1())};
        auto sendNum{m_udpSocket.writeDatagram(formatErrorArray,senderIP,senderPort)};
        if(sendNum==formatErrorArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+formatErrorArray.toHex(' ')+'\n');
        }
        sawarn<<"Frame length wrong.";
        return;
    }
    if(data[1]!=(char)(~data[0]))
    {
        QString formatErrorStr{"02FD000000000100"};
        auto formatErrorArray{QByteArray::fromHex(formatErrorStr.toLatin1())};
        auto sendNum{m_udpSocket.writeDatagram(formatErrorArray,senderIP,senderPort)};
        if(sendNum==formatErrorArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+formatErrorArray.toHex(' ')+'\n');
        }
        sawarn<<"Wrong protocol header.";
        return;
    }
    auto &&frameType{data.mid(2,2)};
    QDataStream in{frameType};
    quint16 frameTypeUint{256};
    in>>frameTypeUint;
    if(!isAvailableFrameType(frameTypeUint))
    {
        QString unknowFrameTypeStr{"02FD000000000101"};
        auto unknowFrameTypeArray{QByteArray::fromHex(unknowFrameTypeStr.toLatin1())};
        auto sendNum{m_udpSocket.writeDatagram(unknowFrameTypeArray,senderIP,senderPort)};
        if(sendNum==unknowFrameTypeArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+unknowFrameTypeArray.toHex(' ')+'\n');
        }
        sawarn<<"unknow frame type.";
        return ;
    }
    switch (frameTypeUint)
    {
        case (quint16)FrameType::EidType:
        {
            auto myEid{QByteArray::fromHex(ui->lineEdit_eid->text().toLatin1())};
            if(myEid!=data.right(6))
            {
                sainfo<<"Get unknow EID.";
                return;
            }
            break;
        }
        case (quint16)FrameType::VinType:
        {
            auto myVin{QByteArray::fromHex(ui->textEdit_vin->toPlainText().toLatin1())};
            if(myVin!=data.right(17))
            {
                sainfo<<"Get unknow VIN.";
                return;
            }
            break;
        }
        case (quint16)FrameType::NodeType:
        {
            QString response{"02FD400200000003010101"};
            auto respArray{QByteArray::fromHex(response.toLatin1())};
            auto sendNum{m_udpSocket.writeDatagram(respArray,datagram.senderAddress(),datagram.senderPort())};
            if(sendNum==respArray.length())
            {
                ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+respArray.toHex(' ')+'\n');
            }
            break;
        }
        case (quint16)FrameType::DiagnosticPowerMode:
        {
            QString response{"02FD40040000000101"};
            auto respArray{QByteArray::fromHex(response.toLatin1())};
            auto sendNum{m_udpSocket.writeDatagram(respArray,datagram.senderAddress(),datagram.senderPort())};
            if(sendNum==respArray.length())
            {
                ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+respArray.toHex(' ')+'\n');
            }
            break;
        }
        default:
        {
        }
    }
    auto response{QByteArray::fromHex("02fd000400000020")};
    auto vin{ui->textEdit_vin->toPlainText()};
    vin.remove('\n');
    response.append(vin);
    response.append(QByteArray::fromHex(ui->lineEdit_sourceAddress->text().toLatin1()));
    response.append(QByteArray::fromHex(ui->lineEdit_eid->text().toLatin1()));
    response.append(QByteArray::fromHex(ui->lineEdit_gid->text().toLatin1()));
    response.append(QByteArray::fromHex(ui->lineEdit_furtherAction->text().toLatin1()));
    //sabug<<"response:"<<response;
    auto sendNum{m_udpSocket.writeDatagram(response,datagram.senderAddress(),datagram.senderPort())};
    if(sendNum==response.length())
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
    }
}

void EcuWidget::onTcpReadyRead()
{
    auto data{m_tcpSocket->readAll()};
    ++m_canMessageCount;
    if(m_canMessageCount>MAX_LOG_COUNT)
    {
        m_canMessageCount=0;
        ui->textBrowser_canData->clear();
    }
    ui->textBrowser_canData->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+data.toHex(' '));
    //    if(!isHeaderRight(data))
    //    {
    //        sawarn<<"Ivalid header.";
    //        return;
    //    }
    auto &&frameType{data.mid(2,2)};
    QString frameTypeStr{frameType.toHex()};
    QDataStream in{frameType};
    quint16 frameTypeUint{256};
    in>>frameTypeUint;
    switch (frameTypeUint)
    {
        case (quint16)FrameType::ActivityType:
        {
            //sabug<<"ActivityType";
            activateResponse(data);
            break;
        }
        case (quint16)FrameType::ActivityResponse:
        {
            //sabug<<"ActivityResponse";
            break;
        }
        case (quint16)FrameType::OnlineType:
        {
            onlineResponse(data);
            //sabug<<"OnlineType";
            break;
        }
        case (quint16)FrameType::OnlineResponseType:
        {
            //sabug<<"OnlineResponseType";
            break;
        }
        case (quint16)FrameType::DiagnosticSessionControl:
        {
            diagnosticResponse(data);
            break;
        }

        default:
        {
            //sabug<<"default";
        }
    }
}

void EcuWidget::onTcpSocketStatusChanged(QAbstractSocket::SocketState socketState)
{
    if(socketState==QAbstractSocket::UnconnectedState)
    {
        ui->label_connectedIP->setText(tr("Listening..."));
    }
}

void EcuWidget::activateResponse(const QByteArray& frame)
{
    auto &&externalSA{frame.mid(8,2)};
    QDataStream externalSaIn{externalSA};
    quint16 externalSaInt{256};
    externalSaIn>>externalSaInt;

    auto response{QByteArray::fromHex("02fd000600000009")};
    response.append(externalSA);//external SA
    response.append(QByteArray::fromHex(ui->lineEdit_sourceAddress->text().toLatin1()));

    if(externalSaInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        response.append(QByteArray::fromHex(QString("00ffffffff").toLatin1()));
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
        m_tcpSocket->disconnectFromHost();
    }
    else if(externalSaInt==ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        response.append(QByteArray::fromHex(QString("10ffffffff").toLatin1()));
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
    }
}

bool EcuWidget::checkAddress(const QByteArray &frame)
{
    auto &&externalSA{frame.mid(8,2)};
    QDataStream in0{externalSA};
    quint16 externalSAInt{256};
    in0>>externalSAInt;

    auto &&externalTA{frame.mid(8,2)};
    QDataStream in1{externalTA};
    quint16 externalTAInt{256};
    in0>>externalTAInt;

    if(externalSAInt!=ui->lineEdit_sourceAddress->text().toUInt(nullptr,16))
    {
        return false;
    }
    if(externalTAInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        return false;
    }
    return true;
}

void EcuWidget::onlineResponse(const QByteArray& frame)
{
    auto &&externalSA{frame.mid(8,2)};
    QDataStream externalSaIn{externalSA};
    quint16 externalSaInt{256};
    externalSaIn>>externalSaInt;

    if(externalSaInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        auto response{QByteArray::fromHex("02fd00060000000900ffffffff")};
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
        m_tcpSocket->disconnectFromHost();
    }
    else if(externalSaInt==ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        QString respStr{"02FD000800000002"+ui->lineEdit_sourceAddress->text()};
        auto response{QByteArray::fromHex(respStr.toLatin1())};
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
    }
}

void EcuWidget::diagnosticResponse(const QByteArray &frame)
{
    auto &&frameType{frame.mid(2,2)};
    QString diagnosticID{frame.mid(12).toHex()};
    QDataStream in{frameType};
    quint16 frameTypeUint{256};
    in>>frameTypeUint;

    auto &&externalSA{frame.mid(8,2)};
    QDataStream in0{externalSA};
    quint16 externalSAInt{256};
    in0>>externalSAInt;

    auto &&externalTA{frame.mid(10,2)};
    QDataStream in1{externalTA};
    quint16 externalTAInt{256};
    in1>>externalTAInt;
    QString ackCode;
    if(externalSAInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        ackCode="02";
    }
    else if(externalTAInt!=ui->lineEdit_sourceAddress->text().toUInt(nullptr,16))
    {
        ackCode="03";
    }
    else if(m_ipResponseDataHash.keys().contains(diagnosticID))
    {
        ackCode="00";
    }
    else
    {
        ackCode="06";
    }
    if(m_ipResponseDataHash.keys().contains(diagnosticID)&&ackCode=="00")
    {
        auto response{QByteArray::fromHex("02fd8002")};
        auto userDataStr{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+ackCode};
        auto userData{QByteArray::fromHex(userDataStr.toLatin1())};
        QDataStream out{&response,QIODevice::Append};//***
        out<<userData;
        //sabug<<"response:"<<response;
        auto sendNum{m_tcpSocket->write(response)};
        m_tcpSocket->flush();
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' '));
        }
        auto response0{QByteArray::fromHex("02fd8002")};
        auto userDataStr0{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+m_ipResponseDataHash[diagnosticID]};
        auto userData0{QByteArray::fromHex(userDataStr0.toLatin1())};
        QDataStream out0{&response0,QIODevice::Append};//***
        out0<<userData0;
        //sabug<<"response0:"<<response0;
        auto sendNum0{m_tcpSocket->write(response0)};
        m_tcpSocket->flush();
        if(sendNum0==response0.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response0.toHex(' ')+'\n');
        }
    }
    else
    {
        auto response{QByteArray::fromHex("02fd8003")};
        auto userDataStr{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+ackCode};
        auto userData{QByteArray::fromHex(userDataStr.toLatin1())};
        QDataStream out{&response,QIODevice::Append};
        out<<userData;
        //sabug<<"response:"<<response;
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
    }
    //sabug<<"m_tcpSocket->peerAddress():"<<m_tcpSocket->peerAddress();
    //sabug<<"m_tcpSocket->peerPort():"<<m_tcpSocket->peerPort();
}

void EcuWidget::onNewConnection()
{
    m_tcpSocket=m_tcpServer.nextPendingConnection();
    connect(m_tcpSocket,&QTcpSocket::readyRead,this,&EcuWidget::onTcpReadyRead);
    connect(m_tcpSocket,&QTcpSocket::stateChanged,this,&EcuWidget::onTcpSocketStatusChanged);
    ui->label_connectedIP->setText(tr("Connected IP:")+m_tcpSocket->peerAddress().toString());
    ////sabug<<"new connection";
}

void EcuWidget::on_tableWidget_ipData_cellChanged(int row, int column)
{
    /*
    Q_UNUSED(row);
    Q_UNUSED(column);
    m_ipResponseDataHash.clear();
    for(int i{0};i<ui->tableWidget_ipData->rowCount();++i)
    {
        if((ui->tableWidget_ipData->item(i,0)==nullptr)||(ui->tableWidget_ipData->item(i,1)==nullptr))
            continue;
        auto item0{ui->tableWidget_ipData->item(i,0)->text()};
        auto item1{ui->tableWidget_ipData->item(i,1)->text()};
        item0.remove(' ');
        item0.remove(' ');
        if(item0.isEmpty()||item1.isEmpty())
            continue;
        m_ipResponseDataHash[item0]=item1;
    }
    */
}

void EcuWidget::on_tableWidget_ipData_customContextMenuRequested(const QPoint &pos)
{
    /*
    auto item{ui->tableWidget_ipData->itemAt(pos)};
    if(item==nullptr)
    {
        return;
    }
    QMenu menu{ui->tableWidget_ipData};
    auto removeItemAction{new QAction{tr("Delete row"),ui->tableWidget_ipData}};
    menu.addAction(removeItemAction);
    connect(removeItemAction,&QAction::triggered,[&](){
        ui->tableWidget_ipData->removeRow(item->row());
        on_tableWidget_ipData_cellChanged(0,0);});

    auto editItemAction{new QAction{tr("Edit"),ui->tableWidget_ipData}};
    menu.addAction(editItemAction);
    connect(editItemAction,&QAction::triggered,[&](){
        on_tableWidget_ipData_cellDoubleClicke(item->row(),item->column());
    });
    menu.exec(QCursor::pos());
    */
}

bool EcuWidget::isHeaderRight(const QByteArray &data)
{
    if(data.length()<8)
    {
        sawarn<<"Frame length wrong.";
        return false;
    }
    if(data[1]!=(char)(~data[0]))
    {
        sawarn<<"Wrong protocol header.";
        return false;
    }
    auto &&frameType{data.mid(2,2)};
    QDataStream in{frameType};
    quint16 frameTypeUint{256};
    in>>frameTypeUint;
    if(!isAvailableFrameType(frameTypeUint))
    {
        sawarn<<"Wrong frame type.";
        return false;
    }
    return true;
}

bool EcuWidget::isAvailableFrameType(const quint16 &frameType)
{

    switch (frameType)
    {
        case (quint16)FrameType::DenyType:
        {
            //sabug<<"DenyType";
            return true;
        }
        case (quint16)FrameType::IdentifyType:
        {
            //sabug<<"IdentifyType";
            return true;
        }
        case (quint16)FrameType::EidType:
        {
            //sabug<<"EidType";
            return true;
        }
        case (quint16)FrameType::VinType:
        {
            //sabug<<"VinType";
            return true;
        }
        case (quint16)FrameType::VResponseType:
        {
            //sabug<<"VResponseType";
            return true;
        }
        case (quint16)FrameType::ActivityType:
        {
            //sabug<<"ActivityType";
            return true;
        }
        case (quint16)FrameType::ActivityResponse:
        {
            //sabug<<"ActivityResponse";
            return true;
        }
        case (quint16)FrameType::OnlineType:
        {
            //sabug<<"OnlineType";
            return true;
        }
        case (quint16)FrameType::OnlineResponseType:
        {
            //sabug<<"OnlineResponseType";
            return true;
        }
        case (quint16)FrameType::DiagnosticSessionControl:
        {
            //sabug<<"DiagnosticSessionControl";
            return true;
        }


        default:
        {
            //sabug<<"default";
            return false;
        }
    }

}

void EcuWidget::on_pushButton_addNewIpResponse_clicked()
{
    /*
    ui->tableWidget_ipData->insertRow(ui->tableWidget_ipData->rowCount());

    QString defaultRequestDada{tr("1001")};
    auto column0item{new QTableWidgetItem{defaultRequestDada}};
    ui->tableWidget_ipData->setItem(ui->tableWidget_ipData->rowCount()-1,0,column0item);
    QString defaultResponseDada{tr("2233")};
    auto column1item{new QTableWidgetItem{defaultResponseDada}};
    ui->tableWidget_ipData->setItem(ui->tableWidget_ipData->rowCount()-1,1,column1item);

    auto selectFileBtn{new QPushButton{tr("打开文件")}};
    connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadIpResponseFromFile);
    ui->tableWidget_ipData->setCellWidget(ui->tableWidget_ipData->rowCount()-1,2,selectFileBtn);
    */
}

void EcuWidget::on_pushButton_clearIpRecv_clicked()
{
    ui->textBrowser_canData->clear();
}

void EcuWidget::on_pushButton_listen_clicked(bool checked)
{
    if(checked)
    {
        if (!m_udpSocket.bind(QHostAddress{ui->comboBox_curIP->currentText()}, ui->lineEdit_port->text().toUInt()))
        {
            QMessageBox::information(this,tr("Listen Information"),tr("Bind UDP port 13400 failed.\n")+m_udpSocket.errorString());
            ui->pushButton_listen->setChecked(false);
            return;
        }
        if (!m_tcpServer.listen(QHostAddress{ui->comboBox_curIP->currentText()}, ui->lineEdit_port->text().toUInt()))
        {
            QMessageBox::information(this,tr("Listen Information"),tr("Listen TCP port 13400 failed.\n")+m_tcpServer.errorString());
            ui->pushButton_listen->setChecked(false);
            return;
        }
        ui->label_connectedIP->setText(tr("Listening..."));
        ui->comboBox_curIP->setEnabled(false);
        ui->lineEdit_port->setEnabled(false);
    }
    else
    {
        m_udpSocket.disconnectFromHost();
        m_tcpServer.close();
        if(m_tcpSocket!=nullptr)
        {
            m_tcpSocket->disconnectFromHost();
            delete m_tcpSocket;
        }
        ui->label_connectedIP->setText(tr("Stoped."));
        ui->comboBox_curIP->setEnabled(true);
        ui->lineEdit_port->setEnabled(true);
    }
}

void EcuWidget::on_lineEdit_sourceAddress_editingFinished()
{
    QString tmp=ui->lineEdit_sourceAddress->text();
    while(tmp.length()<4)
    {
        tmp.prepend('0');
    }
    ui->lineEdit_sourceAddress->setText(tmp);
}

void EcuWidget::on_lineEdit_targetAddress_editingFinished()
{
    QString tmp=ui->lineEdit_targetAddress->text();
    while(tmp.length()<4)
    {
        tmp.prepend('0');
    }
    ui->lineEdit_targetAddress->setText(tmp);
}

void EcuWidget::on_lineEdit_furtherAction_editingFinished()
{
    QString tmp=ui->lineEdit_furtherAction->text();
    while(tmp.length()<2)
    {
        tmp.prepend('0');
    }
    ui->lineEdit_furtherAction->setText(tmp);
}

void EcuWidget::on_lineEdit_eid_editingFinished()
{
   if(ui->lineEdit_eid->text().length()<12)
   {
       QMessageBox::information(this,tr("EID information"),tr("EID too Short!!!"));
   }
}

void EcuWidget::on_lineEdit_gid_editingFinished()
{
    if(ui->lineEdit_gid->text().length()<12)
    {
        QMessageBox::information(this,tr("GID information"),tr("GID too Short!!!"));
    }
}


