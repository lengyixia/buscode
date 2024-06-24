#include "ledbutton.h"
#include "ui_ledbutton.h"

LEDButton::LEDButton(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LEDButton)
{
    ui->setupUi(this);
}

LEDButton::~LEDButton()
{
    delete ui;
}
