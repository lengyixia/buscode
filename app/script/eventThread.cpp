#include "eventThread.h"
#include "bscore.h"
#include "appsingleton.h"
/// @date: 2023.08.30 change by name
/// @brief:
EventThread::EventThread(QObject *parent) : QThread(parent)
{

}

void EventThread::run() {
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.m_containerMutex.lock();
    m_container->callByModuleName(m_moduleName, m_fucName,/* m_scriptPath,*/ m_para);
    bsCore.m_containerMutex.unlock();
}
