#ifndef NODECONFIGURATIONWINDOW_H
#define NODECONFIGURATIONWINDOW_H

#include <QMdiSubWindow>
#include "channel.h"
class PeriodicMessage;

class NodeConfigurationWindow : public QMdiSubWindow
{
    Q_OBJECT
public:
    explicit NodeConfigurationWindow(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent = nullptr);
    ~NodeConfigurationWindow();

protected:
    void showEvent(QShowEvent *showEvent) override;
};

#endif // NODECONFIGURATIONWINDOW_H
