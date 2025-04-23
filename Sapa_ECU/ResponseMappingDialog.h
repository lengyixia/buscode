#pragma once
#include "ResponseMappingModel.h"
#include <QDialog>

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

private slots:
    void on_pushButtonOk_clicked();

    void on_pushButtonCancel_clicked();

    void on_tableView_doubleClicked(const QModelIndex &index);

private:
    void initUi();
    Ui::ResponseMappingDialog *ui;
    ResponseMappingModel m_model;
};

