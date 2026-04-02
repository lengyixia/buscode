#ifndef SENDFXRMSGWIDGET_H
#define SENDFXRMSGWIDGET_H

#include <QWidget>
class FxrPeriodicMessage;

//对应程序中的“FlexRay消息窗口”
//主要功能：供用户发送自定义的FlexRay消息
class SendFxrMsgWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SendFxrMsgWidget(QWidget *parent = nullptr);
    ~SendFxrMsgWidget();

    QStringList getMessageData();
    void addNewPeriodicMessage(const QStringList &list);

private:
    QList<FxrPeriodicMessage*> m_fxrPeriodicMsgs;
    bool isActive=true;
};

#endif // SENDFXRMSGWIDGET_H
