#ifndef SERVICECONFIGBEFOREANDAFTERDIALOG_H
#define SERVICECONFIGBEFOREANDAFTERDIALOG_H

#include <QDialog>

class QTableWidget;

namespace Ui {
class ServiceConfigBeforeAndAfterdialog;
}

class ServiceConfigBeforeAndAfterdialog : public QDialog
{
    Q_OBJECT

public:
    explicit ServiceConfigBeforeAndAfterdialog(QWidget *parent = nullptr);
    ~ServiceConfigBeforeAndAfterdialog();
    int getFlashingConfig();

private slots:
    void on_toolButton_bAddServiec_clicked();

    void on_toolButton_bDeleteService_clicked();

    void on_toolButton_bUpperService_clicked();

    void on_toolButton_aAddService_clicked();

    void on_toolButton_aDeleteService_clicked();

    void on_toolButton_aUpperService_clicked();

private:
    Ui::ServiceConfigBeforeAndAfterdialog *ui;

    void addServiceOnTablewidget(QTableWidget *widget);
    void delServiceOnTablewidget(QTableWidget *widget);
    void upperServiceOnTablewidget(QTableWidget *widget);
    void initTablewidget();
};

#endif // SERVICECONFIGBEFOREANDAFTERDIALOG_H
