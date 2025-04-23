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
    ui->lineEdit->setText(data);
}

void ResponseWidget::on_toolButton_clicked()
{
    if(nullptr==m_mappingDialog)
    {
        m_mappingDialog=new ResponseMappingDialog;
    }
    if(QDialog::Accepted==m_mappingDialog->exec())
    {
        auto &&selectedData{m_mappingDialog->getSelected()};
        ui->lineEdit->setText(selectedData.first);
        ui->textBrowser->setText(selectedData.second);
    }
}
