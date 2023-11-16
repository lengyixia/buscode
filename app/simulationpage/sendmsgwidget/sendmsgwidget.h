#ifndef SENDMSGWIDGET_H
#define SENDMSGWIDGET_H

#include <QWidget>
#include "channel.h"

namespace Ui {
class SendMsgWidget;
}

class SendMsgWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SendMsgWidget(Channel::ChannelType type,QWidget *parent = nullptr);
    ~SendMsgWidget();

protected:
    Ui::SendMsgWidget *ui;
    Channel::ChannelType m_chnType;
};

#endif // SENDMSGWIDGET_H
