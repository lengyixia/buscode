#pragma once

#include <QDialog>

namespace Ui {
class SystemVariablesDialog;
}

class SystemVariablesDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SystemVariablesDialog(QWidget *parent = nullptr);
    ~SystemVariablesDialog();

private:
    Ui::SystemVariablesDialog *ui;
};

