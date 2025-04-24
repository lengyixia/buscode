#include "ResponseMappingDialog.h"
#include "ui_ResponseMappingDialog.h"
#include"lasaLog.h"

ResponseMappingDialog::ResponseMappingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ResponseMappingDialog)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
    initUi();
}

ResponseMappingDialog::~ResponseMappingDialog()
{
    delete ui;
}

QPair<QString, QString> ResponseMappingDialog::getSelected()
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

void ResponseMappingDialog::setRequestDataItem(const QTableWidgetItem * requestDataItem)
{
    m_model.setRequestDataItem(requestDataItem);
}

void ResponseMappingDialog::on_pushButtonOk_clicked()
{
    accept();
}

void ResponseMappingDialog::on_pushButtonCancel_clicked()
{
    reject();
}

void ResponseMappingDialog::on_tableView_doubleClicked(const QModelIndex &index)
{
    Q_UNUSED(index);
    accept();
}

void ResponseMappingDialog::initUi()
{
    ui->tableView->setModel(&m_model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
}
