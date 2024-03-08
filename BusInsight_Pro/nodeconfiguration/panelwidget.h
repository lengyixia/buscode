#ifndef PANELWIDGET_H
#define PANELWIDGET_H

#include <QWidget>
#include "channel.h"
class PanelSignalForm;

namespace Ui {
class PanelWidget;
}

class PanelWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PanelWidget(Channel::ChannelType chnType,QWidget *parent = nullptr);
    ~PanelWidget();
    QStringList getChannelAndSignals();
    void addNewSignals(const QStringList &sigList);
    bool isRunning() { return m_running; }

private:
    void initToolBar();

private slots:
    void onRunActTriggered();
    void onAddActTriggered();
    void onDelActTriggered();
    void onDelSignalTriggered();
    void onFindActTriggered();

protected slots:
    virtual void updateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue) = 0;
    void addItem(PanelSignalForm* psf);
    void onNeedDelete(const QString &name);
    void restoreStyleSheet(const QString &name);

protected:
    QHash<QString, PanelSignalForm*> m_formTable;
    virtual void addNewPanelSignalForm(quint32 id,const QString &vname,const QString &sigName,const QString &sigValue = "",const QString &customName = "") = 0;
    virtual void startFunc() {};
    virtual void sotpFunc() {};
    virtual void removeFunc(const QString rName) {}

private:
    Ui::PanelWidget *ui;
    Channel::ChannelType m_chnType;
    QList<QWidget*> m_widgets;
    bool m_running = false;

    QAction *m_runAct = nullptr;
    QAction *m_addAct = nullptr;
    QAction *m_delAct = nullptr;
    QAction *m_delSignal = nullptr;

    QString selectName = "";//保存上一个选中的name
    QString savedStyleSheet; //用于保存选中的样式表
};

#endif // PANELWIDGET_H
