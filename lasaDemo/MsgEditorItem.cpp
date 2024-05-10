#include "MsgEditorItem.h"
#include "ui_MsgEditorItem.h"
#include<QPalette>
#include<QStack>
#include<QSpacerItem>
#include<QHBoxLayout>
#include<QDebug>

MsgEditorItem::MsgEditorItem(const QStringList& chNameList,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MsgEditorItem)
{
    ui->setupUi(this);
    ui->comboBox_chNames->addItems(chNameList);
}

MsgEditorItem::~MsgEditorItem()
{
    delete ui;
}

MessageType MsgEditorItem::getMessage() const
{
    MessageType message=std::make_tuple(ui->lineEdit_msgName->text().toUInt(nullptr,16),
                                          ui->lineEdit_msgID->text().toUInt(nullptr,16),
                                          ui->comboBox_chNames->currentText().toStdString(),
                                          ui->comboBox_canType->currentText().toStdString(),
                                          ui->checkBox_enableBrs->isChecked(),
                                          ui->comboBox_dataLen->currentIndex(),
                                          ui->checkBox_enableMsg->isChecked(),
                                          ui->spinBox_cycle->value(),
                                          ui->spinBox_delay->value(),
                                          ui->spinBox_time->value(),
                                          ui->lineEdit_0->text().toUInt(nullptr,16),
                                          ui->lineEdit_1->text().toUInt(nullptr,16),
                                          ui->lineEdit_2->text().toUInt(nullptr,16),
                                          ui->lineEdit_3->text().toUInt(nullptr,16),
                                          ui->lineEdit_4->text().toUInt(nullptr,16),
                                          ui->lineEdit_5->text().toUInt(nullptr,16),
                                          ui->lineEdit_6->text().toUInt(nullptr,16),
                                          ui->lineEdit_7->text().toUInt(nullptr,16));
    return message;

}

quint8 MsgEditorItem::getMsgName() const
{
    return ui->lineEdit_msgName->text().toUInt(nullptr,16);
}

quint8 MsgEditorItem::getMsgID() const
{
    return ui->lineEdit_msgID->text().toUInt(nullptr,16);
}

QString MsgEditorItem::getChName() const
{
    return ui->comboBox_chNames->currentText();
}

QString MsgEditorItem::getCanType() const
{
    return ui->comboBox_canType->currentText();
}

bool MsgEditorItem::getEnableBrs() const
{
    return ui->checkBox_enableBrs->isChecked();
}

int MsgEditorItem::getDataLen() const
{
    return ui->comboBox_dataLen->currentIndex();
}

bool MsgEditorItem::getEnableMsg() const
{
    return ui->checkBox_enableMsg->isChecked();
}

QByteArray MsgEditorItem::getData()
{
    QByteArray result;
    if(ui->lineEdit_0->isEnabled())
    {
        result.append(ui->lineEdit_0->text().toUInt(nullptr,16));
        qDebug()<<"ui->lineEdit_0->text().toUInt(nullptr,16):"<<ui->lineEdit_0->text().toUInt(nullptr,16);
    }
    if(ui->lineEdit_1->isEnabled())
    {
        result.append(ui->lineEdit_1->text().toUInt(nullptr,16));
    }
    if(ui->lineEdit_2->isEnabled())
    {
        result.append(ui->lineEdit_2->text().toUInt(nullptr,16));
    }
    if(ui->lineEdit_3->isEnabled())
    {
        result.append(ui->lineEdit_3->text().toUInt(nullptr,16));
    }
    if(ui->lineEdit_4->isEnabled())
    {
        result.append(ui->lineEdit_4->text().toUInt(nullptr,16));
    }
    if(ui->lineEdit_5->isEnabled())
    {
        result.append(ui->lineEdit_5->text().toUInt(nullptr,16));
    }
    if(ui->lineEdit_6->isEnabled())
    {
        result.append(ui->lineEdit_6->text().toUInt(nullptr,16));
    }
    if(ui->lineEdit_7->isEnabled())
    {
        result.append(ui->lineEdit_7->text().toUInt(nullptr,16));
    }

    return result;
}

void MsgEditorItem::onChNameChanged(const QStringList &chNameList)
{
    ui->comboBox_chNames->clear();
    for(const auto& item:chNameList)
    {
        if(item[0]=='f'||item[0]=='F')
            continue;
        ui->comboBox_chNames->addItem(item);
    }
}



void MsgEditorItem::on_comboBox_dataLen_currentTextChanged(const QString &arg1)
{

}


void MsgEditorItem::on_comboBox_dataLen_currentIndexChanged(int index)
{
    QStack<QLineEdit*> lineEditStack;
    lineEditStack.push(ui->lineEdit_0);
    lineEditStack.push(ui->lineEdit_1);
    lineEditStack.push(ui->lineEdit_2);
    lineEditStack.push(ui->lineEdit_3);
    lineEditStack.push(ui->lineEdit_4);
    lineEditStack.push(ui->lineEdit_5);
    lineEditStack.push(ui->lineEdit_6);
    lineEditStack.push(ui->lineEdit_7);
    for(auto &item:lineEditStack)
    {
        item->setEnabled(true);
    }
    for(int i=0;i!=index;++i)
    {
        lineEditStack.pop()->setEnabled(false);
        /*auto hideItem{lineEditStack.pop()};
        auto pos{layout()->indexOf(hideItem)};
        auto width{hideItem->width()};
        auto height{hideItem->height()};
        hideItem->hide();
         dynamic_cast<QHBoxLayout*>(layout())->add
        dynamic_cast<QHBoxLayout*>(layout())->addItem(new QSpacerItem{width, height})*/;
    }
}

void MsgEditorItem::onSetDataLen(QStack<QLineEdit *> &lineEditStack,int hideNum)
{
    for(int i=0;i!=hideNum;++i)
    {
        lineEditStack.pop()->hide();
    }
}


void MsgEditorItem::on_comboBox_canType_currentTextChanged(const QString &arg1)
{

}


void MsgEditorItem::on_comboBox_chNames_currentTextChanged(const QString &arg1)
{
    auto chName{arg1.toLower()};
    if(chName[0]=='l')
    {
        ui->comboBox_canType->setEnabled(false);
        ui->checkBox_enableBrs->setEnabled(false);
        ui->spinBox_cycle->setEnabled(false);
    }
    else
    {
        ui->comboBox_canType->setEnabled(true);
        ui->checkBox_enableBrs->setEnabled(true);
        ui->spinBox_cycle->setEnabled(true);
    }
}

