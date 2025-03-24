#pragma once
#include"SysVar.h"
#include <QDialog>

namespace Ui {
class SysVarEditor;
}

class SysVarEditor : public QDialog
{
    Q_OBJECT

public:
    explicit SysVarEditor(SysVar &sysVar,QWidget *parent = nullptr);
    ~SysVarEditor();

private slots:
    void on_pushButtonOk_clicked();

    void on_pushButtonCancel_clicked();

    void on_comboBoxType_currentIndexChanged(int index);

private:
    void initUi();
    Ui::SysVarEditor *ui;
    SysVar &m_sysVar;
};

