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
    explicit FirmwareFlashingLogViewerDialog(QWidget *parent = nullptr);
    ~FirmwareFlashingLogViewerDialog();

private slots:
    void on_toolButton_clicked();

private:
    Ui::FirmwareFlashingLogViewerDialog *ui;
};

#endif // FIRMWAREFLASHINGLOGVIEWERDIALOG_H
