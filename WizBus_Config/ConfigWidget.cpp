#include"ConfigWidget.h"
#include"lasaLog.h"
#include"ui_ConfigWidget.h"
#include"wizbus_devsetting.h"
#include"wizbus_types.h"
#include"wizbus_error.h"
#include"wizbus_ethernet.h"
#include<QApplication>
#include<QMessageBox>
#include<QTimer>

ConfigWidget::ConfigWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ConfigWidget),
    mp_hashEditor{new EditHashDialog{this}},
    mp_setting{new QSettings{QApplication::applicationDirPath()+"/setting.ini",QSettings::IniFormat,this}}
{
    ui->setupUi(this);
    setWindowTitle(tr("WizBus_Config"));
    initUI();
    initApp();
    if(ui->tabWidget->currentIndex()==1)
    {
        QTimer::singleShot(10,[&](){on_pushButton_gatewayRefresh_clicked();});
    }
}

ConfigWidget::~ConfigWidget()
{
    saveSettings();
    delete mp_setting;
    delete mp_hashEditor;
    delete ui;
}

void ConfigWidget::on_pushButton_refresh_clicked()
{
    ui->pushButton_refresh->setEnabled(false);
    getName();
    getSerialNumb();
    getMac();
    getModel();
    getCustom();
    getFunctions();
    ui->pushButton_refresh->setEnabled(true);
}

void ConfigWidget::initUI()
{
    m_macLineEditList.append(ui->lineEdit_mac0);
    m_macLineEditList.append(ui->lineEdit_mac1);
    m_macLineEditList.append(ui->lineEdit_mac2);
    m_macLineEditList.append(ui->lineEdit_mac3);
    m_macLineEditList.append(ui->lineEdit_mac4);
    m_macLineEditList.append(ui->lineEdit_mac5);
    foreach(auto item,m_macLineEditList)
    {
        item->setValidator(new QRegExpValidator(QRegExp("([0-9A-Fa-f]{2})"),item));
    }
}

void ConfigWidget::initApp()
{
    m_modelHash=mp_setting->value("m_modelHash").toHash();
    ui->comboBox_model->clear();
    ui->comboBox_model->addItems(m_modelHash.keys());
    m_customHash=mp_setting->value("m_customHash").toHash();
    ui->comboBox_custom->clear();
    ui->comboBox_custom->addItems(m_customHash.keys());

    ui->comboBox_serialNumb->setCurrentText(mp_setting->value("comboBox_serialNumb","").toString());
    ui->comboBox_name->setCurrentText(mp_setting->value("comboBox_name","").toString());
    setMac2UI(mp_setting->value("mac","").toString().split('-'));
    ui->comboBox_model->setCurrentText(mp_setting->value("comboBox_model","").toString());
    ui->comboBox_custom->setCurrentText(mp_setting->value("comboBox_custom","").toString());
    if(mp_setting->value("isAR",true).toBool())
    {
        ui->radioButton_ar->setChecked(true);
    }
    else
    {
        ui->radioButton_pro->setChecked(true);
    }

    mp_hashEditor->resize(mp_setting->value("editorSize").toSize());
    ui->tabWidget->setCurrentIndex(mp_setting->value("tabWidgetCurIndex",0).toInt());
}

void ConfigWidget::saveSettings()
{
    mp_setting->setValue("m_modelHash",m_modelHash);
    mp_setting->setValue("m_customHash",m_customHash);
    mp_setting->setValue("comboBox_serialNumb",ui->comboBox_serialNumb->currentText());
    mp_setting->setValue("comboBox_name",ui->comboBox_name->currentText());
    mp_setting->setValue("mac",getMacFromUI());
    mp_setting->setValue("comboBox_model",ui->comboBox_model->currentText());
    mp_setting->setValue("comboBox_custom",ui->comboBox_custom->currentText());
    mp_setting->setValue("isAR",ui->radioButton_ar->isChecked());
    mp_setting->setValue("editorSize",mp_hashEditor->size());
    mp_setting->setValue("tabWidgetCurIndex",ui->tabWidget->currentIndex());
}

