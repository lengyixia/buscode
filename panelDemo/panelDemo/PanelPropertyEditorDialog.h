#pragma once
#include"GlobalDefine.h"
#include<QDialog>
#include<QTableWidgetItem>
#include<QTimer>

namespace Ui {
class PanelPropertyEditorDialog;
}

class PanelPropertyEditorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PanelPropertyEditorDialog(QWidget *parent = nullptr);
    ~PanelPropertyEditorDialog();
    void resizeToContent();
    void addInt(const QString &propName,const int &value);
    void addStr(const QString &propName,const QString &value);
    void addColor(const QString &propName,const QColor value);
    void addEnum(const QString &propName,const int value);
    QPoint getPosition();


private slots:
    void on_tableWidget_itemChanged(QTableWidgetItem *item);
    void onItemDoubleClicked(int row, int column);

private:
    Ui::PanelPropertyEditorDialog *ui;
    QTimer m_timer;

signals:
    void propertyChanged(const QString&,const QString& nmae);
};

