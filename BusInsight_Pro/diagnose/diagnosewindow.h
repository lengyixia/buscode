#ifndef DIAGNOSEWINDOW_H
#define DIAGNOSEWINDOW_H

#include <QWidget>
#include "servicegroupmodel.h"

namespace Ui {
class DiagnoseWindow;
}

class DiagnoseWindow : public QWidget
{
    Q_OBJECT

public:

    explicit DiagnoseWindow(const QString& titile,int canm,int linm,QWidget *parent = nullptr);
    ~DiagnoseWindow();

    void setCanNum(int num);
    void setLinNum(int num);

//发送诊断数据并等待回复
    int sendDiagnoseCmd(const QByteArray& cmd,bool needResponse=true);

private slots:
    void on_DiagSetting_clicked();

    void on_DiagnoseTask_clicked();

    void on_protocalBox_currentIndexChanged(int index);

    void on_pushButton_3_clicked();

    void on_applySettings_clicked();

    void on_udsServiceManageTreeView_doubleClicked(const QModelIndex &index);

    void on_udsServiceManageTreeView_clicked(const QModelIndex &index);

private:
    Ui::DiagnoseWindow *ui;
    int canNum;
    int linNum;

    ServiceGroupModel* model=nullptr;
};

#endif // DIAGNOSEWINDOW_H
