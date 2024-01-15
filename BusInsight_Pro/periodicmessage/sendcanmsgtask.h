#ifndef SENDCANMSGTASK_H
#define SENDCANMSGTASK_H

#include <QObject>
class QTimer;

class SendCanMsgTask : public QObject
{
    Q_OBJECT
public:
    explicit SendCanMsgTask(QObject *parent = nullptr);

    void run();

public slots:
    void onProStatusChange(bool isRunning);

private slots:
    void onTimeOut();

private:
    QTimer *m_timer;
    qint64 m_lastTime;
    qint64 m_curTime;
    int m_elapsed;
};

#endif // SENDCANMSGTASK_H
