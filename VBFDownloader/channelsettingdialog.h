#ifndef CHANNELSETTINGDIALOG_H
#define CHANNELSETTINGDIALOG_H

#include <QDialog>

struct CHANNEL_PARAMETER
{
    bool useCanFd = false;
    uint32_t aBaudrate = 0;
    float aSamplePoint;
    uint32_t bBaudrate = 0;
    float bSamplePoint;
};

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
