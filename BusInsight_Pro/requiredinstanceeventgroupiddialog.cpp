#include "requiredinstanceeventgroupiddialog.h"
#include "ui_requiredinstanceeventgroupiddialog.h"

RequiredInstanceEventGroupIdDialog::RequiredInstanceEventGroupIdDialog(const QList<QString> &eventGrpIds, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RequiredInstanceEventGroupIdDialog)
{
    ui->setupUi(this);
    fillEventGroupIdCombox(eventGrpIds);
}

RequiredInstanceEventGroupIdDialog::~RequiredInstanceEventGroupIdDialog()
{
    delete ui;
}

int RequiredInstanceEventGroupIdDialog::getComboxStr(QString &selectEventGrp)
{
    if(exec()!=QDialog::Accepted) return -1;
    selectEventGrp = ui->comboBox->currentText();
    return 0;
}

void RequiredInstanceEventGroupIdDialog::fillEventGroupIdCombox(const QList<QString> &eventGrpIds)
{
    for(auto &evgrpId : eventGrpIds)
    {
        ui->comboBox->addItem(evgrpId);
    }
    ui->comboBox->addItem("All EventGroup");
}
