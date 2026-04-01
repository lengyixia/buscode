#include "getselectslotsdialog.h"
#include "ui_getselectslotsdialog.h"

GetSelectSlotsDialog::GetSelectSlotsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GetSelectSlotsDialog)
{
    ui->setupUi(this);
    ui->widget->setPortNum(32, 0x9ef2bb, 0x777877, "Input Mode", "Output Mode");
}

QList<uint8_t> GetSelectSlotsDialog::getSelectSlots()
{
    QList<uint8_t> result;
    result.push_back(0);
    result.push_back(0);
    result.push_back(0);
    result.push_back(0);
    if (exec() != QDialog::Accepted)
        return result;
    auto buttonStates = ui->widget->getButtonState();
    for (int i = 0; i < buttonStates.size(); i++)
    {
        result[i / 8] |= buttonStates[i] << i % 8;
    }
    return result;
}

GetSelectSlotsDialog::~GetSelectSlotsDialog()
{
    delete ui;
}
