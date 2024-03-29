#ifndef SENDFXRMSGWIDGET_H
#define SENDFXRMSGWIDGET_H

#include <QWidget>
class FxrPeriodicMessage;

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
};

#endif // SENDFXRMSGWIDGET_H
