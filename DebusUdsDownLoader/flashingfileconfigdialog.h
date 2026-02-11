#ifndef FLASHINGFILECONFIGDIALOG_H
#define FLASHINGFILECONFIGDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include "globaldefine.h"
#include "udsdownloaderdefine.h"

namespace Ui {
class FlashingFileConfigDialog;
}

class FlashingFileConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FlashingFileConfigDialog(FlushConfigWidgetType widgetType = FlushConfigWidgetType::FlushConfigDialog, const DyUdsDownloadLib::ProgrammingFileHandle &handle = 0, QWidget *parent = nullptr);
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
    FlushConfigWidgetType m_widgetType;
    DyUdsDownloadLib::ProgrammingFileHandle m_handle;
    void addServiceOnTablewidget(QTableWidget *widget);
    void delServiceOnTablewidget(QTableWidget *widget);
    void upperServiceOnTablewidget(QTableWidget *widget);
    void initTablewidget();
};

#endif // FLASHINGFILECONFIGDIALOG_H