bool ConfigWidget::getName()
{
    wb_int8_t callbackArray[ARRAY_LEN]{0};
    wb_uint16_t arrayLen{ARRAY_LEN};
    auto ret{wbGetDevNames(callbackArray,arrayLen)};
    if(ret!=SUCCESS)
    {
        sawarn<<"wbGetDevNames:"<<ret;
        ui->comboBox_name->setCurrentText("");
        //QMessageBox::information(this,tr("Apply information"),tr("Get device name failed.\nReturn code %1").arg(ret));
        return false;
    }
    QString resp{callbackArray};
    auto nameList=resp.split(',');
    auto curName=ui->comboBox_name->currentText();
    ui->comboBox_name->clear();
    ui->comboBox_name->addItems(nameList);
    if(nameList.length()>0)
    {
        if(nameList.contains(curName))
        {
            ui->comboBox_name->setCurrentText(curName);
        }
        else
        {
            ui->comboBox_name->setCurrentText(nameList[0]);
        }

    }
    return true;
}

bool ConfigWidget::getSerialNumb()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xa5);
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    if(ret!=SUCCESS)
    {
        sawarn<<"getSerialNumb:"<<ret;
        ui->comboBox_serialNumb->setCurrentText("");
        //QMessageBox::information(this,tr("Refresh information"),tr("Get serial number failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    ui->comboBox_serialNumb->setCurrentText(resp);
    return true;
}

bool ConfigWidget::getMac()
{
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint8_t arrayLen{ARRAY_LEN};
    auto ret{wbGetMacAddr(ui->comboBox_name->currentText().toLatin1().data(),
                          callbackArray,&arrayLen)};
    if(ret!=SUCCESS)
    {
        sawarn<<"getMac:"<<ret;
        QStringList resp;
        setMac2UI(resp);
        //QMessageBox::information(this,tr("Refresh information"),tr("Get mac failed.\nReturn code %1").arg(ret));
        return false;
    }
    QStringList resp;
    for(int i{0};i!=arrayLen;++i)
    {
        resp.append(QString::number(callbackArray[i],16));
    }
    sainfo<<"resp:"<<resp;
    setMac2UI(resp);
    return true;
}

bool ConfigWidget::getModel()
{
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint8_t arrayLen{ARRAY_LEN};
    auto ret{wbGetModelName(ui->comboBox_name->currentText().toLatin1().data(),
                            callbackArray,&arrayLen)};
    if(ret!=SUCCESS)
    {
        sawarn<<"wbGetModelName:"<<ret;
        ui->comboBox_model->setCurrentText("");
        //QMessageBox::information(this,tr("Refresh information"),tr("Get model number failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,arrayLen};
    sabug<<"resp:"<<resp;
    if(resp.isEmpty())
    {
        ui->comboBox_model->setCurrentText("");
        return true;
    }
    if(m_modelHash.values().contains(resp))
    {
        ui->comboBox_model->setCurrentText(m_modelHash.key(resp));
    }
    else
    {
        QString respStr=QString::number(resp.toUInt(nullptr,16),16);
        QString modelName=tr("Unknow")+respStr;
        m_modelHash[modelName]=respStr;
        ui->comboBox_model->clear();
        ui->comboBox_model->addItems(m_modelHash.keys());
        ui->comboBox_model->setCurrentText(m_modelHash.key(resp));
    }
    return true;
}

bool ConfigWidget::getCustom()
{
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint8_t arrayLen{ARRAY_LEN};
    auto ret{wbGetCustomName(ui->comboBox_name->currentText().toLatin1().data(),
                             callbackArray,&arrayLen)};
    if(ret!=SUCCESS)
    {
        sawarn<<"wbGetCustomName:"<<ret;
        ui->comboBox_custom->setCurrentText("");
        //QMessageBox::information(this,tr("Refresh information"),tr("Get custom failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,arrayLen};
    QString respStr(resp);
    if(resp.isEmpty())
    {
        ui->comboBox_custom->setCurrentText("");
        return true;
    }
    if(m_customHash.values().contains(resp))
    {
        ui->comboBox_custom->setCurrentText(m_customHash.key(resp));
    }
    else
    {
        QString respStr=QString::number(resp.toUInt(nullptr,16),16);

        QString modelName=tr("Unknow")+respStr;
        ui->comboBox_custom->setCurrentText(modelName);
    }
    return true;
}

bool ConfigWidget::getFunctions()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb8);
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    if(ret!=SUCCESS)
    {
        sawarn<<"getFunctions:"<<ret;
        ui->radioButton_failed->setChecked(true);
        //QMessageBox::information(this,tr("Refresh information"),tr("Get functions failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sabug<<"resp:"<<resp;
    if(resp.isEmpty())
    {
        ui->radioButton_failed->setChecked(true);
        return true;
    }
    if(resp=="ffff")
    {
        ui->radioButton_ar->setChecked(true);
    }
    else
    {
        ui->radioButton_pro->setChecked(true);
    }
    return true;
}

bool ConfigWidget::setName()
{
    wb_int8_t callbackArray0[ARRAY_LEN]{0};
    wb_uint16_t arrayLen0{ARRAY_LEN};
    auto ret0{wbGetDevNames(callbackArray0,arrayLen0)};
    sainfo<<"wbGetDevNames:"<<ret0;
    if(ret0!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Get device name failed.\nReturn code %1").arg(ret0));
        return false;
    }
    QString resp0{callbackArray0};
    sainfo<<"resp:"<<resp0;
    if(resp0.isEmpty())
        return true;
    auto lastName{resp0};

    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb7);
    foreach(auto const& item,ui->comboBox_name->currentText())
    {
        cmd.append(item.toLatin1());
    }
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(lastName.toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    sainfo<<"setName:"<<ret;
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Set name failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;

    getName();
    return true;
}

bool ConfigWidget::setSerialNumb()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xa6);
    foreach(auto const& item,ui->comboBox_serialNumb->currentText())
    {
        cmd.append(item.toLatin1());
    }
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    sainfo<<"setSerialNumb:"<<ret;
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Set serial number failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    return true;
}

