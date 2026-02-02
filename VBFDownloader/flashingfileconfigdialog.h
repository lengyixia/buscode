#ifndef FLASHINGFILECONFIGDIALOG_H
#define FLASHINGFILECONFIGDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include "globaldefine.h"

namespace Ui {
class FlashingFileConfigDialog;
}

class FlashingFileConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FlashingFileConfigDialog(VBFFileInfoToDownLoad &fileToDownLoadInfo, QWidget *parent = nullptr);
    explicit FlashingFileConfigDialog(ServiceBeforeAndAfterFlush &serviceBeforeAndAfterFlush, QWidget *parent = nullptr);
    int getFlashingConfig();
    ~FlashingFileConfigDialog();

private slots:
    void on_toolButton_bAddServiec_clicked();

    void on_toolButton_bDeleteService_clicked();

    void on_toolButton_bUpperService_clicked();

    void on_toolButton_aAddService_clicked();

    void on_toolButton_aDeleteService_clicked();

    void on_toolButton_aUpperService_clicked();

private:
    Ui::FlashingFileConfigDialog *ui;
    VBFFileInfoToDownLoad* m_fileInfoToDownload = nullptr;
    ServiceBeforeAndAfterFlush* m_serviceBeforeAndAfterFlush = nullptr;
    void addServiceOnTablewidget(QTableWidget *widget);
    void delServiceOnTablewidget(QTableWidget *widget);
    void upperServiceOnTablewidget(QTableWidget *widget);
    void initTablewidgetBeforeFlashing();
    void initTablewidgetAfterFlashing();
};

#endif // FLASHINGFILECONFIGDIALOG_H
