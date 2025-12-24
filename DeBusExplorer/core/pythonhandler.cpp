#include "pythonhandler.h"
#include <QDebug>
#include <QMessageBox>
#include <QFileInfo>

PythonHandler::PythonHandler(QObject *parent) : QObject(parent), m_initialized(false)
{
     m_initialized = initialize();
}

PythonHandler::~PythonHandler() {
    clearPythonFunction(); // 确保释放函数对象
}

bool PythonHandler::initialize() {

    PyRun_SimpleString("import sys");
    PyRun_SimpleString("sys.path.append('.')");

    return true;
}

bool PythonHandler::configPythonFunction(const QString& pathName, const QString &moduleName, const QList<QPair<QString, quint16>> &funcPairList)
{
    clearPythonFunction();
    if(pathName.isEmpty()||moduleName.isEmpty())
        return false;
    m_pythonPath = QString("%1/%2").arg(pathName,moduleName);
    if(!QFileInfo(m_pythonPath+".py").exists())
        return false;
    qDebug()<<"configPythonFunctionconfigPythonFunctionconfigPythonFunction";
    setSystemPath(pathName);
    // 导入模块
    PyObject *pName = PyUnicode_DecodeFSDefault(moduleName.toUtf8().constData());
    PyObject *pModule = PyImport_Import(pName);
    Py_DECREF(pName);
    if (!pModule) return false;
    PyObject *reloadedModule = PyImport_ReloadModule(pModule);
    if(!reloadedModule)
    {
        Py_DECREF(pModule);
        return false;
    }
    Py_DECREF(pModule); // 释放旧模块引用
    pModule = reloadedModule; // 使用重新加载后的模块

    for(auto &funcPair : funcPairList)
    {
        auto funcName = funcPair.first;
        auto funcId = funcPair.second;
        PyObject *pFunc = PyObject_GetAttrString(pModule, funcName.toUtf8().constData());
        if(pFunc)
        {
            m_funcMap.insert(funcId, pFunc);
        }
        else
        {
            m_funcMap.insert(funcId, nullptr);
        }
    }
    // python函数导入成功
    return true;
}

void PythonHandler::clearPythonFunction()
{
    for(auto it = m_funcMap.begin(); it != m_funcMap.end(); it ++)
    {
        auto pFunc = it.value();
        if (pFunc)
        {
            Py_DECREF(pFunc);
        }
    }
    m_funcMap.clear();
    m_pythonPath.clear();
}

bool PythonHandler::getBindPythonFilePath(QString &pythonPath)
{
    pythonPath = m_pythonPath;
    return true;
}

bool PythonHandler::callPythonFunction(quint16 methodId, const QVariant &parameter, QVariant &retParameter)
{
    if (!m_initialized) return false;
    PyObject* pFunc = m_funcMap[methodId];
    if(!pFunc) return false;
    PyObject *pArgs = PyTuple_New(1);
    if (!pArgs) return false;
    PyObject *pValue = nullptr;
    qDebug() << "218738982118219648712";
    if(parameter.type() == QVariant::String)
    {
        // 使用PyUnicode_FromStringAndSize以确保UTF-8编码
        QByteArray utf8 = parameter.toString().toUtf8();
        pValue = PyUnicode_DecodeUTF8(utf8.constData(), utf8.size(), nullptr);
    }
    else
    {
        pValue = Py_None; // 不需要增加引用计数，Py_None是单例
    }

    // 设置元组元素
    if (PyTuple_SetItem(pArgs, 0, pValue) != 0) {
        // 设置失败，需要释放资源
        Py_DECREF(pArgs);
        if (pValue != Py_None) { // 只有当pValue不是Py_None时才需要减少引用计数
            Py_DECREF(pValue);
        }
        return false;
    }

    // 调用Python函数
    PyObject *pResult = PyObject_CallObject(pFunc, pArgs);
    Py_DECREF(pArgs); // 总是释放元组
    qDebug() << "sahdiiuywqunsamdpakcx";
    if (!pResult) {
        // 调用失败，检查Python错误
        PyErr_Print();
        return false;
    }
    // 转换Python结果为QVariant
    QVariant result;
    if (PyUnicode_Check(pResult))
    {
        PyObject *pStr = PyUnicode_AsUTF8String(pResult);
        if (pStr)
        {
            result = QString(PyBytes_AsString(pStr));
            Py_DECREF(pStr);
        }
        else
        {
            PyErr_Print();
        }
    }

    retParameter = result.toString();
    Py_DECREF(pResult); // 只释放一次
    return true;
}

void PythonHandler::setSystemPath(const QString &pathName)
{
    QString checkPath = QString("if '%1' not in sys.path: sys.path.append('%1')")
                           .arg(pathName.toStdString().data());
    PyRun_SimpleString("import sys");
    PyRun_SimpleString(checkPath.toStdString().data());
}