bool ConfigWidget::setMac()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb1);
    foreach(auto const& item,m_macLineEditList)
    {
        cmd.append(item->text().toUShort(nullptr,16));
    }
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    sainfo<<"setMac:"<<ret;
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Set mac failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    return true;
}

bool ConfigWidget::setModel()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb3);
    if(!m_modelHash.keys().contains(ui->comboBox_model->currentText()))
        return false;
    foreach(auto const& item,m_modelHash.value(ui->comboBox_model->currentText()).toString())
    {
        cmd.append(item.toLatin1());
    }
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    sainfo<<"setModel:"<<ret;
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Set model failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    return true;
}

bool ConfigWidget::setCustom()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb5);
    if(!m_customHash.keys().contains(ui->comboBox_custom->currentText()))
        return false;
    foreach(auto const& item,m_customHash.value(ui->comboBox_custom->currentText()).toString())
    {
        cmd.append(item.toLatin1());
    }
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    sainfo<<"setCustom:"<<ret;
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Set custom failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    return true;
}

bool ConfigWidget::setFunctions()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb9);
    QString funcStr;
    if(ui->radioButton_ar->isChecked())
    {
        funcStr="ffff";
    }
    else
    {
        funcStr="0001";
    }
    foreach(auto const& item,funcStr)
    {
        cmd.append(item.toLatin1());
    }
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint32_t arrayLen{ARRAY_LEN};
    auto ret{wbSendCommandWaitResponse(ui->comboBox_name->currentText().toLatin1().data(),
                                       (wb_uint8_t*)cmd.data(),
                                       cmd.size(),
                                       callbackArray,
                                       &arrayLen,
                                       1000)};
    sainfo<<"setFunctions:"<<ret;
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Apply information"),tr("Set functions failed.\nReturn code %1").arg(ret));
        return false;
    }
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    return true;
}

void ConfigWidget::setMac2UI(const QStringList &macAddr)
{
    if(macAddr.isEmpty())
    {
        foreach(auto &lineEditItem,m_macLineEditList)
        {
            lineEditItem->clear();
        }
        return;
    }

    for(int i{0};i!=macAddr.length();++i)
    {
        m_macLineEditList[i]->setText(macAddr[i]);
    }
}

