#ifndef CANPANELWIDGET_H
#define CANPANELWIDGET_H

#include "panelwidget.h"
#include "canperiodicmessage.h"
#include "canconfigurationwidget.h"

struct SignalInfo
{
    quint32 m_msgId;//QString m_frameName;
    QString m_vname;
    QString m_sigName;
    QStringList m_valueList;
    QString m_unit;
    double m_minPhyValue;
    double m_maxPhyValue;
};
//对应程序中“CAN仿真面板”的窗口
//主要功能：添加添加信号即可发送对应的CAN消息，还可以修改信号值来修改CAN消息的RawData
class CanPanelWidget : public PanelWidget
{
    Q_OBJECT
public:
    explicit CanPanelWidget(QWidget *parent = nullptr);
    ~CanPanelWidget();

protected slots:
    void updateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue) override;

protected:
    void addNewPanelSignalForm(quint32 id,const QString &vName,const QString &sigName,const QString &sigValue = "",const QString &customName = "") override;
    void startFunc() override;
    void sotpFunc() override;
    void removeFunc(const QString &rName) override;

private:
    QList<CanPeriodicMessage*> m_periodicMessages;
    QMap<quint32,QList<QString>> m_signal;
    CanConfigurationWidget *m_configWidget = nullptr;
};

#endif // CANPANELWIDGET_H
