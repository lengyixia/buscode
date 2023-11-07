#ifndef SSCREENMNTITEMDIALOG_H
#define SSCREENMNTITEMDIALOG_H

#include <QDialog>

#include "libqtdbc/inc/DBC.h"

class SScreenConfigDialog;
class ScMonitorItem;

namespace Ui {
class SScreenMntItemDialog;
}

class IProject;

class SScreenMntItemDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SScreenMntItemDialog(IProject *pro, QWidget *parent = 0);
    ~SScreenMntItemDialog();
    void initShow(int id);

signals:
    void widgetChanged();

private slots:
    void on_pbClear_clicked();
    void on_pbOk_clicked();
    void on_pbCancel_clicked();
    void on_pbDbcSignal_clicked();

private:
    void reloadUI();
    void resetUIContent();
    bool ssWidgetSaveSettings();
    bool fillFieldsBySignal(QString &sigName, quint32 msgId);
    ScMonitorItem *updateScMonitorItem(
            quint8 index, quint8 enable, quint8 startBit, quint8 bitSize, quint8 byteOrder,
            quint8 valueType, double factor, double offset,
            quint32 msgId, quint8 bus, QString alias
            );

    Ui::SScreenMntItemDialog *ui;
    IProject *m_pro;
    int m_index;
    SScreenConfigDialog *m_ssc = NULL;
    ScMonitorItem *m_pScMonitorItem = NULL;
    Vector::DBC::Network *m_pNetwork = NULL;
};

#endif // SSCREENMNTITEMDIALOG_H
