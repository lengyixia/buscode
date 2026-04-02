#ifndef SENDCANMSGWIDGET_H
#define SENDCANMSGWIDGET_H

#include <QWidget>
class CanConfigurationWidget;
class CanPeriodicMessage;

//对应程序中的“CAN消息窗口”
//主要功能：供用户发送自定义的CAN消息
class SendCanMsgWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SendCanMsgWidget(QWidget *parent = nullptr);
    ~SendCanMsgWidget();
    QList<QString> getMessageData();
    void addNewPeriodicMessage(const QList<QString> &list);

public slots:
    QString addPeriodicMessageByScript(const QString channelName,const QString &messageName);

private:
    QList<CanPeriodicMessage*> m_periodicMessages;
    CanConfigurationWidget *m_configWidget = nullptr;
    bool active=true;
};

#endif // SENDCANMSGWIDGET_H
