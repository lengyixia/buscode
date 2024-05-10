#include "TableHorizontalHeader.h"
#include "ui_TableHorizontalHeader.h"

TableHorizontalHeader::TableHorizontalHeader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TableHorizontalHeader)
{
    ui->setupUi(this);
}

TableHorizontalHeader::~TableHorizontalHeader()
{
    delete ui;
}