QString ConfigWidget::getMacFromUI()
{
    QString mac;
    foreach(auto const& item,m_macLineEditList)
    {

        mac.append(item->text()+'-');
    }
    mac.chop(1);
    return mac;
}

void ConfigWidget::on_pushButton_apply_clicked()
{
    ui->pushButton_apply->setEnabled(false);
    bool isSuccess=false;
    isSuccess=setName();
    if(!isSuccess)
    {
        ui->pushButton_refresh->setEnabled(true);
        return;
    }

    isSuccess=setSerialNumb();
    if(!isSuccess)
    {
        ui->pushButton_refresh->setEnabled(true);
        return;
    }
    isSuccess=setMac();
    if(!isSuccess)
    {
        ui->pushButton_refresh->setEnabled(true);
        return;
    }
    isSuccess=setModel();
    if(!isSuccess)
    {
        ui->pushButton_refresh->setEnabled(true);
        return;
    }
    isSuccess=setCustom();
    if(!isSuccess)
    {
        ui->pushButton_refresh->setEnabled(true);
        return;
    }
    setFunctions();
    ui->pushButton_apply->setEnabled(true);
}

void ConfigWidget::on_pushButton_editModel_clicked()
{
    mp_hashEditor->clearData();
    mp_hashEditor->setWindowTitle(tr("Model"));
    mp_hashEditor->setData(m_modelHash);
    auto ret{mp_hashEditor->exec()};
    if(ret==QDialog::Accepted)
    {
        m_modelHash=mp_hashEditor->getData();
        mp_setting->setValue("m_modelHash",m_modelHash);
        ui->comboBox_model->clear();
        ui->comboBox_model->addItems(m_modelHash.keys());
    }
    mp_setting->setValue("editorSize",mp_hashEditor->size());
}

void ConfigWidget::on_pushButton_editCustom_clicked()
{
    mp_hashEditor->clearData();
    mp_hashEditor->setWindowTitle(tr("Custom"));
    mp_hashEditor->setData(m_customHash);
    auto ret{mp_hashEditor->exec()};
    if(ret==QDialog::Accepted)
    {
        m_customHash=mp_hashEditor->getData();
        mp_setting->setValue("m_customHash",m_customHash);
        ui->comboBox_custom->clear();
        ui->comboBox_custom->addItems(m_customHash.keys());
    }
    mp_setting->setValue("editorSize",mp_hashEditor->size());
}

void ConfigWidget::on_lineEdit_mac0_textChanged(const QString &arg1)
{
    if(arg1.length()>=2)
    {
        ui->lineEdit_mac1->setFocus();
    }
}

void ConfigWidget::on_lineEdit_mac1_textChanged(const QString &arg1)
{
    if(arg1.length()>=2)
    {
        ui->lineEdit_mac2->setFocus();
    }
}

void ConfigWidget::on_lineEdit_mac2_textChanged(const QString &arg1)
{
    if(arg1.length()>=2)
    {
        ui->lineEdit_mac3->setFocus();
    }
}

void ConfigWidget::on_lineEdit_mac3_textChanged(const QString &arg1)
{
    if(arg1.length()>=2)
    {
        ui->lineEdit_mac4->setFocus();
    }
}

void ConfigWidget::on_lineEdit_mac4_textChanged(const QString &arg1)
{
    if(arg1.length()>=2)
    {
        ui->lineEdit_mac5->setFocus();
    }
}

void ConfigWidget::on_lineEdit_mac5_textChanged(const QString &arg1)
{
    if(arg1.length()>=2)
    {
        ui->lineEdit_mac0->setFocus();
    }
}

