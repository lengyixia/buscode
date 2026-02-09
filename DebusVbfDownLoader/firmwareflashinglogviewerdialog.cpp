#include "firmwareflashinglogviewerdialog.h"
#include "ui_firmwareflashinglogviewerdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QTextCodec>
#include "firmwareflashinglogviewerdialog.h"

FirmwareFlashingLogViewerDialog::FirmwareFlashingLogViewerDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FirmwareFlashingLogViewerDialog)
{
    ui->setupUi(this);
    this->setWindowTitle("Firmware Flashing Log Viewer");
}

FirmwareFlashingLogViewerDialog::~FirmwareFlashingLogViewerDialog()
{
    delete ui;
}

void FirmwareFlashingLogViewerDialog::on_toolButton_clicked()
{
    QString logPath = QFileDialog::getOpenFileName(this, tr("Open Log File"));
    if (!logPath.isEmpty())
    {
        QFile file(logPath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::critical(this, "Error", QString("Failed to open file:\n%1").arg(file.errorString()));
            return;
        }
        ui->textBrowser->clear();
        QTextStream in(&file);
        in.setCodec(QTextCodec::codecForName("UTF-8"));
        while (!in.atEnd()) {
            QString line = in.readLine();
            ui->textBrowser->append(line);
        }
        file.close();
    }
}
