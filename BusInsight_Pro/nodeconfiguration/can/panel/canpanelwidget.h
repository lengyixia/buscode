#ifndef CANPANELWIDGET_H
#define CANPANELWIDGET_H

#include <QWidget>
#include "channel.h"
class PanelSignalForm;

namespace Ui {
class CanPanelWidget;
}

class CanPanelWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CanPanelWidget(QWidget *parent = nullptr);
    ~CanPanelWidget();
    QStringList getChannelAndSignals();
    void addNewSignals(const QStringList &sigList);

private:
    void initToolBar();
    void addNewPanelSignalForm(quint32 id,const QString &vname,const QString &sigName,const QString &sigValue = "",const QString &customName = "");

private slots:
    void UpdateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void onNeedDelete(const QString &name);
    void restoreStyleSheet(const QString &name);

    void addItem(PanelSignalForm* psf);

    void onRunActTriggered();
    void onAddActTriggered();
    void onDelActTriggered();
    void onDelSignalTriggered();
    void onFindActTriggered();

private:
    Ui::CanPanelWidget *ui;
    QList<QWidget*> m_widgets;  //以前项目的vWidget
    QHash<QString, PanelSignalForm*> m_formTable;
    bool m_isRunning = false;

    QAction *m_runAct = nullptr;
    QAction *m_addAct = nullptr;
    QAction *m_delAct = nullptr;
    QAction *m_delSignal = nullptr;

    QString selectName = "";//保存上一个选中的name
    QString savedStyleSheet; //用于保存选中的样式表
    int selectCount = 0;
};

#endif // CANPANELWIDGET_H
