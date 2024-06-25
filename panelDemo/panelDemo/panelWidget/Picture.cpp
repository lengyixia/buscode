#include "Picture.h"
#include "ui_Picture.h"

Picture::Picture(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Picture)
{
    ui->setupUi(this);
}

Picture::~Picture()
{
    delete ui;
}
