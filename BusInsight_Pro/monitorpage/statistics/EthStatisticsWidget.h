#pragma once

#include <QWidget>

namespace Ui {
class EthStatisticsWidget;
}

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

private slots:
    void onDeviceConnectionChanged();
};

