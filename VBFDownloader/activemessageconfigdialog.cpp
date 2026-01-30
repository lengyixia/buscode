#include "activemessageconfigdialog.h"
#include "ui_activemessageconfigdialog.h"

#include "activemessagemodel.h"

ActiveMessageConfigDialog::ActiveMessageConfigDialog(QList<ActivePeriodicMessage *> &activePeriodMessageList, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ActiveMessageConfigDialog),
    m_activePeriodicMessageList(activePeriodMessageList)
{
    ui->setupUi(this);
    m_model = new ActiveMessageModel(m_activePeriodicMessageList, this);
    ui->tableView->setModel(m_model);
}

ActiveMessageConfigDialog::~ActiveMessageConfigDialog()
{
    delete ui;
}
