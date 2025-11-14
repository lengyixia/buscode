#include "settingsdialog.h"
#include "ui_settingsdialog.h"
#include "settingsmanager.h"
#include <QDir>
#include "canconnmanager.h"

extern bool showWindow;
SettingsDialog::SettingsDialog(int tcpport, int udpport, int loglevel, int logdest, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);
    ui->spinBox->setValue(tcpport);
    ui->spinBox_2->setValue(udpport);
    ui->cbLogLevel->setCurrentIndex(loglevel);
    ui->cbLogOutput->setCurrentIndex(logdest);
    ui->asUi->setChecked(showWindow);
    ui->asService->setChecked(!showWindow);

    ui->spinBox_3->setValue(CANConnManager::instance()->getUdpDetectSelfPort());
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::saveSettings()
{
    QSettings settings(SettingsManager::getConfigFilePath(),QSettings::IniFormat);

    if (ui->chkLogSave->isChecked()) {
        settings.setValue(QStringLiteral("logOutput"), ui->cbLogOutput->currentIndex());
        settings.setValue(QStringLiteral("logLevel"), ui->cbLogLevel->currentIndex());
    }
    settings.setValue("LaunchMode",ui->asUi->isChecked());
}

void SettingsDialog::on_buttonBox_accepted()
{
    emit logConfigChanged(ui->cbLogLevel->currentIndex(),ui->cbLogOutput->currentIndex());
    saveSettings();
    accept();
}

void SettingsDialog::on_buttonBox_rejected()
{
    reject();
}


void SettingsDialog::on_pushButton_clicked()
{
    emit userTcpPort(ui->spinBox->value());
}


void SettingsDialog::on_pushButton_2_clicked()
{
    emit setUdpPort(ui->spinBox_2->value());
}

