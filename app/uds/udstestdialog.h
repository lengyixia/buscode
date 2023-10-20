#ifndef UDSTESTDIALOG_H
#define UDSTESTDIALOG_H

#include <QDialog>
#include "iproject.h"
#include "prot_tplayer.h"
#include "udsclient.h"

namespace Ui {
class UdsTestDialog;
}

class UdsTestDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UdsTestDialog(IProject *p, QWidget *parent = 0);
    ~UdsTestDialog();

private slots:
    void on_pbConfig_clicked();

    void on_pbSend_clicked();

private:
    Ui::UdsTestDialog *ui;
    IProject *m_pro;
    UDSTPLayerBase *m_tplayer;
    UDSClient *m_udsClient;
};

#endif // UDSTESTDIALOG_H
