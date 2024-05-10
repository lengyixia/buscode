#include "FrMsgEditor.h"
#include "ui_FrMsgEditor.h"

FrMsgEditor::FrMsgEditor(const QStringList& chNameList,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FrMsgEditor)
{
    ui->setupUi(this);
    ui->comboBox_chNames->clear();
    for(const auto& item:chNameList)
    {
        if(item[0]=='f'||item[0]=='F')
            ui->comboBox_chNames->addItem(item);
    }
}

FrMsgEditor::~FrMsgEditor()
{
    delete ui;
}

bool FrMsgEditor::getEnableMsg() const
{
    return ui->checkBox_enable->isChecked();
}

QString FrMsgEditor::getChName() const
{
    return ui->comboBox_chNames->currentText();
}

quint32 FrMsgEditor::getMsgID() const
{
    return ui->lineEdit_msgID->text().toUInt(nullptr,16);
}

quint32 FrMsgEditor::getOffset() const
{
    return ui->comboBox_offset->currentText().toUInt(nullptr,16);
}

quint32 FrMsgEditor::getRepetition() const
{
    return ui->comboBox_repetition->currentText().toUInt(nullptr,16);
}

QByteArray FrMsgEditor::getData() const
{
    QByteArray result;
    if(ui->lineEdit_0->isEnabled())
    {
        result.append(ui->lineEdit_0->text().toUInt(nullptr,16));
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

void FrMsgEditor::onFrChNameChanged(const QStringList &chNameList)
{
    ui->comboBox_chNames->clear();
    for(const auto& item:chNameList)
    {
        if(item[0]=='f'||item[0]=='F')
        ui->comboBox_chNames->addItem(item);
    }
}
