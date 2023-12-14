#ifndef XSIMULATOR_H
#define XSIMULATOR_H

#include <QObject>
#include <QTimer>

class IProject;

class XSimulator : public QObject
{
    Q_OBJECT
public:
    explicit XSimulator(IProject *pro, QObject *parent = nullptr);

signals:
    rawDataReceived(const QByteArray &raw);

public slots:
    void run();
    void startTxFrFrames();

private:
    IProject *m_pro;
    QTimer *m_pTimer;
};

#endif // WORKER_H
