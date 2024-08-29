#include "MValueWindow.h"
#include "ui_MValueWindow.h"
#include"lasaLog.h"
MValueWindow::MValueWindow(QWidget *parent) :
    McViewBase(parent),
    ui(new Ui::MValueWindow)
{
    ui->setupUi(this);
}

MValueWindow::~MValueWindow()
{
    delete ui;
}
