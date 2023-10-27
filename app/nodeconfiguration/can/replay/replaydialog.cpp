#include "replaydialog.h"
#include "ui_replaydialog.h"
#include <QFileDialog>

ReplayDialog::ReplayDialog(const Channel &chn,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReplayDialog),
    m_channel(chn)
{
    ui->setupUi(this);
}

ReplayDialog::~ReplayDialog()
{
    delete ui;
}

void ReplayDialog::on_sliderMultiple_valueChanged(int value)
{
    ui->lbMultipleValue->setText(QString::number(value));
}

void ReplayDialog::on_btnBoxReplay_accepted()
{
    ReplayInfo info;
    info.filePath = ui->lineEdit->text();
    info.isOnline = ui->rbOnline->isChecked();
    info.cycles = ui->spinBoxReplayCycles->value();
    info.speed = ui->sliderMultiple->value();
    info.dir = ui->rbReplayTxEnable->isChecked() ? 1 :
               ui->rbReplayRxEnable->isChecked() ? 2 : 3;

    emit completeSetting(info,true);
}

void ReplayDialog::on_pbLoadReplayFile_clicked()
{
//    QString fileName = QFileDialog::getOpenFileName(
//                this,
//                tr("Open Log file"),
//                "./",
//                tr("BusInsight Log Files (*.blf)"));
    QString fileName = "C:/Users/dingyu/Desktop/log_CAN tx 67min.blf";
    ui->lineEdit->setText(fileName);
}

void ReplayDialog::on_btnBoxReplay_rejected()
{
    emit completeSetting(ReplayInfo(),false);
}
