#include "RequestWidget.h"
#include "ui_RequestWidget.h"

RequestMappingDialog *RequestWidget::m_mappingDialog{nullptr};

RequestWidget::RequestWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RequestWidget)
{
    ui->setupUi(this);
}

RequestWidget::~RequestWidget()
{
    delete ui;
}

void RequestWidget::setRequestData(const QString &data)
{
    //ui->lineEdit->setText(data);
}

void RequestWidget::on_toolButton_clicked()
{
    if(nullptr==m_mappingDialog)
    {
        m_mappingDialog=new RequestMappingDialog{this};
    }
    if(QDialog::Accepted==m_mappingDialog->exec())
    {
        auto &&selectedData{m_mappingDialog->getSelected()};
        //ui->lineEdit->setText(selectedData.first);
        //ui->textBrowser->setText(selectedData.second);
        emit sigRequestDataChanged(selectedData);
    }
}
