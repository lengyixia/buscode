#pragma once
#include"RequestMappingModel.h"
#include<QMap>
#include<QDialog>

namespace Ui {
class RequestMappingDialog;
}

class RequestMappingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RequestMappingDialog(QWidget *parent = nullptr);
    ~RequestMappingDialog();
    QPair<QString,QString> getSelected();

private slots:
    void on_pushButtonOk_clicked();

    void on_pushButtonCancel_clicked();

    void on_tableView_doubleClicked(const QModelIndex &index);

private:
    void initUi();
    Ui::RequestMappingDialog *ui;
    RequestMappingModel m_model;

};

