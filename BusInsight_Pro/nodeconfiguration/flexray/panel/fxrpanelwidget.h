#ifndef FXRPANELWIDGET_H
#define FXRPANELWIDGET_H

#include "panelwidget.h"

#include <QMap>
class FxrPeriodicMessage;

class FxrPanelWidget : public PanelWidget
{
    Q_OBJECT
public:
    explicit FxrPanelWidget(QWidget *parent = nullptr);
    ~FxrPanelWidget();

protected slots:
    void updateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue) override;

protected:
    void addNewPanelSignalForm(quint32 id,const QString &vName,const QString &sigName,const QString &sigValue = "",const QString &customName = "") override;
    void startFunc() override;
    void sotpFunc() override;
    void removeFunc(const QString &rName) override;

private:
    QMap<QString,FxrPeriodicMessage*> m_msgMap;
};

#endif // FXRPANELWIDGET_H
