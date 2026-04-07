#ifndef SENDLINMSGWIDGET_H
#define SENDLINMSGWIDGET_H

#include <QWidget>
class LinPeriodicMessage;
class LinConfigurationWidget;

//对应程序中的“LIN消息窗口”
//主要功能：供用户发送自定义的LIN消息
class SendLinMsgWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SendLinMsgWidget(QWidget *parent = nullptr);
    ~SendLinMsgWidget();

    QStringList getMessageData();
    void addNewPeriodicMessage(const QStringList &list);

public slots:
    QString addPeriodicMessageByScript(const QString channelName,const QString &messageName);

private:
    QList<LinPeriodicMessage*> m_linperiodicMsgs;
    LinConfigurationWidget *m_configWidget = nullptr;
    bool active=true;
};

#endif // SENDLINMSGWIDGET_H
