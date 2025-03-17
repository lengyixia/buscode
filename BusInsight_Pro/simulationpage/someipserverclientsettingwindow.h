#ifndef SOMEIPSERVERCLIENTSETTINGWINDOW_H
#define SOMEIPSERVERCLIENTSETTINGWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QMap>
#include <QStandardItem>
#include "someiptracemodel.h"

namespace Ui {
class SomeipServerClientSettingWindow;
}

class SomeipServerClientSettingWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit SomeipServerClientSettingWindow(QWidget *parent = nullptr);
    ~SomeipServerClientSettingWindow();

// 这些方法用于测试
public:
    void initServiceView();
    void addCallProcess(const QString& name, ACTION_ENUM ae, const QString& Counterpart, const QString& data);

private slots:
    void on_serviceView_clicked(const QModelIndex &index);
    void on_cb_CounterPart_currentIndexChanged(int index);
    void on_pb_Apply_clicked();
    void on_pb_Get_clicked();
    void on_pb_Set_clicked();
    void on_pushButton_clicked();

private:
    Ui::SomeipServerClientSettingWindow *ui;
    QList<QString> m_ServiceList;
    QMap<QString, int> m_ServiceType;
    QStandardItem *p_CurrentClickItem;
    QMap<QString, int> m_ItemTypeMp;

private:
//    void initPropertiesView();
    void initTableView();
    void initCb_CounterPart(QStandardItem *item, QStandardItem* parentItem);
    // 计算节点所在层级的函数
    int getNodeLevel(const QModelIndex& index);
    QStandardItemModel* getPropertiesViewModel();
    void showServiceInfo(const QString &serviceName);
    void clearModelData(QStandardItemModel* model);
    SomeipTraceModel *p_TraceModel;
    QStandardItemModel *p_ServiceModel;
    QStandardItemModel *p_PropertiesModel;
    QMap<QString, QString> m_instanceMaptoInterface;
};

#endif // SOMEIPSERVERCLIENTSETTINGWINDOW_H
