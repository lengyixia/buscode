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
    explicit ChannelSettingDialog(CHANNEL_PARAMETER &channelParameter, QWidget *parent = nullptr);
    ~ChannelSettingDialog();
    void getChannelSettings();

private:
    Ui::ChannelSettingDialog *ui;
    void initParameter();
    CHANNEL_PARAMETER &m_channelParameter;
};



#endif // CHANNELSETTINGDIALOG_H
