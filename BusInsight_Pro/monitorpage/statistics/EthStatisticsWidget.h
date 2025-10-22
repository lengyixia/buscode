#pragma once
#include <QWidget>
#include <QTreeWidgetItem>
#include <QTimer>

namespace Ui {
class EthStatisticsWidget;
}
class EthStaticsticData;

class EthStatisticsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EthStatisticsWidget(QWidget *parent = nullptr);
    ~EthStatisticsWidget();

private:
    Ui::EthStatisticsWidget *ui;
    QStringList m_gatewayNameList;
    static QList<EthStatisticsWidget*> m_ethStatisticsWidgetList;
    QTimer m_updateValueTimer;
    void updateOneDeviceValue(const QString &deviceName);
    void createOneDeviceUi(const QString &deviceName);
    void createPort(QTreeWidgetItem *portItem,const EthStaticsticData &staticData);
    void createVports(QTreeWidgetItem *vPortItem);
    static void deviceChangeCallback(const char *deviceNames);


private slots:
    void onDeviceConnectionChanged();
    void onUpdateValue();

signals:
    void sigDeviceConnectionChanged();
};

