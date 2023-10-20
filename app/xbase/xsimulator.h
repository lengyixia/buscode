#ifndef XSIMULATOR_H
#define XSIMULATOR_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "libqtfibex/inc/FibexKey.h"

#include <QObject>
#include <QTimer>
#include <QSet>

class IProject;

using FrameTag = FibexFrameKey;
class XSimulator : public QObject
{
    Q_OBJECT
public:
    struct FrameCtx {
        qint32 slotId_;
        qint16 baseCycle_;
        qint16 cycleRepetition_;
        qint32 timerMax_;
        qint32 timerCount_;
        qint32 timerDelay_;
        bool isFirstCycle;
    };

    explicit XSimulator(IProject *pro, QObject *parent = nullptr);

signals:
    void rawDataReceived(const QByteArray &raw);

public slots:
    void run();
    void startTxFrFrames();
    void configureFrEntries();

private:
    bool genPoolFromFibexDb();

    IProject *m_pro;
    QTimer *m_pTimer;
    int m_maxFrameCount = 196;
    QVector<FrameCtx> m_framePool;
};

#endif // WORKER_H
