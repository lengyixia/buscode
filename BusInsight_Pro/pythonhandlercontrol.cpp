#include "pythonhandlercontrol.h"
#include "pythonhandler.h"

PythonHandlerControl::PythonHandlerControl(QObject *parent) : QObject(parent)
{

}

bool PythonHandlerControl::configPythonHandler(const quint16 &serviceId, const QString &pathName, const QString &moduleName, const QList<QPair<QString, quint16> > &funcPairList)
{
    if(!m_pythonMap.contains(serviceId))
    {
        PythonHandler *handler = new PythonHandler;
        if(!handler->initialize())
        {
            delete  handler;
            return false;
        }
        if(!handler->configPythonFunction(pathName, moduleName, funcPairList))
        {
            delete  handler;
            return false;
        }
        m_pythonMap.insert(serviceId, handler);
    }
    else
    {
        PythonHandler *handler = m_pythonMap[serviceId];
        if(!handler->configPythonFunction(pathName, moduleName, funcPairList))
        {
            delete  handler;
            m_pythonMap.remove(serviceId);
            return false;
        }
    }
    m_pythonFiles.insert(pathName+"/"+moduleName+".py");
    return true;
}

void PythonHandlerControl::removePythonHandler(const quint16 &serviceId)
{
    if(!m_pythonMap.contains(serviceId)) return;
    PythonHandler *handler = m_pythonMap[serviceId];
    delete  handler;
    m_pythonMap.remove(serviceId);
}

bool PythonHandlerControl::getInstancePythonLoadStatus(const quint16 &serviceId)
{
    return m_pythonMap.contains(serviceId);
}

bool PythonHandlerControl::callPythonFunction(const quint16 &serviceId, quint16 methodId, const QVariant &arg, QVariant &retParameter)
{
    if(!m_pythonMap.contains(serviceId)) return false;
    return m_pythonMap[serviceId]->callPythonFunction(methodId, arg, retParameter);
}

bool PythonHandlerControl::getInstanceBindPython(const quint16 &serviceId, QString &pythonPath)
{
    if(!m_pythonMap.contains(serviceId)) return false;
    return m_pythonMap[serviceId]->getBindPythonFilePath(pythonPath);
}

void PythonHandlerControl::clearPythonHandler()
{
    qDeleteAll(m_pythonMap);
    m_pythonMap.clear();
}


