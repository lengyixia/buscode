#include "ComboBox.h"
#include "ui_ComboBox.h"

ComboBox::ComboBox(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComboBox)
{
    ui->setupUi(this);
}

ComboBox::~ComboBox()
{
    delete ui;
}
