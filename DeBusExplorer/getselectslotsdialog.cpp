#include "getselectslotsdialog.h"
#include "ui_getselectslotsdialog.h"

GetSelectSlotsDialog::GetSelectSlotsDialog(const QStringList &maskList, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GetSelectSlotsDialog)
{
    ui->setupUi(this);
    ui->widget->setPortNum(32, 0x9ef2bb, 0x777877, "Checked", "UnChecked");

    QList<quint8> buttonStates;
    for (int i = 0; i < 32; ++i) {
        buttonStates.append(0);
    }
    for (const auto &mask: maskList)
    {
        auto buttonIndex = mask.toUInt(nullptr);
        if (buttonIndex < 32)
        {
            buttonStates[buttonIndex] = 1;
        }
    }
    ui->widget->setButtonState(buttonStates);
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
        result[i / 8] |= buttonStates[i] << (7 - i % 8);
    }
    return result;
}

QList<uint8_t> GetSelectSlotsDialog::getSelectSlotsExt()
{
    QList<uint8_t> result;
    if (exec() != QDialog::Accepted)
        return result;
    auto buttonStates = ui->widget->getButtonState();
    for (int i = 0; i < buttonStates.size(); i++)
    {
        if (buttonStates[i])
            result.push_back(i);
    }
    return result;
}

GetSelectSlotsDialog::~GetSelectSlotsDialog()
{
    delete ui;
}
