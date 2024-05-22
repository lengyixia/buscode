#include "ConfigWidget.h"
#include"lasaLog.h"
#include "ui_ConfigWidget.h"
#include"wizbus_devsetting.h"
#include"wizbus_types.h"
#include"wizbus_error.h"
#include<QApplication>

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
    getName();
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
    getName();
    getSerialNumb();
    getMac();
    getModel();
    getCustom();
    getFunctions();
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
}

void ConfigWidget::getName()
{
    wb_int8_t callbackArray[ARRAY_LEN]{0};
    wb_uint16_t arrayLen{ARRAY_LEN};
    sabug;
    auto ret{wbGetDevNames(callbackArray,arrayLen)};
    sainfo<<"wbGetDevNames:"<<ret;
    if(ret!=0)
        return;
    QString resp{callbackArray};
    sainfo<<"resp:"<<resp;
    if(resp.isEmpty())
        return;
    ui->comboBox_name->setCurrentText(resp);
}

void ConfigWidget::getSerialNumb()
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
    sainfo<<"getSerialNumb:"<<ret;
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    if(resp.isEmpty())
        return;
    ui->comboBox_serialNumb->setCurrentText(resp);
}

void ConfigWidget::getMac()
{
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint8_t arrayLen{ARRAY_LEN};
    auto ret{wbGetMacAddr(ui->comboBox_name->currentText().toLatin1().data(),
                          callbackArray,&arrayLen)};
    sainfo<<"wbGetDevNames:"<<ret;
    if(ret!=0)
        return;
    QStringList resp;
    for(int i{0};i!=arrayLen;++i)
    {
        resp.append(QString::number(callbackArray[i],16));
    }
    sainfo<<"resp:"<<resp;
    if(resp.isEmpty())
        return;
    setMac2UI(resp);
}

void ConfigWidget::getModel()
{
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint8_t arrayLen{ARRAY_LEN};
    auto ret{wbGetModelName(ui->comboBox_name->currentText().toLatin1().data(),
                            callbackArray,&arrayLen)};
    sainfo<<"wbGetModelName:"<<ret;
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,arrayLen};
    sainfo<<"resp:"<<resp;
    if(resp.isEmpty())
        return;
    if(m_modelHash.values().contains(resp))
    {
        ui->comboBox_model->setCurrentText(m_modelHash.key(resp));
    }

}

void ConfigWidget::getCustom()
{
    wb_uint8_t callbackArray[ARRAY_LEN]{0};
    wb_uint8_t arrayLen{ARRAY_LEN};
    auto ret{wbGetCustomName(ui->comboBox_name->currentText().toLatin1().data(),
                             callbackArray,&arrayLen)};
    sainfo<<"wbGetCustomName:"<<ret;
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,arrayLen};
    sainfo<<"resp:"<<resp;
    if(resp.isEmpty())
        return;
    if(m_customHash.values().contains(resp))
    {
        ui->comboBox_custom->setCurrentText(m_customHash.key(resp));
    }
}

void ConfigWidget::getFunctions()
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
    sainfo<<"getFunctions:"<<ret;
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
    if(resp.isEmpty())
        return;
    if(resp=="ffff")
    {
        ui->radioButton_ar->setChecked(true);
    }
    else
    {
        ui->radioButton_pro->setChecked(true);
    }
}

void ConfigWidget::setName()
{
    wb_int8_t callbackArray0[ARRAY_LEN]{0};
    wb_uint16_t arrayLen0{ARRAY_LEN};
    auto ret0{wbGetDevNames(callbackArray0,arrayLen0)};
    sainfo<<"wbGetDevNames:"<<ret0;
    if(ret0!=0)
        return;
    QString resp0{callbackArray0};
    sainfo<<"resp:"<<resp0;
    if(resp0.isEmpty())
        return;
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
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;

    getName();
}

void ConfigWidget::setSerialNumb()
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
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
}

void ConfigWidget::setMac()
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
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
}

void ConfigWidget::setModel()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb3);
    if(!m_modelHash.keys().contains(ui->comboBox_model->currentText()))
        return;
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
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
}

void ConfigWidget::setCustom()
{
    QByteArray cmd;
    cmd.append(0xaf);
    cmd.append(0x80);
    cmd.append(0xb5);
    if(!m_customHash.keys().contains(ui->comboBox_custom->currentText()))
        return;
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
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
}

void ConfigWidget::setFunctions()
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
    if(ret!=0)
        return;
    QByteArray resp{(char*)callbackArray,(int)arrayLen};
    resp.chop(10);
    resp.remove(0,3);
    sainfo<<"resp:"<<resp;
}

void ConfigWidget::setMac2UI(const QStringList &macAddr)
{
    if(macAddr.isEmpty())
        return;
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
    setName();
    setSerialNumb();
    setMac();
    setModel();
    setCustom();
    setFunctions();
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
