#ifndef CANPANELWIDGET_H
#define CANPANELWIDGET_H

#include "panelwidget.h"

class CanPanelWidget : public PanelWidget
{
    Q_OBJECT
public:
    explicit CanPanelWidget(QWidget *parent = nullptr);

protected slots:
    void updateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue) override;

protected:
    void addNewPanelSignalForm(quint32 id,const QString &vName,const QString &sigName,const QString &sigValue = "",const QString &customName = "") override;
    void startFunc() override;
};

#endif // CANPANELWIDGET_H
