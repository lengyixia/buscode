#include "iopwm.h"
#include "ui_iopwm.h"

#include "wizbus_basic.h"
#include "wizbus_devsetting.h"
#include "wizbus_basic_c++.h"
#include "hexeditdialog.h"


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
        qWarning()<<"device name empty.";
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
    ui->tableWidget->setEnabled(false);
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

    /*pwm can 第1路*/
    wb_uint8_t option;
    wb_uint16_t delay;
    RxDataMessage canMsg;
    wbGetPwmTrgCanMsg(devName.toLatin1().data(),0,&option,&delay,&canMsg);

    /*pwm can 第2路*/
    wb_uint8_t option1;
    wb_uint16_t delay1;
    RxDataMessage canMsg1;
    wbGetPwmTrgCanMsg(devName.toLatin1().data(),1,&option1,&delay1,&canMsg1);

    //第二路
    wbGetTriggerOutMode(devName.toLatin1().data(),1,&outMode);
    ui->radioButton_4->setChecked(outMode);
    ui->radioButton_3->setChecked(!outMode);
    frequency=1;
    wbGetPwmFrequency(devName.toLatin1().data(),1,&frequency);
    ui->spinBox_4->setValue(frequency);
    wbGetPwmDutyRadio(devName.toLatin1().data(),1,&outMode);
    ui->spinBox_5->setValue(outMode);
    wbGetTriggerOutState(devName.toLatin1().data(),1,&outMode);
    ui->checkBox_3->setChecked(outMode==1);

    //trigger in
    outMode=false;
    wbGetTrggerInEnable(devName.toLatin1().data(),&outMode);
    ui->checkBox_4->setChecked(outMode);

    wb_uint32_t sts=0;
    wbReadTriggerInState(devName.toLatin1().data(),&sts);
    ui->label_47->setText(sts&0x1?"On":"Off");
    ui->label_75->setText(sts&0x02?"On":"Off");

    auto lambda=[&](int value){
        ui->label_47->setText(value&0x1?"On":"Off");
        ui->label_75->setText(value&0x02?"On":"Off");
    };
    wbClearAllTriggerInStateChangeCallback();
    wbSetDIInputChangeCallBackObj(devName.toLatin1().data(),std::bind(lambda,std::placeholders::_1));
}

void IOPWM::initMsgTable()
{
    ui->tableWidget->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                   "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tableWidget->setRowCount(kCycMsgMaxRow);

    int rowHeight = 30;
    ui->tableWidget->setRowHeight(0, rowHeight);
    int headerHeight = ui->tableWidget->horizontalHeader()->height();
    ui->tableWidget->setFixedHeight(rowHeight + headerHeight);

    QVector<int> widths = {
        90, 56, 70, 70, 56, 70, 100
    };

    for (int i = 0; i < widths.size(); ++i)
    {
        ui->tableWidget->setColumnWidth(i, widths[i]);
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

    QComboBox *optionCb = new QComboBox;
    itemList.clear();
    itemList << "pulse up" << "pulse down";
    optionCb->addItems(itemList);

    QTableWidgetItem *delayItem = new QTableWidgetItem;
    delayItem->setTextAlignment(Qt::AlignCenter);
    QCheckBox *brsCb = new QCheckBox;
    QComboBox *dataLen = new QComboBox;
    QTableWidgetItem *dataItem = new QTableWidgetItem;


    ui->tableWidget->setCellWidget(0,0,frameTypeCb);
    ui->tableWidget->setItem(0,1,idItem);
    ui->tableWidget->setCellWidget(0,2,optionCb);
    ui->tableWidget->setItem(0,3,delayItem);
    ui->tableWidget->setCellWidget(0,4,packageCb(brsCb));
    ui->tableWidget->setCellWidget(0,5,dataLen);
    ui->tableWidget->setItem(0,6,dataItem);

    dataItem->setFlags(dataItem->flags() & ~Qt::ItemIsEditable);

    // 连接信号槽
    connectTypeCb(frameTypeCb, brsCb, dataLen, dataItem);

    // 连接双击事件到槽函数
    connect(ui->tableWidget, &QTableWidget::cellDoubleClicked, this, &IOPWM::handleCellDoubleClicked);

}

void IOPWM::initMsgTable2()
{
    ui->tableWidget_2->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                   "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tableWidget_2->setRowCount(kCycMsgMaxRow);

    int rowHeight = 30;
    ui->tableWidget_2->setRowHeight(0, rowHeight);
    int headerHeight = ui->tableWidget_2->horizontalHeader()->height();
    ui->tableWidget_2->setFixedHeight(rowHeight + headerHeight);


    QVector<int> widths = {
        90, 56, 70, 70, 56, 70, 100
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

    QComboBox *optionCb = new QComboBox;
    itemList.clear();
    itemList << "pulse up" << "pulse down";
    optionCb->addItems(itemList);

    QTableWidgetItem *delayItem = new QTableWidgetItem;
    delayItem->setTextAlignment(Qt::AlignCenter);
    QCheckBox *brsCb = new QCheckBox;
    QComboBox *dataLen = new QComboBox;
    QTableWidgetItem *dataItem = new QTableWidgetItem;


    ui->tableWidget_2->setCellWidget(0,0,frameTypeCb);
    ui->tableWidget_2->setItem(0,1,idItem);
    ui->tableWidget_2->setCellWidget(0,2,optionCb);
    ui->tableWidget_2->setItem(0,3,delayItem);
    ui->tableWidget_2->setCellWidget(0,4,packageCb(brsCb));
    ui->tableWidget_2->setCellWidget(0,5,dataLen);
    ui->tableWidget_2->setItem(0,6,dataItem);

    dataItem->setFlags(dataItem->flags() & ~Qt::ItemIsEditable);

    // 连接信号槽
    connectTypeCb(frameTypeCb, brsCb, dataLen, dataItem);

    // 连接双击事件到槽函数
    connect(ui->tableWidget_2, &QTableWidget::cellDoubleClicked, this, &IOPWM::handleCellDoubleClicked);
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

void IOPWM::on_spinBox_5_valueChanged(int arg1)
{
    wbSetPwmDutyRadio(devName.toLatin1().data(),1,arg1);
}

void IOPWM::on_checkBox_3_clicked(bool checked)
{
    wbTriggerOut(devName.toLatin1().data(),1,checked);
}

void IOPWM::on_checkBox_4_clicked(bool checked)
{
    wbSetTrggerInEnable(devName.toLatin1().data(),checked);
}

void IOPWM::on_checkBox_5_stateChanged(int arg1)
{
    bool isChecked = (arg1 == Qt::Checked);
    ui->tableWidget->setEnabled(isChecked);
}

void IOPWM::on_checkBox_6_stateChanged(int arg1)
{
    bool isChecked = (arg1 == Qt::Checked);
    ui->tableWidget_2->setEnabled(isChecked);
}

void IOPWM::handleCellDoubleClicked(int row, int column)
{
    if (column == 6)  // 检查是否双击了 dataItem 所在的列
    {
        QTableWidgetItem *dataItem = ui->tableWidget->item(row, column);
        if (dataItem)
        {
            QByteArray byteArray = QByteArray::fromHex(dataItem->text().remove(' ').toUtf8());
            HexEditDialog dialog(&byteArray, this);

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
        qWarning()<<"device name empty.";
        return;
    }

    auto nameList{names.split(',')};
    ui->devComBox->addItems(nameList);
}
