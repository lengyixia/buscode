#ifndef PANNELDIALOG_H
#define PANNELDIALOG_H

#include <QDialog>
#include "channel.h"
class DbcSignalSelectDialog;
class PanelSignalForm;

namespace Ui {
class PanelDialog;
}

struct SignalInfo
{
    quint32 m_msgId;//QString m_frameName;
    QString m_sigName;
    QStringList m_valueList;
    QString m_unit;
    double m_minPhyValue;
    double m_maxPhyValue;
};

const QString kSignalFormType = "SignalForm";

class PanelDialog : public QDialog
{
    Q_OBJECT

public:
    static const int DEL_ITEM_EVENT = 1234;
    explicit PanelDialog(const Channel &chn,QWidget *parent = nullptr);
    ~PanelDialog();

protected:
    virtual void resizeEvent(QResizeEvent *event) override;

private slots:
    void UpdateSigValue(quint32 msgId, const QString &sigName, const QString &sigValue);
    void onNeedDelete(const QString &name);
    void addItem(PanelSignalForm* psf);

    void on_addSignalButton_clicked();

    void on_DeleteAllButton_clicked();

private:
    Ui::PanelDialog *ui;
    Channel m_channel;
    QList<QWidget*> m_widgets;  //以前项目的vWidget
    DbcSignalSelectDialog *m_dbcSigSelDialog = nullptr;
    QHash<QString, PanelSignalForm*> m_formTable;
};

#endif // PANNELDIALOG_H
