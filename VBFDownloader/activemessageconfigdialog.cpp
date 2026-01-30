#include "activemessageconfigdialog.h"
#include "ui_activemessageconfigdialog.h"

#include "hexeditdialog.h"
#include "activeperiodicmessage.h"

#include <QComboBox>
#include <QCheckBox>
#include <QLineEdit>

#include <QDebug>

#define kCycMsgMaxRow 16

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


ActiveMessageConfigDialog::ActiveMessageConfigDialog(const QList<ActivePeriodicMessage> &activePeriodicMessageList, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ActiveMessageConfigDialog)
{
    ui->setupUi(this);
    initActiveMessageConfigDialog(activePeriodicMessageList);
}

ActiveMessageConfigDialog::~ActiveMessageConfigDialog()
{
    delete ui;
}

void ActiveMessageConfigDialog::getActivePeriodicMessageList(QList<ActivePeriodicMessage> &activePeriodicMessageList)
{
    activePeriodicMessageList.clear();
    if (exec() == QDialog::Accepted)
    {
        int row = ui->tableWidget_periodicMessage->rowCount();
        for (int i = 0; i < row; i++)
        {
            auto checkBox_Enable = dynamic_cast<QWidget*>(ui->tableWidget_periodicMessage->cellWidget(i, 0));
            auto lineEdit_Delay = ui->tableWidget_periodicMessage->item(i, 1);
            auto lineEdit_Period = ui->tableWidget_periodicMessage->item(i, 2);
            auto combox_FrameType = dynamic_cast<QComboBox*>(ui->tableWidget_periodicMessage->cellWidget(i, 3));
            auto checkBox_Brs = dynamic_cast<QWidget*>(ui->tableWidget_periodicMessage->cellWidget(i, 4));
            auto lineEdit_Id = ui->tableWidget_periodicMessage->item(i, 5);
            auto combox_Length = dynamic_cast<QComboBox*>(ui->tableWidget_periodicMessage->cellWidget(i, 6));
            auto lineEdit_Data = ui->tableWidget_periodicMessage->item(i, 7);
            if (!checkBox_Enable || !lineEdit_Delay || !lineEdit_Period || !combox_FrameType || !checkBox_Brs || !lineEdit_Id
                    || !combox_Length || !lineEdit_Data)
                continue;
            ActivePeriodicMessage activeMessage;
            auto checkbox = getPackageCb(checkBox_Enable);
            if (!checkbox)
                continue;

            activeMessage.setEnable(checkbox->isChecked());
            if (lineEdit_Delay->text().isEmpty())
                continue;
            activeMessage.setMessageDelay(lineEdit_Delay->text().toInt());
            if (lineEdit_Period->text().isEmpty())
                continue;
            activeMessage.setMessagePeriod(lineEdit_Period->text().toInt());
            activeMessage.setFrameType(combox_FrameType->currentText() == "CAN FD");
            checkbox = getPackageCb(checkBox_Brs);
            if (!checkbox)
                continue;
            activeMessage.enableBrs(checkbox->isChecked());
            if (lineEdit_Id->text().isEmpty())
                continue;
            activeMessage.setMessageId(lineEdit_Id->text().toInt(nullptr, 16));
            activeMessage.setDataLength(combox_Length->currentText().toInt());
            if (lineEdit_Data->text().isEmpty())
                continue;
            activeMessage.setData(lineEdit_Data->text().toLatin1());
            activePeriodicMessageList.push_back(activeMessage);
        }
    }
}

