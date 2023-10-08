#include "projectobject.h"

ProjectObject::ProjectObject(QObject *parent)
    : QObject(parent)
{
}

void ProjectObject::setRunning(bool running)
{
    if(m_running == running) return;
    m_running = running;
    emit runningChange(m_running);
}

bool ProjectObject::getRunning()
{
    return m_running;
}
