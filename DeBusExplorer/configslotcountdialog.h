#ifndef CONFIGSLOTCOUNTDIALOG_H
#define CONFIGSLOTCOUNTDIALOG_H

#include <QDialog>
#include "fxrperiodicmessage.h"

namespace Ui {
class ConfigSlotCountDialog;
}

class ConfigSlotCountDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConfigSlotCountDialog(FxrPeriodicMessage *periodicMessage, QWidget *parent = nullptr);
    ~ConfigSlotCountDialog();
    bool getSlotConfig();
    void initConfig();

private:
    Ui::ConfigSlotCountDialog *ui;
    FxrPeriodicMessage *m_periodicMessage;
};

#endif // CONFIGSLOTCOUNTDIALOG_H
