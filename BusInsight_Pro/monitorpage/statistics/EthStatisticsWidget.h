#pragma once
#include "wizbus_message.h"
#include <QWidget>
#include <QTreeWidgetItem>
#include <QTimer>
#include <QMap>

namespace Ui {
class EthStatisticsWidget;
}
//class EthStaticsticData;
//class TIMESTAMP;

class EthStatisticsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EthStatisticsWidget(QWidget *parent = nullptr);
    ~EthStatisticsWidget();

private:
    enum class ItemType:int
    {
        CportType=100,
        VportType
    };
    Ui::EthStatisticsWidget *ui;
    QStringList m_gatewayNameList;
    static QList<EthStatisticsWidget*> m_ethStatisticsWidgetList;
    QTimer m_updateValueTimer;
    QMap<QString,QList<QTreeWidgetItem*>> m_deviceValuesMap;
    QString m_deviceNamesStr;
    void createOneDeviceUi(const QString &deviceName);
    QList<QTreeWidgetItem*> createPort(const QString &deviceName,
                                       QTreeWidgetItem *portItem,
                                       const EthStaticsticData &staticData,
                                       const wizbus::TIMESTAMP &currentDateTime);
    inline void updatePort(const QList<QTreeWidgetItem*> &values,const EthStaticsticData &staticData,const wizbus::TIMESTAMP &currentDateTime);
    inline void updateTime(const QList<QTreeWidgetItem*> &values,const wizbus::TIMESTAMP &currentDateTime);
    static void deviceChangeCallback(const char *deviceNames);
    void setItemsNull(const QList<QTreeWidgetItem*> &valueItems);

private slots:
    void onDeviceConnectionChanged(const QString &deviceNames);
    void onUpdateValue();
    void on_treeWidget_itemClicked(QTreeWidgetItem *item, int column);

signals:
    void sigDeviceConnectionChanged(const QString &deviceNames);
};

