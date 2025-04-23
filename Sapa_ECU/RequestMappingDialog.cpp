#include "RequestMappingDialog.h"
#include "ui_RequestMappingDialog.h"
#include "lasaLog.h"

RequestMappingDialog::RequestMappingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RequestMappingDialog)
{
    ui->setupUi(this);
    //setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
    initUi();
}

RequestMappingDialog::~RequestMappingDialog()
{
    delete ui;
}

QPair<QString, QString> RequestMappingDialog::getSelected()
{
    if(ui->tableView->currentIndex().isValid())
    {
        return m_model.getData(ui->tableView->currentIndex());
    }
    else
    {
        sawarn<<"current index invalid.";
        return qMakePair<QString,QString>("","");
    }
}

void RequestMappingDialog::initUi()
{
    ui->tableView->setModel(&m_model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
}

void RequestMappingDialog::on_pushButtonOk_clicked()
{
    accept();
}

void RequestMappingDialog::on_pushButtonCancel_clicked()
{
    reject();
}

void RequestMappingDialog::on_tableView_doubleClicked(const QModelIndex &index)
{
    Q_UNUSED(index);
    accept();
}
