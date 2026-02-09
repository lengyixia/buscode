#include "firmwareflashinglogviewerdialog.h"
#include "ui_firmwareflashinglogviewerdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QTextCodec>
#include <QFileInfo>
#include <QDateTime>
#include "firmwareflashinglogviewerdialog.h"
#include "mainwindow.h"

FirmwareFlashingLogViewerDialog::FirmwareFlashingLogViewerDialog(const QString &prefix, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FirmwareFlashingLogViewerDialog)
{
    ui->setupUi(this);
    QString usedLogDir = MainWindow::getProgrameSettings().logDir;
    QString logPath = findLatestFileByPrefix(usedLogDir, prefix);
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
    this->setWindowTitle("Firmware Flashing Log Viewer");
}

FirmwareFlashingLogViewerDialog::~FirmwareFlashingLogViewerDialog()
{
    delete ui;
}

QString FirmwareFlashingLogViewerDialog::findLatestFileByPrefix(const QString &dirPath, const QString &prefix)
{
    QDir targetDir(dirPath);
    if (!targetDir.exists()) {
        QMessageBox::warning(this, "Warning", QString("Directory not exist: %1").arg(dirPath));
        return "";
    }

    QFileInfoList fileList = targetDir.entryInfoList(
        QDir::Files | QDir::NoDotAndDotDot,
        QDir::Name
    );

    QList<QFileInfo> matchedFiles;
    for (const QFileInfo &fileInfo : fileList) {
        if (fileInfo.fileName().startsWith(prefix)) {
            matchedFiles.append(fileInfo);
        }
    }

    if (matchedFiles.isEmpty()) {
        QMessageBox::information(this, "Info", QString("No file with prefix: %1 in %2").arg(prefix).arg(dirPath));
        return "";
    }

    std::sort(matchedFiles.begin(), matchedFiles.end(),
              [](const QFileInfo &a, const QFileInfo &b) {
                  return a.lastModified() > b.lastModified();
              });

    return matchedFiles.first().absoluteFilePath();
}
