#include "iopwm.h"
#include "ui_iopwm.h"

#include "wizbus_basic.h"
#include "wizbus_devsetting.h"
#include "wizbus_basic_c++.h"
#include "hexeditdialog.h"
#include "utils.h"


const int kCycMsgMaxRow = 1;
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

QPair<QRegExp, QString> getCycMsgIdReAndTip(const QString &typeStr)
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

QPair<QRegExp, QString> getCycMsgDataReAndTip(const QString &typeStr,bool useChecksum)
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

IOPWM::IOPWM(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::IOPWM)
{
    ui->setupUi(this);

    initDeviceList();
    initMsgTable();
    initMsgTable2();

    connect(this,&IOPWM::deviceNumChanged,this,&IOPWM::onDeviceNumChange);
}

IOPWM::~IOPWM()
{
    delete ui;
}

void IOPWM::initDeviceList()
{
    char chnNameList[1024] = {0};
    wbGetDevNames(chnNameList,sizeof(chnNameList));
    QString names{chnNameList};
    if(names.isEmpty())
    {
        qWarning()<< __LINE__ <<"device name empty.";
        ui->ioCtrBox->setEnabled(false);
        return;
    }
    auto nameList{names.split(',')};
    if(nameList.size() == 0) return;

    ui->devComBox->addItems(nameList);

    auto ret{wbSetDevChangeCallBackOBj([&](const char* deviceNames){
            QString names{deviceNames};
            emit deviceNumChanged(names);})};
    if(ret!=0)
    {
        QMessageBox::warning(this,tr("Hardware Setting"),tr("wbSetDevChangeCallBackOBj failed.\nError code:%1").arg(ret));
        return;
    }
}

void IOPWM::initSettings()
{
    //pwm上升沿下降沿发送消息默认为不可用状态
    ui->tableWidget_3->setEnabled(false);
    ui->tableWidget_2->setEnabled(false);

    //第一路
    wb_uint8_t outMode=false;
    wbGetTriggerOutMode(devName.toLatin1().data(),0,&outMode);
    ui->radioButton_2->setChecked(outMode);
    ui->radioButton->setChecked(!outMode);
    wb_uint16_t frequency=1;
    wbGetPwmFrequency(devName.toLatin1().data(),0,&frequency);
    ui->spinBox->setValue(frequency);
    wbGetPwmDutyRadio(devName.toLatin1().data(),0,&outMode);
    ui->spinBox_2->setValue(outMode);
    wbGetTriggerOutState(devName.toLatin1().data(),0,&outMode);
    ui->checkBox_2->setChecked(outMode==1);

    //第二路
    wbGetTriggerOutMode(devName.toLatin1().data(),1,&outMode);
    ui->radioButton_4->setChecked(outMode);
    ui->radioButton_3->setChecked(!outMode);
    frequency=1;
    wbGetPwmFrequency(devName.toLatin1().data(),1,&frequency);
    ui->spinBox_4->setValue(frequency);
    wbGetPwmDutyRadio(devName.toLatin1().data(),1,&outMode);
    ui->spinBox_3->setValue(outMode);
    wbGetTriggerOutState(devName.toLatin1().data(),1,&outMode);
    ui->checkBox_3->setChecked(outMode==1);

    //trigger in
    outMode=false;
    wbGetTrggerInEnable(devName.toLatin1().data(),&outMode);
    ui->groupBox->setChecked(outMode&0x1);
    ui->groupBox_3->setChecked(outMode&0x2);

    wb_uint32_t sts=0;
    wbReadTriggerInState(devName.toLatin1().data(),&sts);
    ui->label_47->setText(sts&0x1?"On":"Off");
    ui->label_48->setText(sts&0x02?"On":"Off");

    auto lambda=[&](int value){
        ui->label_47->setText(value&0x1?"On":"Off");
        ui->label_48->setText(value&0x02?"On":"Off");
    };
    wbClearAllTriggerInStateChangeCallback();
    wbSetDIInputChangeCallBackObj(devName.toLatin1().data(),std::bind(lambda,std::placeholders::_1));
}

