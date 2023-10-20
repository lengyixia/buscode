#include <QtGui>

#include "udssendthread.h"
#include "udsserviceobject.h"
#include "prot_iso15765.h"
#include "utils.h"

/// @date: 2023.08.30 change by name
/// @brief:

ServiceTreeItem * const EndService = nullptr;

UdsSendThread::UdsSendThread(UDSClient *udsClient)
    : m_state(STOPPED)
    , m_udsClient(udsClient)
    , m_curService(nullptr)
{
    start();
}

UdsSendThread::~UdsSendThread()
{
    {
        QMutexLocker locker(&m_mutex);
        m_serviceQueue.enqueue(EndService);
        m_servicesAdded.wakeOne();
    }

    wait();
}

void UdsSendThread::addUdsService(ServiceTreeItem *service)
{
    QMutexLocker locker(&m_mutex);
    if (nullptr == service) {
        return;
    }
    m_serviceQueue.enqueue(service);
}

void UdsSendThread::sendStart()
{
    QMutexLocker locker(&m_mutex);
    m_state = RUNNING;
    m_servicesAdded.wakeOne();
}

void UdsSendThread::sendStop()
{
    QMutexLocker locker(&m_mutex);
    m_state = STOPPED;
    m_serviceQueue.clear();
//    emit allServiceSent();
}

UdsSendThreadState UdsSendThread::threadState()
{
    QMutexLocker locker(&m_mutex);
    return m_state;
}

void UdsSendThread::stopWorkThread()
{
    sendStop();  // dead lock if place under the locker
    QMutexLocker locker(&m_mutex);
    m_isRunning = false;
    m_servicesAdded.wakeOne();
}

void UdsSendThread::run()
{
    while (m_isRunning) {
        {
            QMutexLocker locker(&m_mutex);

            if (m_serviceQueue.isEmpty()) {
                m_servicesAdded.wait(&m_mutex);
            }

            switch (m_state) {
            case RUNNING:
                if (m_serviceQueue.isEmpty()) {
                    break;
                }
                m_curService = m_serviceQueue.dequeue();
                if (m_curService == EndService) {
                    break;
                }
                break;
            case STOPPED:
                continue;
            default:
                qDebug() << "invalid state";
            }

        }

        if (m_curService != nullptr) {

            int state = 0;
            QByteArray ret;

            state = m_curService->sendCmd(ret, m_delay, m_state);  // wj关键
            if (state != static_cast<int>(UDSReply::NoError)) {
                sendStop();
                emit allServiceSent();
            }
        }

        {
            QMutexLocker locker(&m_mutex);
            if (m_serviceQueue.isEmpty() && m_state == RUNNING) {
                m_state = STOPPED;
                m_curService = nullptr;
                emit allServiceSent();
            }
        }
    }
}

void UdsSendThread::changeInterval(int delay)
{
    m_delay = delay;
}
