#include "CurveWindow.h"
#include "ui_CurveWindow.h"

CurveWindow::CurveWindow(QWidget *parent) :
    McViewBase(parent),
    ui(new Ui::CurveWindow)
{
    ui->setupUi(this);
}

CurveWindow::~CurveWindow()
{
    delete ui;
}
