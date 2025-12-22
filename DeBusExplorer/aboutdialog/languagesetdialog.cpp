#include "languagesetdialog.h"
#include "ui_languagesetdialog.h"

LanguageSetDialog::LanguageSetDialog(bool siChinese, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LanguageSetDialog)
{
    ui->setupUi(this);
    if(siChinese)
        ui->radioButton_2->setChecked(true);

}

LanguageSetDialog::~LanguageSetDialog()
{
    delete ui;
}

LANGUAGE LanguageSetDialog::getSelectedLanguage() const
{
    LANGUAGE la=Eng;
    if(ui->radioButton->isChecked())
        la=Eng;
    if(ui->radioButton_2->isChecked())
        la=Ch;
    return la;
}
