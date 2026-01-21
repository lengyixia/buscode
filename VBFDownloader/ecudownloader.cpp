#include "ecudownloader.h"
#include "ui_ecudownloader.h"

ECUDownloader::ECUDownloader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ECUDownloader)
{
    ui->setupUi(this);
}

ECUDownloader::~ECUDownloader()
{
    delete ui;
}