void IOPWM::initMsgTable()
{
    ui->tableWidget_2->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                   "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tableWidget_2->setRowCount(kCycMsgMaxRow);

    int rowHeight = 30;
    ui->tableWidget_2->setRowHeight(0, rowHeight);
    int headerHeight = ui->tableWidget_2->horizontalHeader()->height();
    ui->tableWidget_2->setFixedHeight(rowHeight + headerHeight);

    QVector<int> widths = {
        90, 56, 70, 56, 70, 100
    };

    for (int i = 0; i < widths.size(); ++i)
    {
        ui->tableWidget_2->setColumnWidth(i, widths[i]);
    }

    auto connectTypeCb = [](QComboBox *typeCb, QCheckBox *brsCb, QComboBox *dataLen, QTableWidgetItem *dataItem) {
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

    QStringList itemList;
    itemList << "CAN STD" << "CAN FD";
    QComboBox *frameTypeCb = new QComboBox;
    frameTypeCb->addItems(itemList);

    QTableWidgetItem *idItem = new QTableWidgetItem;
    idItem->setTextAlignment(Qt::AlignCenter);

    QTableWidgetItem *delayItem = new QTableWidgetItem;
    delayItem->setTextAlignment(Qt::AlignCenter);
    QCheckBox *brsCb = new QCheckBox;
    QComboBox *dataLen = new QComboBox;

    //默认为can std
    for (int i = 0; i <= 8; ++i) {
        dataLen->addItem(QString::number(i));
    }
    QTableWidgetItem *dataItem = new QTableWidgetItem;


    ui->tableWidget_2->setCellWidget(0,0,frameTypeCb);
    ui->tableWidget_2->setItem(0,1,idItem);
    ui->tableWidget_2->setItem(0,2,delayItem);
    ui->tableWidget_2->setCellWidget(0,3,packageCb(brsCb));
    ui->tableWidget_2->setCellWidget(0,4,dataLen);
    ui->tableWidget_2->setItem(0,5,dataItem);

    dataItem->setFlags(dataItem->flags() & ~Qt::ItemIsEditable);

    // 连接信号槽
    connectTypeCb(frameTypeCb, brsCb, dataLen, dataItem);

    // 连接双击事件到槽函数
    connect(ui->tableWidget_2, &QTableWidget::cellDoubleClicked, this, &IOPWM::handleCellDoubleClicked);

}

void IOPWM::initMsgTable2()
{
    ui->tableWidget_3->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                   "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tableWidget_3->setRowCount(kCycMsgMaxRow);

    int rowHeight = 30;
    ui->tableWidget_3->setRowHeight(0, rowHeight);
    int headerHeight = ui->tableWidget_3->horizontalHeader()->height();
    ui->tableWidget_3->setFixedHeight(rowHeight + headerHeight);


    QVector<int> widths = {
        90, 56, 70, 56, 70, 100
    };

    for (int i = 0; i < widths.size(); ++i)
    {
        ui->tableWidget_3->setColumnWidth(i, widths[i]);
    }

    auto connectTypeCb = [](QComboBox *typeCb, QCheckBox *brsCb, QComboBox *dataLen, QTableWidgetItem *dataItem) {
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

    QStringList itemList;
    itemList << "CAN STD" << "CAN FD";
    QComboBox *frameTypeCb = new QComboBox;
    frameTypeCb->addItems(itemList);

    QTableWidgetItem *idItem = new QTableWidgetItem;
    idItem->setTextAlignment(Qt::AlignCenter);

    QTableWidgetItem *delayItem = new QTableWidgetItem;
    delayItem->setTextAlignment(Qt::AlignCenter);
    QCheckBox *brsCb = new QCheckBox;
    QComboBox *dataLen = new QComboBox;
    QTableWidgetItem *dataItem = new QTableWidgetItem;

    //默认为can std
    for (int i = 0; i <= 8; ++i) {
        dataLen->addItem(QString::number(i));
    }

    ui->tableWidget_3->setCellWidget(0,0,frameTypeCb);
    ui->tableWidget_3->setItem(0,1,idItem);
    ui->tableWidget_3->setItem(0,2,delayItem);
    ui->tableWidget_3->setCellWidget(0,3,packageCb(brsCb));
    ui->tableWidget_3->setCellWidget(0,4,dataLen);
    ui->tableWidget_3->setItem(0,5,dataItem);

    dataItem->setFlags(dataItem->flags() & ~Qt::ItemIsEditable);

    // 连接信号槽
    connectTypeCb(frameTypeCb, brsCb, dataLen, dataItem);

    // 连接双击事件到槽函数
    connect(ui->tableWidget_3, &QTableWidget::cellDoubleClicked, this, &IOPWM::handleCellDoubleClicked2);
}

void IOPWM::on_radioButton_2_toggled(bool checked)
{
    wbSetTriggerOutMode(devName.toLatin1().data(),0,checked);
}

void IOPWM::on_spinBox_valueChanged(int arg1)
{
    wbSetPwmFrequency(devName.toLatin1().data(),0,arg1);
}

void IOPWM::on_spinBox_2_valueChanged(int arg1)
{
    wbSetPwmDutyRadio(devName.toLatin1().data(),0,arg1);
}

void IOPWM::on_checkBox_2_clicked(bool checked)
{
    wbTriggerOut(devName.toLatin1().data(),0,checked);
}

void IOPWM::on_radioButton_4_toggled(bool checked)
{
    wbSetTriggerOutMode(devName.toLatin1().data(),1,checked);
}

void IOPWM::on_spinBox_4_valueChanged(int arg1)
{
    wbSetPwmFrequency(devName.toLatin1().data(),1,arg1);
}

void IOPWM::on_spinBox_3_valueChanged(int arg1)
{
    wbSetPwmDutyRadio(devName.toLatin1().data(),1,arg1);
}

void IOPWM::on_checkBox_3_clicked(bool checked)
{
    wbTriggerOut(devName.toLatin1().data(),1,checked);
}

void IOPWM::handleCellDoubleClicked(int row, int column)
{
    if (column == 5)  // 检查是否双击了 dataItem 所在的列
    {
        QTableWidgetItem *dataItem = ui->tableWidget_2->item(row, column);
        if (dataItem)
        {
            QByteArray byteArray = QByteArray::fromHex(dataItem->text().remove(' ').toUtf8());
            QWidget *frameType=ui->tableWidget_2->cellWidget(row, 0);
            if(frameType==nullptr) return;
            HexEditDialog dialog(&byteArray,ChannelType::CAN,dynamic_cast<QComboBox*>(frameType)->currentText()=="CAN STD"?false:true,this);
            connect(&dialog,&HexEditDialog::modelSourceArraySizeChanged,[=](int size){
                QWidget *dataLenCombox{ui->tableWidget_2->cellWidget(0,4)};
                if(dataLenCombox==nullptr) return;
                QComboBox *combox{dynamic_cast<QComboBox*>(dataLenCombox)};
                if(combox==nullptr) return;
                combox->setCurrentText(QString::number(size));
            });
            if (dialog.exec() == QDialog::Rejected) {
                QString editedText = QString::fromUtf8(byteArray.toHex().toUpper());
                dataItem->setText(editedText);
            }
        }
    }
}

void IOPWM::handleCellDoubleClicked2(int row, int column)
{
    if (column == 5)  // 检查是否双击了 dataItem 所在的列
    {
        QTableWidgetItem *dataItem = ui->tableWidget_3->item(row, column);
        if (dataItem)
        {
            QByteArray byteArray = QByteArray::fromHex(dataItem->text().remove(' ').toUtf8());
            QWidget *frameType=ui->tableWidget_3->cellWidget(row, 0);
            if(frameType==nullptr) return;
            HexEditDialog dialog(&byteArray,ChannelType::CAN,dynamic_cast<QComboBox*>(frameType)->currentText()=="CAN STD"?false:true,this);
            connect(&dialog,&HexEditDialog::modelSourceArraySizeChanged,[=](int size){
                QWidget *dataLenCombox{ui->tableWidget_3->cellWidget(0,4)};
                if(dataLenCombox==nullptr) return;
                QComboBox *combox{dynamic_cast<QComboBox*>(dataLenCombox)};
                if(combox==nullptr) return;
                combox->setCurrentText(QString::number(size));
            });
            if (dialog.exec() == QDialog::Rejected) {
                QString editedText = QString::fromUtf8(byteArray.toHex().toUpper());
                dataItem->setText(editedText);
            }
        }
    }
}

void IOPWM::on_devComBox_currentTextChanged(const QString &arg1)
{
    devName = arg1;
    //获取DI/DO 的一些状态
    wb_uint8_t modelName[128]={0};
    wb_uint8_t sz=sizeof(modelName);
    wbGetModelName(devName.toLatin1().data(),modelName,&sz);
    QString modelStr((char*)modelName);
    if(modelStr.contains("6220")||modelStr.contains("6200"))
    {
        ui->ioCtrBox->setEnabled(true);
        initSettings();
    }
    else
    {
        ui->ioCtrBox->setEnabled(false);
    }
}

void IOPWM::onDeviceNumChange(const QString deviceNames)
{
    ui->devComBox->clear();
    QString names{deviceNames};
    if(names.isEmpty())
    {
        ui->ioCtrBox->setEnabled(false);
        qWarning()<< __LINE__<<"device name empty.";
        return;
    }

    auto nameList{names.split(',')};
    ui->devComBox->addItems(nameList);
}

void IOPWM::on_radioButton_8_clicked()
{
    ui->tableWidget_2->setEnabled(false);
}

void IOPWM::on_radioButton_9_clicked()
{
    ui->tableWidget_2->setEnabled(true);
}

void IOPWM::on_radioButton_10_clicked()
{
    ui->tableWidget_2->setEnabled(true);
}

void IOPWM::on_radioButton_12_clicked()
{
    ui->tableWidget_3->setEnabled(false);
}

void IOPWM::on_radioButton_11_clicked()
{
    ui->tableWidget_3->setEnabled(true);
}

void IOPWM::on_radioButton_13_clicked()
{
    ui->tableWidget_3->setEnabled(true);
}

void IOPWM::on_pushButton_clicked()
{
    QWidget::hide();
}

void IOPWM::on_pushButton_2_clicked()
{
    if(!ui->ioCtrBox->isEnabled())
        return;
    // 发送 PWM 消息的通用函数
    auto sendPwmMessage = [&](QTableWidget* tableWidget, QRadioButton* rb1, QRadioButton* rb2, QRadioButton* rb3,int chn) {
        TxDataMessage txMsg;

        // 根据选中的 RadioButton 设置 option
        wb_uint8_t option = 0;
        if (rb1->isChecked())
            option = 0;
        else if (rb2->isChecked())
            option = 1;
        else if (rb3->isChecked())
            option = 2;
        if(!option)
            wbSetPwmTrgCanMsg(devName.toLatin1().data(), chn, option, 0, &txMsg);
        else
        {
            // 获取并检查 delay
            QString delayStr = tableWidget->item(0, 2)->text();
            if (delayStr.isEmpty()) {
                QMessageBox::warning(this, tr("error"), tr("The chn%1 delay time cannot be empty!").arg(chn));
                return;
            }
            quint16 delay = delayStr.toUShort();

            // 获取并检查 ID
            QString idStr = tableWidget->item(0, 1)->text();
            if (idStr.isEmpty()) {
                QMessageBox::warning(this, tr("error"), tr("The chn%1 CAN ID cannot be empty！").arg(chn));
                return;
            }
            txMsg.m_Id.canId = idStr.toUInt(nullptr, 16);

            memset(&txMsg, 0, sizeof(txMsg));

            int idx = static_cast<QComboBox*>(tableWidget->cellWidget(0, 0))->currentIndex();
            if (idx == 1) txMsg.option.CanOption.option |= 0x80;
            if (getPackageCb(tableWidget->cellWidget(0, 3))->isChecked()) txMsg.option.CanOption.option |= 0x40;

            // 获取并检查 data
            QString dataStr = tableWidget->item(0, 5)->text().remove(' ');
            if (dataStr.isEmpty()) {
                QMessageBox::warning(this, tr("error"), tr("The chn%1 Data cannot be empty!").arg(chn));
                return;
            }
            QByteArray dataBa = QByteArray::fromHex(dataStr.toUtf8());
            txMsg.dataLen = dataBa.size();
            txMsg.data = reinterpret_cast<quint8*>(dataBa.data());

            // 发送 PWM 消息
            int ret = wbSetPwmTrgCanMsg(devName.toLatin1().data(), chn, option, delay, &txMsg);
            if (ret != 0) qDebug() << __LINE__ << ret;
        }
    };

    // 发送第1路 PWM 消息
    if(ui->tabWidget->currentIndex()==0)
        sendPwmMessage(ui->tableWidget_2, ui->radioButton_8, ui->radioButton_9, ui->radioButton_10,0);
    else
        sendPwmMessage(ui->tableWidget_3, ui->radioButton_12, ui->radioButton_11, ui->radioButton_13,1);


    wbSaveUserConfig(devName.toLatin1().data());

}

void IOPWM::on_pushButton_3_clicked()
{
    /*pwm can 第1路*/
    wb_uint8_t option0;
    wb_uint16_t delay0;
    RxDataMessage canMsg0;
    int ret = wbGetPwmTrgCanMsg(devName.toLatin1().data(), 0, &option0, &delay0, &canMsg0);
    if (ret != 0)
        return;

    // 设置第1路的RadioButton
    if (option0 == 0)
    {
        ui->radioButton_8->setChecked(true);
    }
    else if (option0 == 1)
    {
        ui->radioButton_9->setChecked(true);
    }
    else if (option0 == 2)
    {
        ui->radioButton_10->setChecked(true);
    }

    bool isFd0 = canMsg0.option.CanOption.option & 0x80;
    bool isBrs0 = canMsg0.option.CanOption.option & 0x40;
    quint32 id0 = canMsg0.m_Id.canId;

    QComboBox* frameTypeCb0 = static_cast<QComboBox*>(ui->tableWidget_2->cellWidget(0, 0));
    frameTypeCb0->setCurrentIndex(isFd0 ? 1 : 0);
    QTableWidgetItem* idItem0 = ui->tableWidget_2->item(0, 1);
    idItem0->setText(Utils::Base::formatHexNum(id0));
    QTableWidgetItem* delayItem0 = ui->tableWidget_2->item(0, 2);
    delayItem0->setText(QString::number(delay0));
    QWidget* brsWidget0 = ui->tableWidget_2->cellWidget(0, 3);
    getPackageCb(brsWidget0)->setChecked(isBrs0);
    QComboBox* dataLenCombo0 = static_cast<QComboBox*>(ui->tableWidget_2->cellWidget(0, 4));
    dataLenCombo0->setCurrentText(QString::number(canMsg0.dataLeng));
    QTableWidgetItem* dataItem0 = ui->tableWidget_2->item(0, 5);
    dataItem0->setText(QByteArray((char*)canMsg0.data, canMsg0.dataLeng).toHex());

    /*pwm can 第2路*/
    wb_uint8_t option1;
    wb_uint16_t delay1;
    RxDataMessage canMsg1;
    ret = wbGetPwmTrgCanMsg(devName.toLatin1().data(), 1, &option1, &delay1, &canMsg1);
    if (ret != 0)
        return;

    // 设置第2路的RadioButton
    if (option1 == 0)
    {
        ui->radioButton_12->setChecked(true);
    }
    else if (option1 == 1)
    {
        ui->radioButton_11->setChecked(true);
    }
    else if (option1 == 2)
    {
        ui->radioButton_13->setChecked(true);
    }

    bool isFd1 = canMsg1.option.CanOption.option & 0x80;
    bool isBrs1 = canMsg1.option.CanOption.option & 0x40;
    quint32 id1 = canMsg1.m_Id.canId;

    QComboBox* frameTypeCb1 = static_cast<QComboBox*>(ui->tableWidget_3->cellWidget(0, 0));
    frameTypeCb1->setCurrentIndex(isFd1 ? 1 : 0);
    QTableWidgetItem* idItem1 = ui->tableWidget_3->item(0, 1);
    idItem1->setText(Utils::Base::formatHexNum(id1));
    QTableWidgetItem* delayItem1 = ui->tableWidget_3->item(0, 2);
    delayItem1->setText(QString::number(delay1));
    QWidget* brsWidget1 = ui->tableWidget_3->cellWidget(0, 3);
    getPackageCb(brsWidget1)->setChecked(isBrs1);
    QComboBox* dataLenCombo1 = static_cast<QComboBox*>(ui->tableWidget_3->cellWidget(0, 4));
    dataLenCombo1->setCurrentText(QString::number(canMsg1.dataLeng));
    QTableWidgetItem* dataItem1 = ui->tableWidget_3->item(0, 5);
    dataItem1->setText(QByteArray((char*)canMsg1.data, canMsg1.dataLeng).toHex());
}

void IOPWM::on_tableWidget_3_itemChanged(QTableWidgetItem *item)
{
    QSignalBlocker blocker(ui->tableWidget_3);
    const QString text = item->text();
    if(text.isEmpty()) return;

    const int col = item->column();
    if(col == kCMDelay)
    {
        QRegExp rx("^[0-9]{0,5}$");
        if(!rx.exactMatch(text))
        {
            QMessageBox::information(this,tr("Input Error"),tr("Only values between 0 and 99999 can be entered."));
            item->setText("0");
        }
        return;
    }

    //id和data需要根据类型来处理
    QComboBox *typeCb = static_cast<QComboBox*>(ui->tableWidget_3->cellWidget(item->row(),kCMFrameType));
    const QString typeStr = typeCb->currentText();
    if(typeStr.isEmpty())
        return;
    if(col == kCMDID)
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
            QMessageBox::information(this,tr("Input Error"),errorTip);
            item->setText("");
        }
    }
    else if(col == kCMData)
    {
        auto [idRegExp,errorTip] = getCycMsgDataReAndTip(typeStr,getPackageCb(ui->tableWidget_3->cellWidget(item->row(),kCMBrs))->isChecked());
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
            QMessageBox::information(this,tr("Input Error"),errorTip);
        }
        item->setText(showStr);
    }
}