void ConfigWidget::initEthernet()
{
    wb_int8_t chNames[1000]{0};
    wb_uint16_t len{1000};
    auto ret=wbGetAvaliableEthChns(chNames,len);
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Ethernet information"),tr("Get ethernet channel names failed.\nError code %1").arg(ret));
        return;
    }
    QString chNamesStr(chNames);
    if(chNamesStr.isEmpty())
    {
        QMessageBox::information(this,tr("Ethernet information"),tr("None avaliable channel."));
        return;
    }
    auto chNameList=chNamesStr.split(',');
    foreach(const auto &item,chNameList)
    {
        auto macItem=new MacItem(ui->widget_gateway);
        m_macItemList.append(macItem);
        macItem->setChName(item);
        ret=wbOpenEthChannel(item.toLatin1().data(),20*1024);
        if(ret!=SUCCESS)
        {
            QMessageBox::information(this,tr("Ethernet information"),tr("Open ethernet channel ")+item+tr("failed.\nError code %1").arg(ret));
            return;
        }
        wb_int8_t macAddr[50];
        wb_uint16_t len(50);
        ret=wbGetEthChnLanMacAddr(item.toLatin1().data(),macAddr,len);
        if(ret!=SUCCESS)
        {
            QMessageBox::information(this,tr("Ethernet information"),tr("Get ethernet channel ")+item+tr("MAC failed.\nError code %1").arg(ret));
            return;
        }
        QString macAddrStr(macAddr);
        macItem->setMac(macAddrStr);
        ui->verticalLayout_macList->addWidget(macItem);


//        QByteArray cmd;
//        cmd.append(0xa4);
//        cmd.append(0x80);
//        cmd.append(0x02);
//        sabug<<"cmd:"<<cmd;
//        wb_uint8_t callbackArray[ARRAY_LEN]{0};
//        wb_uint32_t arrayLen{ARRAY_LEN};
//        auto ret{wbSendCommandWaitResponse(macItem->getChName().toLatin1().data(),
//                                           (wb_uint8_t*)cmd.data(),
//                                           cmd.size(),
//                                           callbackArray,
//                                           &arrayLen,
//                                           1000)};
//        if(ret!=SUCCESS)
//        {
//            QMessageBox::information(ui->widget_gateway,tr("Ethernet information"),tr("Set ethernet channel ")+macItem->getChName()+tr("MAC failed.\nError code %1").arg(ret));
//            continue;
//        }
//        QByteArray resp{(char*)callbackArray,(int)arrayLen};
//        resp.chop(10);
//        resp.remove(0,3);
//        sabug<<"resp:"<<resp;


    }
}

void ConfigWidget::on_pushButton_gatewayRefresh_clicked()
{
    ui->pushButton_gatewayRefresh->setEnabled(false);

    foreach(auto macItem,m_macItemList)
    {
        delete macItem;
    }
    m_macItemList.clear();
    ui->verticalLayout_macList->update();
    initEthernet();
    ui->pushButton_gatewayRefresh->setEnabled(true);
}

void ConfigWidget::on_pushButton_gatewayApply_clicked()
{
    ui->pushButton_gatewayApply->setEnabled(false);
    foreach(auto macItem,m_macItemList)
    {
        //auto ret=wbSetEthChnLanMacAddr(macItem->getChName().toLatin1().data(),macItem->getMac().toLatin1().data());
        QByteArray cmd;
        cmd.append(0xa4);
        cmd.append(0x80);
        cmd.append(0x02);
        auto mac=QByteArray::fromHex(macItem->getMac().remove('.').toLatin1());
        cmd.append(mac);
        wb_uint8_t callbackArray[ARRAY_LEN]{0};
        wb_uint32_t arrayLen{ARRAY_LEN};
        sabug<<"macItem->getChName().toLatin1().data():"<<macItem->getChName().toLatin1().data();
        sabug<<"cmd:"<<cmd.toHex();
        QString testStr("1122");
        sabug<<"test:"<<QByteArray(QByteArray::fromHex(testStr.toLatin1())).toHex();
        auto ret{wbSendCommandWaitResponse(macItem->getChName().toLatin1().data(),
                                           (wb_uint8_t*)cmd.data(),
                                           cmd.size(),
                                           callbackArray,
                                           &arrayLen,
                                           3000)};
        if(ret!=SUCCESS)
        {
            QMessageBox::information(ui->widget_gateway,tr("Ethernet information"),tr("Set ethernet channel ")+macItem->getChName()+tr("MAC failed.\nError code %1").arg(ret));
            continue;
        }
        QByteArray resp{(char*)callbackArray,(int)arrayLen};
        resp.chop(10);
        resp.remove(0,3);
        sabug<<"resp:"<<resp;
    }
    ui->pushButton_gatewayApply->setEnabled(true);
    ui->widget_gateway->setFocus();
}
