#include "MGraphicsWindow.h"
#include "ui_MGraphicsWindow.h"

MGraphicsWindow::MGraphicsWindow(QWidget *parent) :
    McViewBase(parent),
    ui(new Ui::MGraphicsWindow)
{
    ui->setupUi(this);
}

MGraphicsWindow::~MGraphicsWindow()
{
    delete ui;
}
