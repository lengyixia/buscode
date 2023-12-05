#ifndef CANPANELWIDGET_H
#define CANPANELWIDGET_H

#include <QWidget>
#include "channel.h"
class DbcSignalSelectDialog;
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
    void addNewPanelSignalForm(quint32 id,const QString &vname,const QString &sigName,const QString &sigValue = "",const QString &customName = "");

private slots:
    void UpdateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void onNeedDelete(const QString &name);
    void addItem(PanelSignalForm* psf);
    void on_addSigBtn_clicked();
    void on_deleteAllBtn_clicked();
    void on_runningBtn_clicked();

private:
    Ui::CanPanelWidget *ui;
    QList<QWidget*> m_widgets;  //以前项目的vWidget
    DbcSignalSelectDialog *m_dbcSigSelDialog = nullptr;
    QHash<QString, PanelSignalForm*> m_formTable;
    bool m_isRunning = false;
};

#endif // CANPANELWIDGET_H