void IOPWM::on_tableWidget_2_itemChanged(QTableWidgetItem *item)
{
    QSignalBlocker blocker(ui->tableWidget_2);
    const QString text = item->text();
    if(text.isEmpty()) return;

    const int col = item->column();
    if(col == kCMDelay)
    {
        QRegExp rx("^[0-9]{0,5}$");
        if(!rx.exactMatch(text))
        {
            QMessageBox::information(this,tr("Input Error"),tr("Only values between 0 and 99999 can be entered."));
            item->setText("0");
        }
        return;
    }

    //id和data需要根据类型来处理
    QComboBox *typeCb = static_cast<QComboBox*>(ui->tableWidget_2->cellWidget(item->row(),kCMFrameType));
    const QString typeStr = typeCb->currentText();
    if(typeStr.isEmpty())
        return;
    if(col == kCMDID)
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
            QMessageBox::information(this,tr("Input Error"),errorTip);
            item->setText("");
        }
    }
    else if(col == kCMData)
    {
        auto [idRegExp,errorTip] = getCycMsgDataReAndTip(typeStr,getPackageCb(ui->tableWidget_2->cellWidget(item->row(),kCMBrs))->isChecked());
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
            QMessageBox::information(this,tr("Input Error"),errorTip);
        }
        item->setText(showStr);
    }
}

void IOPWM::on_groupBox_3_clicked(bool checked)
{
    wb_uint8_t outMode=false;
    wbGetTrggerInEnable(devName.toLatin1().data(),&outMode);
    outMode=outMode&0x01;
    wbSetTrggerInEnable(devName.toLatin1().data(),outMode|(checked<<1));
}

void IOPWM::on_groupBox_clicked(bool checked)
{
    wb_uint8_t outMode=false;
    wbGetTrggerInEnable(devName.toLatin1().data(),&outMode);
    outMode=outMode&0x10;
    wbSetTrggerInEnable(devName.toLatin1().data(),outMode|checked);
}
