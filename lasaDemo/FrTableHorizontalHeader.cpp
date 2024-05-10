#include "FrTableHorizontalHeader.h"
#include "ui_FrTableHorizontalHeader.h"

FrTableHorizontalHeader::FrTableHorizontalHeader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FrTableHorizontalHeader)
{
    ui->setupUi(this);
}

FrTableHorizontalHeader::~FrTableHorizontalHeader()
{
    delete ui;
}
