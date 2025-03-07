#pragma once
#include "SystemVariablesModel.h"
#include "SystemVariableEditor.h"
#include <QDialog>
#include <QPointer>

namespace Ui {
class SystemVariablesDialog;
}

class SystemVariablesDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SystemVariablesDialog(QWidget *parent = nullptr);
    ~SystemVariablesDialog();

private slots:
    void on_toolButtonNew_clicked();

    void on_toolButtonDelete_clicked();

    void on_toolButtonEdit_clicked();

private:
    Ui::SystemVariablesDialog *ui;
    SystemVariablesModel *m_systemVariablesModel{nullptr};
    QPointer<SystemVariableEditor> m_editor{nullptr};
};

