#include "getselectslotsdialog.h"
#include "ui_getselectslotsdialog.h"

GetSelectSlotsDialog::GetSelectSlotsDialog(const QStringList &maskList, bool flag, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GetSelectSlotsDialog)
{
    ui->setupUi(this);
    ui->widget->setPortNum(32, 0x9ef2bb, 0x777877, "Checked", "UnChecked");
    if (flag)
    {
        QList<quint8> buttonStates;
        if (maskList.size() != 4)
            return;
        for (const auto &mask: maskList)
        {
            buttonStates.push_back(mask.toUInt(nullptr, 16));
        }
        QList<quint8> buttonStateSettings;
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        buttonStateSettings.push_back(0);
        int index = 0;
        for (const auto &buttonState: buttonStates)
        {
            buttonStateSettings[index * 8] = buttonState & 0x80;
            buttonStateSettings[index * 8 + 1] = buttonState & 0x40;
            buttonStateSettings[index * 8 + 2] = buttonState & 0x20;
            buttonStateSettings[index * 8 + 3] = buttonState & 0x10;
            buttonStateSettings[index * 8 + 4] = buttonState & 0x08;
            buttonStateSettings[index * 8 + 5] = buttonState & 0x04;
            buttonStateSettings[index * 8 + 6] = buttonState & 0x02;
            buttonStateSettings[index * 8 + 7] = buttonState & 0x01;
            index ++;
        }
        ui->widget->setButtonState(buttonStateSettings);
    }
    else
    {
        QList<quint8> buttonStates;
        for (const auto &mask: maskList)
        {
            buttonStates.push_back(mask.toUInt(nullptr));
        }
        ui->widget->setButtonState(buttonStates);
    }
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
