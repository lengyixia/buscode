#include "panelwidget.h"
#include "ui_panelwidget.h"

PanelWidget::PanelWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelWidget)
{
    ui->setupUi(this);
}

PanelWidget::~PanelWidget()
{
    delete ui;
}
