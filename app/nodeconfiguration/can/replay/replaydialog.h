#ifndef REPLAYDIALOG_H
#define REPLAYDIALOG_H

#include <QDialog>
#include "paneldialog.h"
#include "replayinfo.h"

namespace Ui {
class ReplayDialog;
}

class ReplayDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ReplayDialog(const Channel &chn,QWidget *parent = nullptr);
    ~ReplayDialog();

signals:
    void completeSetting(const ReplayInfo &info,bool isok);

private slots:
    void on_sliderMultiple_valueChanged(int value);

    void on_btnBoxReplay_accepted();

    void on_pbLoadReplayFile_clicked();

    void on_btnBoxReplay_rejected();

private:
    Ui::ReplayDialog *ui;
    Channel m_channel;
};

#endif // REPLAYDIALOG_H
