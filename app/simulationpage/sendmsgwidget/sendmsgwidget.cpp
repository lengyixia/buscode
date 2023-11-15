#include "sendmsgwidget.h"
#include "ui_sendmsgwidget.h"

SendMsgWidget::SendMsgWidget(Channel::ChannelType type,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SendMsgWidget),
    m_chnType(type)
{
    ui->setupUi(this);
}


SendMsgWidget::~SendMsgWidget()
{
    delete ui;
}
