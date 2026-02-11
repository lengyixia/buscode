#ifndef FIRMWAREFLASHINGLOGVIEWERDIALOG_H
#define FIRMWAREFLASHINGLOGVIEWERDIALOG_H

#include <QDialog>

namespace Ui {
class FirmwareFlashingLogViewerDialog;
}

class FirmwareFlashingLogViewerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FirmwareFlashingLogViewerDialog(const QString &prefix, QWidget *parent = nullptr);
    ~FirmwareFlashingLogViewerDialog();

private:
    Ui::FirmwareFlashingLogViewerDialog *ui;
    QString findLatestFileByPrefix(const QString &dirPath, const QString &prefix);
};

#endif // FIRMWAREFLASHINGLOGVIEWERDIALOG_H
