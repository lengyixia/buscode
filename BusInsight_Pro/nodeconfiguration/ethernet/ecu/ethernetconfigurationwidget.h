#ifndef ETHERNETCONFIGURATIONWIDGET_H
#define ETHERNETCONFIGURATIONWIDGET_H

#include <QWidget>

namespace Ui {
class EthernetConfigurationWidget;
}

class EthernetConfigurationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EthernetConfigurationWidget(const QString &chnName, QList<CanPeriodicMessage*> &periodicMessages, QWidget *parent = nullptr);
    ~EthernetConfigurationWidget();

private:
    Ui::EthernetConfigurationWidget *ui;
};

#endif // ETHERNETCONFIGURATIONWIDGET_H
