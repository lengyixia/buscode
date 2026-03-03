#include "analoginput.h"
#include "ui_analoginput.h"
#include "iodeviceinfo.h"

AnalogInput::AnalogInput(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AnalogInput)
{
    ui->setupUi(this);
    setWindowTitle("Analog Input");
}

AnalogInput::~AnalogInput()
{
    delete ui;
}

void AnalogInput::on_rb_bufferMode_toggled(bool checked)
{
    if (checked)
        ui->stackedWidget->setCurrentIndex(0);
}

void AnalogInput::on_rb_instantMode_toggled(bool checked)
{
    if (checked)
        ui->stackedWidget->setCurrentIndex(1);
}

void AnalogInput::on_pb_apply_clicked()
{
    // 使能通道
    QList<tagAIEnable> tagAIEnables;
    tagAIEnables.push_back({0, ui->gb_bch0->isChecked()});
    tagAIEnables.push_back({1, ui->gb_bch1->isChecked()});
    IODeviceInfo::getInstance().setAIEnable(tagAIEnables);
    QList<tagSAIVolRange> saiVolRanges;
    if (ui->gb_bch0->isChecked())
    {
        saiVolRanges.push_back({0, AIVolRange(ui->cb_brange0->currentIndex())});
    }
    if (ui->gb_bch1->isChecked())
    {
        saiVolRanges.push_back({1, AIVolRange(ui->cb_brange1->currentIndex())});
    }
    // 设置AI电压范围
    IODeviceInfo::getInstance().setAIVoltageRange(saiVolRanges);
    // 设置段长度、段技术
    IODeviceInfo::getInstance().setAIAutoAcquisitionPara(ui->le_segCount->text().toUInt(), ui->le_segLength->text().toUInt());
    IODeviceInfo::getInstance().setAIAcquisitionFrq(ui->le_frequence->text().toUInt());
}

void AnalogInput::on_pb_cancel_clicked()
{
    reject();
}
