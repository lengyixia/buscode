#ifndef CHANNELSETTINGDIALOG_H
#define CHANNELSETTINGDIALOG_H

#include <QDialog>
#include "globaldefine.h"


namespace Ui {
class ChannelSettingDialog;
}

class ChannelSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ChannelSettingDialog(QWidget *parent = nullptr);
    ~ChannelSettingDialog();
    void getChannelSettings(CHANNEL_PARAMETER &channelParameter);

private:
    Ui::ChannelSettingDialog *ui;
};



#endif // CHANNELSETTINGDIALOG_H
