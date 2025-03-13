#include"HelpDialog.h"
#include"ui_HelpDialog.h"
#include"lasaLog.h"
#include<QFile>

HelpDialog::HelpDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HelpDialog)
{
    ui->setupUi(this);
    QFile file{":/resource/SapaPyLib_Jedi/index.html"};
    if(!file.open(QIODevice::ReadOnly))
    {
        sabug<<"open failed.";
    }
    ui->textBrowserContent->setHtml(file.readAll());
}

HelpDialog::~HelpDialog()
{
    delete ui;
}

void HelpDialog::on_lineEditFilter_editingFinished()
{
    ui->textBrowserContent->find(ui->lineEditFilter->text());
}
