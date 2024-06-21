#pragma once
#include <QDialog>
#include<QTableWidgetItem>
#include "GlobalDefine.h"
namespace Ui {
class PanelPropertyEditorDialog;
}

class PanelPropertyEditorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PanelPropertyEditorDialog(ModuleType tp,QWidget *parent = nullptr);
    ~PanelPropertyEditorDialog();
    void resizeToContent();
    void setData(const QHash<QString,QVariant>& properties);
    void addInt(const QString &propName,const int &value);
    //void returnInt(const QString &propName,const int &value);
    void addStr(const QString &propName,const QString &value);
    void addColor(const QString &propName,const QColor value);
    void addEnum(const QString &propName,const int value);

private slots:
    void on_tableWidget_itemChanged(QTableWidgetItem *item);

private:
    Ui::PanelPropertyEditorDialog *ui;
signals:
    void propertyChanged(const QString&,const QString& nmae);
};

