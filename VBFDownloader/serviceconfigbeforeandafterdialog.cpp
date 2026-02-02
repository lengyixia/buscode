#include "serviceconfigbeforeandafterdialog.h"
#include "ui_serviceconfigbeforeandafterdialog.h"

ServiceConfigBeforeAndAfterDialog::ServiceConfigBeforeAndAfterDialog(QList<UserDefineService> &serviceBefore, QList<UserDefineService> &serviceAfter, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ServiceConfigBeforeAndAfterDialog),
    m_serviceBefore(serviceBefore), m_serviceAfter(serviceAfter)
{
    ui->setupUi(this);
}

ServiceConfigBeforeAndAfterDialog::~ServiceConfigBeforeAndAfterDialog()
{
    delete ui;
}

void ServiceConfigBeforeAndAfterDialog::on_toolButton_bAddServiec_clicked()
{

}

void ServiceConfigBeforeAndAfterDialog::on_toolButton_bDeleteService_clicked()
{

}

void ServiceConfigBeforeAndAfterDialog::on_toolButton_bUpperService_clicked()
{

}

void ServiceConfigBeforeAndAfterDialog::on_toolButton_aAddServiec_clicked()
{

}

void ServiceConfigBeforeAndAfterDialog::on_toolButton_aDeleteService_clicked()
{

}

void ServiceConfigBeforeAndAfterDialog::on_toolButton_aUpperService_clicked()
{

}

void ServiceConfigBeforeAndAfterDialog::addServiceOnTablewidget(QTableWidget *widget, int widgetFlag)
{

}
