#include "iproject.h"
#include "utils.h"
#include "xsendworker_win.h"
#include "xblock.h"

#include <QDebug>

XSendWorker::XSendWorker(QList<XFrameData> *pSDC, IProject *p, XBlock *b)
    : pro(p)
    , m_block(b)
{
    qRegisterMetaType<TimerState>();

    m_pSendingDataCyclic = pSDC;

#if 0
    LARGE_INTEGER largeInterger;
    QueryPerformanceFrequency(&largeInterger);
    m_countPerMilliSecond = largeInterger.QuadPart/1000;
#endif

}

XSendWorker::~XSendWorker()
{

}

bool XSendWorker::initialWorkThread()
{
    HANDLE realProcessHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, _getpid());
    if (NULL == realProcessHandle) {
        return false;
    }
    if (0 == SetPriorityClass(realProcessHandle, REALTIME_PRIORITY_CLASS)) {
        CloseHandle(realProcessHandle);
        return false;
    }
    HANDLE currentThreadHandle = GetCurrentThread();
    HANDLE currentProcessHandle = GetCurrentProcess();
    HANDLE realThreadHandle(0);
    DuplicateHandle(currentProcessHandle, currentThreadHandle, currentProcessHandle, &realThreadHandle, 0, FALSE, DUPLICATE_SAME_ACCESS);
    SetThreadPriority(realThreadHandle, THREAD_PRIORITY_TIME_CRITICAL);
    CloseHandle(realThreadHandle);
    CloseHandle(realProcessHandle);
    return true;
}

void XSendWorker::sendDataByTrigger(XFrameData *pSendData, qint64 elapsed)
{
    if (!pSendData->m_enabled) return;
    if (pSendData->m_triggers.count() == 0) return;

    for (int j = 0; j < pSendData->m_triggers.count(); j++) {
        Trigger *trigger = &pSendData->m_triggers[j];

        if ((trigger->maxCount) && (trigger->currCount >= trigger->maxCount))
        {
            pSendData->m_enabled=false;
            emit m_block->sendDataStateChage();
            trigger->currCount=0;
            continue;
        }

        if (!trigger->readyCount) continue;

        trigger->msCounter += elapsed;
        if(trigger->msCounter >=
                ((trigger->milliseconds + (pSendData->m_firstCycle?pSendData->m_delay:0)) * MS_TICK_VALUE)) {
            trigger->msCounter = 0;
            pSendData->m_count++;
            trigger->currCount++;

            // only cylic message and not first cycle
            if (trigger->milliseconds && pSendData->m_firstCycle) {
                pSendData->m_firstCycle = false;
            }

            pro->sendFrame(pSendData);

        }
    }
}

void XSendWorker::sendDataCyclic(qint64 elapsed)
{
    for (int i = 0; i < m_pSendingDataCyclic->count(); i++) {
        sendDataByTrigger(&((*m_pSendingDataCyclic)[i]), elapsed);
    }
}

void XSendWorker::handleTick(int elapsed)
{
    if ((m_timerState == TimerPause)||(m_timerState == TimerStop)) {
        return;
    }

#if 0
    Q_UNUSED(elapsed);

    qint64 elapsed64;

    qint64 currCounter = QDateTime::currentMSecsSinceEpoch();
    if (m_preTickCounter == 0) {
        elapsed64 = MS_TICK_VALUE;
    } else {
        elapsed64 = currCounter - m_preTickCounter;
    }
    m_preTickCounter = currCounter;
#endif
    sendDataCyclic(elapsed);
}

void XSendWorker::resetTriggers()
{
    QList<XFrameData>::iterator it = m_pSendingDataCyclic->begin();
    while (it != m_pSendingDataCyclic->end()) {
        for (int j = 0; j < it->m_triggers.count(); j++) {
            it->m_triggers[j].msCounter = 0;
        }
        it++;
    }
}

void XSendWorker::resetCounters()
{
    QList<XFrameData>::iterator it = m_pSendingDataCyclic->begin();
    while (it != m_pSendingDataCyclic->end()) {
        for (int j = 0; j < it->m_triggers.count(); j++) {
            it->m_triggers[j].currCount = 0;
        }
        it++;
    }
}

void XSendWorker::setTimerState(TimerState s)
{
    switch (s) {
        case TimerRunning:
            break;
        case TimerPause:
            m_preTickCounter = 0;
            break;
        case TimerStop:
            m_preTickCounter = 0;
            m_stepMsCount = 0;
            m_curCount = 0;
            m_curCycle = 0;
            resetTriggers();
            break;
        default:
            break;
    }

#ifndef F_NO_DEBUG
    //qDebug() << tr("reset the timer state, state from %1 to %2").arg(m_timerState).arg(s);
#endif
    m_timerState = s;
}

void XSendWorker::stopThread()
{
    m_timerState = TimerStop;
    m_abortRun = true;
}

void XSendWorker::run()
{
    initialWorkThread();

    // Setup waitable Win32 periodic timer
    HANDLE hTE = (HANDLE)CreateWaitableTimer(NULL, false, NULL);
    if (hTE != NULL) {
        LARGE_INTEGER tLT;
        tLT.QuadPart = 0;
        if (!SetWaitableTimer(hTE, &tLT, m_clockRate, NULL, NULL, true)) {
            CloseHandle(hTE);
            hTE = NULL;
        }
    }

    // Wait for 10 ticks for stable timing
    if (hTE == NULL) {
        Sleep(m_clockRate * 10);
    } else {
        WaitForSingleObject(hTE, m_clockRate * 10);
    }

    // start our timing loop, wait for abort flag
    while (!m_abortRun)
    {
        static int loopCount = 0;

        if (hTE == NULL) {
            Sleep(m_clockRate);
        } else {
            WaitForSingleObject(hTE, m_clockRate);
        }

        // We should give chance for signal/slot and so on
#define PROCESS_QT_EVENT_INTERVAL 128
        if (loopCount++ % PROCESS_QT_EVENT_INTERVAL) {
            QCoreApplication::processEvents();
        }

        // Run timer tick after wait
        handleTick(m_clockRate);
    }

    // Shutdown Win32 timer
    if (hTE != NULL) {
        CloseHandle(hTE);
    }

    emit finished();
}
