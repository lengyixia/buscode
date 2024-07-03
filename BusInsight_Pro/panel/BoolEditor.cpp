#include "BoolEditor.h"
#include "ui_BoolEditor.h"

BoolEditor::BoolEditor(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BoolEditor)
{
    ui->setupUi(this);
}

BoolEditor::~BoolEditor()
{
    delete ui;
}

void BoolEditor::setTrueText(const QString &text)
{
    ui->radioButton_true->setText(text);
}

void BoolEditor::setFalseText(const QString &text)
{
    ui->radioButton_false->setText(text);
}

void BoolEditor::setValue(const bool value)
{
    if(value)
    {
        ui->radioButton_true->setChecked(true);
    }
    else
    {
        ui->radioButton_false->setChecked(true);
    }
}

void BoolEditor::on_radioButton_true_clicked(bool checked)
{
    emit sigValueChanged(checked);
}

void BoolEditor::on_radioButton_false_clicked(bool checked)
{
    emit sigValueChanged(!checked);
}