void ActiveMessageConfigDialog::initActiveMessageConfigDialog(const QList<ActivePeriodicMessage> &activePeriodicMessageList)
{
    ui->tableWidget_periodicMessage->setStyleSheet("QHeaderView::section{background:#C6C6C6;}"
                                      "QTableCornerButton::section{background:#C6C6C6;}");
    ui->tableWidget_periodicMessage->setRowCount(kCycMsgMaxRow);
    QVector<int> widths = {
        56, 56, 56, 90, 65, 70, 60, 200,100,70
    };

    for (int i = 0; i < widths.size(); ++i)
    {
        ui->tableWidget_periodicMessage->setColumnWidth(i, widths[i]);
    }
    // 通用的信号连接逻辑，减少重复代码 (jyq)
    auto connectTypeCb = [](QComboBox *typeCb, QCheckBox *brsCb, QComboBox *dataLen, QTableWidgetItem *dataItem)
    {
        connect(brsCb, &QCheckBox::clicked, [typeCb, brsCb](){
            if (typeCb->currentText() == "CAN STD")
                brsCb->setChecked(false);
        });
        connect(typeCb, &QComboBox::currentTextChanged, [brsCb](const QString &text){
            if(text == "CAN STD")
            {
                brsCb->setChecked(false);
            }
        });

        connect(typeCb, &QComboBox::currentTextChanged, [dataLen](const QString &text){
            dataLen->clear();
            for (int i = 0; i <= 8; ++i)
                dataLen->addItem(QString::number(i));
            if (text == "CAN FD")
            {
                QList<int> additionalOptions = {12, 16, 20, 24, 32, 48, 64};
                for (int option : additionalOptions)
                {
                    dataLen->addItem(QString::number(option));
                }
            }
        });

        QObject::connect(dataLen, &QComboBox::currentTextChanged, [dataItem](const QString &text) {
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
        typeCb->addItems(QStringList() << "CAN STD" << "CAN FD");
        QComboBox *dataLen = new QComboBox;
        dataLen->addItems(QStringList() << "0" << "1" << "2" << "3" << "4" << "5" << "6" << "7");
        QCheckBox *brsCb = new QCheckBox;
        QTableWidgetItem *idItem = new QTableWidgetItem;
        idItem->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem *dataItem = new QTableWidgetItem;

        ui->tableWidget_periodicMessage->setCellWidget(i, 0, packageCb(enableCb));
        ui->tableWidget_periodicMessage->setItem(i, 1, delayItem);
        ui->tableWidget_periodicMessage->setItem(i, 2, periodItem);
        ui->tableWidget_periodicMessage->setCellWidget(i, 3, typeCb);
        ui->tableWidget_periodicMessage->setCellWidget(i, 4, packageCb(brsCb));
        ui->tableWidget_periodicMessage->setItem(i, 5, idItem);
        ui->tableWidget_periodicMessage->setCellWidget(i, 6, dataLen);
        ui->tableWidget_periodicMessage->setItem(i, 7, dataItem);


        dataItem->setFlags(dataItem->flags() & ~Qt::ItemIsEditable);  // 设置为不可编辑
        // 连接信号槽
        connectTypeCb(typeCb, brsCb, dataLen, dataItem);
    }
//     连接双击事件到槽函数
    connect(ui->tableWidget_periodicMessage, &QTableWidget::cellDoubleClicked, this, &ActiveMessageConfigDialog::handleCellDoubleClicked);
    for (int i = 0; i < activePeriodicMessageList.size(); i++)
    {
        auto checkBox_Enable = dynamic_cast<QWidget*>(ui->tableWidget_periodicMessage->cellWidget(i, 0));
        auto lineEdit_Delay = ui->tableWidget_periodicMessage->item(i, 1);
        auto lineEdit_Period = ui->tableWidget_periodicMessage->item(i, 2);
        auto combox_FrameType = dynamic_cast<QComboBox*>(ui->tableWidget_periodicMessage->cellWidget(i, 3));
        auto checkBox_Brs = dynamic_cast<QWidget*>(ui->tableWidget_periodicMessage->cellWidget(i, 4));
        auto lineEdit_Id = ui->tableWidget_periodicMessage->item(i, 5);
        auto combox_Length = dynamic_cast<QComboBox*>(ui->tableWidget_periodicMessage->cellWidget(i, 6));
        auto lineEdit_Data = ui->tableWidget_periodicMessage->item(i, 7);
        if (!checkBox_Enable || !lineEdit_Delay || !lineEdit_Period || !combox_FrameType || !checkBox_Brs || !lineEdit_Id
                || !combox_Length || !lineEdit_Data)
            continue;

        ActivePeriodicMessage activeMessage = activePeriodicMessageList[i];
        auto checkbox = getPackageCb(checkBox_Enable);
        if (!checkbox)
            continue;
        checkbox->setChecked(activeMessage.isEnable());
        lineEdit_Delay->setText(QString::number(activeMessage.getMessageDelay()));
        lineEdit_Period->setText(QString::number(activeMessage.getMessagePeriod()));
        combox_FrameType->setCurrentIndex(activeMessage.getFrameType());
        checkbox = getPackageCb(checkBox_Brs);
        if (!checkbox)
            continue;
        checkbox->setChecked(activeMessage.isEnableBrs());
        lineEdit_Id->setText(QString("0x%1").arg(QString::number(activeMessage.getMessageId(), 16)));
        combox_Length->setCurrentText(QString::number(activeMessage.getDataLenght()));
        lineEdit_Data->setText(activeMessage.getData());
    }
}

void ActiveMessageConfigDialog::handleCellDoubleClicked(int row, int column)
{
    if (column == 7)  // 检查是否双击了 dataItem 所在的列
    {
        QTableWidgetItem *dataItem = ui->tableWidget_periodicMessage->item(row, column);
        QComboBox *typeCb = dynamic_cast<QComboBox*>(ui->tableWidget_periodicMessage->cellWidget(row, 3));
        bool isFd = typeCb->currentText() == "CAN STD"? false: true;
        if (!typeCb) return;
        if (dataItem)
        {
            QByteArray byteArray = QByteArray::fromHex(dataItem->text().remove(' ').toUtf8());
            HexEditDialog dialog(&byteArray, isFd, this);
            connect(&dialog,&HexEditDialog::modelSourceArraySizeChanged,[=](int size){
                QWidget *dataLenWidget{ui->tableWidget_periodicMessage->cellWidget(row,6)};
                if(dataLenWidget==nullptr) return;
                QComboBox *combox{dynamic_cast<QComboBox*>(dataLenWidget)};
                if(combox==nullptr) return;
                combox->setCurrentText(QString::number(size));
                qDebug() << size;
            });
            dialog.setWindowTitle(tr("Data Setting"));

            if (dialog.exec() == QDialog::Rejected) {
                QString editedText = QString::fromUtf8(byteArray.toHex().toUpper());
                dataItem->setText(editedText);
            }
        }
    }
}
