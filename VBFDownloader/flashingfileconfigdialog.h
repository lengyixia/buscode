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
    explicit FlashingFileConfigDialog(DataBlock &dataBlockToDownLoadInfo, QWidget *parent = nullptr);
    ~FlashingFileConfigDialog();

private slots:
    void on_toolButton_bAddServiec_clicked();

    void on_toolButton_bDeleteService_clicked();

    void on_toolButton_bUpperService_clicked();

    void on_toolButton_aAddService_clicked();

    void on_toolButton_aDeleteService_clicked();

    void on_toolButton_aUpperService_clicked();

    void on_tableWidget_beforeflashing_itemChanged(QTableWidgetItem *item);

    void on_tableWidget_afterflashing_itemChanged(QTableWidgetItem *item);

private:
    Ui::FlashingFileConfigDialog *ui;
    VBFFileInfoToDownLoad* m_fileInfoToDownload = nullptr;
    DataBlock* m_dataBlock = nullptr;
    void addServiceOnTablewidget(QTableWidget *widget, int widgetFlag);
    void delServiceOnTablewidget(QTableWidget *widget, int widgetFlag);
    void upperServiceOnTablewidget(QTableWidget *widget, int widgetFlag);
    void initTablewidgetBeforeFlashing();
    void initTablewidgetAfterFlashing();
};

#endif // FLASHINGFILECONFIGDIALOG_H
