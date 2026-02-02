#ifndef SERVICECONFIGBEFOREANDAFTERDIALOG_H
#define SERVICECONFIGBEFOREANDAFTERDIALOG_H

#include <QDialog>
#include "globaldefine.h"
#include <QTableWidget>

namespace Ui {
class ServiceConfigBeforeAndAfterDialog;
}

class ServiceConfigBeforeAndAfterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ServiceConfigBeforeAndAfterDialog(QList<UserDefineService> &serviceBefore, QList<UserDefineService> &serviceAfter, QWidget *parent = nullptr);
    ~ServiceConfigBeforeAndAfterDialog();

private slots:
    void on_toolButton_bAddServiec_clicked();

    void on_toolButton_bDeleteService_clicked();

    void on_toolButton_bUpperService_clicked();

    void on_toolButton_aAddServiec_clicked();

    void on_toolButton_aDeleteService_clicked();

    void on_toolButton_aUpperService_clicked();

private:
    Ui::ServiceConfigBeforeAndAfterDialog *ui;
    QList<UserDefineService>& m_serviceBefore;
    QList<UserDefineService>& m_serviceAfter;

    void addServiceOnTablewidget(QTableWidget *widget, int widgetFlag);
};

#endif // SERVICECONFIGBEFOREANDAFTERDIALOG_H
