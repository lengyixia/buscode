#pragma once
#include"SystemVariable.h"
#include <QDialog>

namespace Ui {
class SystemVariableEditor;
}

class SystemVariableEditor : public QDialog
{
    Q_OBJECT

public:
    explicit SystemVariableEditor(SystemVariable &variable,QWidget *parent = nullptr);
    ~SystemVariableEditor();

private slots:
    void on_pushButtonOK_clicked();
    void on_pushButtonCancel_clicked();

public slots:
    void onStackedWidgetCurrentIndex(const int &index);

private:
    Ui::SystemVariableEditor *ui;
    SystemVariable &m_variable;
    void initUi();

};

