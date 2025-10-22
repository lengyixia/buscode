#pragma once
#include <QWidget>
#include <QTreeWidgetItem>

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
    void updateOneDeviceValue(const QString &deviceName);
    void createOneDeviceUi(const QString &deviceName);
    void createPort(QTreeWidgetItem *portItem,const EthStaticsticData &staticData);
    void createVports(QTreeWidgetItem *vPortItem);


private slots:
    void onDeviceConnectionChanged();
};

