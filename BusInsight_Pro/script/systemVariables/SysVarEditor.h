#pragma once
#include"SysVar.h"
#include"DiscreteMappingModel.h"
#include<QDialog>
#include<QPointer>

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
    void on_toolButtonAddMapping_clicked();
    void on_toolButtonDeleteMapping_clicked();

private:
    void initUi();
    bool checkLimits(const QVariant &min,const QVariant &value,const QVariant &max) const;
    Ui::SysVarEditor *ui;
    SysVar &m_sysVar;
    QPointer<DiscreteMappingModel> m_mappingModel{nullptr};
};

