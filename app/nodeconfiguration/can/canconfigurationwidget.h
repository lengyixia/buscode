#ifndef CANCONFIGURATIONWIDGET_H
#define CANCONFIGURATIONWIDGET_H

#include <QWidget>
#include "channel.h"
class PeriodicMessage;
class CanMsgModel;
class CanMsgDelegate;

namespace Ui {
class CanConfigurationWidget;
}

class CanConfigurationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CanConfigurationWidget(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent = nullptr);
    ~CanConfigurationWidget();

private slots:
    void on_msgTableView_doubleClicked(const QModelIndex &index);

private:
    Ui::CanConfigurationWidget *ui;

    CanMsgModel *m_msgmodel = nullptr;
    CanMsgDelegate *m_msgdelegate = nullptr;
};

#endif // CANCONFIGURATIONWIDGET_H
