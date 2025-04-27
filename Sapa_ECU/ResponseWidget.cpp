#include "ResponseWidget.h"
#include "ui_ResponseWidget.h"

ResponseMappingDialog *ResponseWidget::m_mappingDialog{nullptr};

ResponseWidget::ResponseWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ResponseWidget)
{
    ui->setupUi(this);
}

ResponseWidget::~ResponseWidget()
{
    delete ui;
}

void ResponseWidget::setResponseData(const QString &data)
{
    //ui->lineEdit->setText(data);
}

void ResponseWidget::setRequestDataItem(const QTableWidgetItem * requestDataItem)
{
    m_requestDataItem=requestDataItem;
}

void ResponseWidget::on_toolButton_clicked()
{
    if(nullptr==m_mappingDialog)
    {
        m_mappingDialog=new ResponseMappingDialog;
    }
    m_mappingDialog->setRequestDataItem(m_requestDataItem);
    if(QDialog::Accepted==m_mappingDialog->exec())
    {
        auto &&selectedData{m_mappingDialog->getSelected()};
        emit sigResponseDataChanged(selectedData);
    }
}
