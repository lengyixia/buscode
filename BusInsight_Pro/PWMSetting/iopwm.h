#ifndef IOPWM_H
#define IOPWM_H

#include <QDialog>
#include <QRegularExpression>
#include <QLineEdit>
#include "projectobject.h"
#include "appsingleton.h"

#include "busdataframe.h"

#include <QTableWidgetItem>
#include <QMessageBox>

namespace Ui {
class IOPWM;
}


enum test {
    kCMFrameType,
    kCMDID,
    kCMDelay,
    kCMBrs,
    kCMDlen,
    kCMData,
};

class IOPWM : public QDialog
{
    Q_OBJECT

public:
    explicit IOPWM(QWidget *parent = nullptr);
    ~IOPWM();

    void initDeviceList();
    void initSettings();

    void initMsgTable();
    void initMsgTable2();
private slots:

    void on_radioButton_2_toggled(bool checked);

    void on_spinBox_valueChanged(int arg1);

    void on_spinBox_2_valueChanged(int arg1);

    void on_checkBox_2_clicked(bool checked);

    void on_radioButton_4_toggled(bool checked);

    void on_spinBox_4_valueChanged(int arg1);

    void on_spinBox_3_valueChanged(int arg1);

    void on_checkBox_3_clicked(bool checked);


    void handleCellDoubleClicked(int row, int column);
    void handleCellDoubleClicked2(int row, int column);

    void on_devComBox_currentTextChanged(const QString &arg1);

    void onDeviceNumChange(const QString deviceNames);

    void on_radioButton_8_clicked();

    void on_radioButton_9_clicked();

    void on_radioButton_10_clicked();

    void on_radioButton_12_clicked();

    void on_radioButton_11_clicked();

    void on_radioButton_13_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_tableWidget_3_itemChanged(QTableWidgetItem *item);

    void on_tableWidget_2_itemChanged(QTableWidgetItem *item);


    void on_groupBox_3_clicked(bool checked);

    void on_groupBox_clicked(bool checked);

signals:
    void deviceNumChanged(const QString  names);

private:
    Ui::IOPWM *ui;
    QString devName;
};

#endif // IOPWM_H
