#ifndef FRAMEDISPATCHER_H
#define FRAMEDISPATCHER_H

#include "qxnetlib_global.h"
#include "logwriter.h"
#include <QObject>

class QTimer;

XNL_BEGIN_NAMESPACE

class INetClient;
class HAL;
class FrameDecoder;
class FrFrame;

class FrameDispatcher : public QObject
{
    Q_OBJECT
public:
    explicit FrameDispatcher(INetClient *nc, HAL *hal, QObject *parent = nullptr);

signals:

public slots:
    void handle_frameReceived();
    void handle_aliveTimeTicker();
    void handle_setEcuActive(bool isActived);

private:
    bool processRxSignals(const QSharedPointer<FrFrame> &frFrame);

    INetClient *m_nc = nullptr;
    HAL *m_hal = nullptr;
    FrameDecoder *m_decoder = nullptr;
    QTimer *m_aliveTimer = nullptr;
    FrFrameBINLogWriter *m_logWriter = nullptr;
};

XNL_END_NAMESPACE

#endif // FRAMEDISPATCHER_H
