#include "fillstartaddressdialog.h"
#include "ui_fillstartaddressdialog.h"

FillStartAddressDialog::FillStartAddressDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FillStartAddressDialog)
{
    ui->setupUi(this);
}

bool FillStartAddressDialog::getStartAddress(uint32_t &startAddress)
{
    exec();
    QString hexStr = ui->lineEdit->text();
    if (hexStr.isEmpty())
        return false;
    startAddress = hexStr.toUInt(nullptr, 16);
    return true;
}

FillStartAddressDialog::~FillStartAddressDialog()
{
    delete ui;
}
