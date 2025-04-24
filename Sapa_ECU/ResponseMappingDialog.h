#pragma once
#include"ResponseMappingModel.h"
#include<QDialog>
#include<QPointer>
#include<QTableWidgetItem>

namespace Ui {
class ResponseMappingDialog;
}

class ResponseMappingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ResponseMappingDialog(QWidget *parent = nullptr);
    ~ResponseMappingDialog();
    QPair<QString,QString> getSelected();
    void setRequestDataItem(const QTableWidgetItem * requestDataItem);

private slots:
    void on_pushButtonOk_clicked();

    void on_pushButtonCancel_clicked();

    void on_tableView_doubleClicked(const QModelIndex &index);

private:
    void initUi();
    Ui::ResponseMappingDialog *ui;
    ResponseMappingModel m_model;
};

