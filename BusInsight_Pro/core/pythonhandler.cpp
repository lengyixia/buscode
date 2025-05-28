#include "pythonhandler.h"
#include <QDebug>
#include <QMessageBox>

PythonHandler::PythonHandler(QObject *parent) : QObject(parent), m_initialized(false) {
    m_pythonThread = new QThread(this);
    moveToThread(m_pythonThread);
    connect(m_pythonThread, &QThread::started, this, [this]() {
        m_initialized = initialize();
    });
    m_pythonThread->start();
}

PythonHandler::~PythonHandler() {
    m_pythonThread->quit();
    m_pythonThread->wait();
    if (m_initialized) {
        Py_Finalize();
    }
}

bool PythonHandler::initialize() {
    Py_Initialize();
    if (!Py_IsInitialized()) return false;

    PyRun_SimpleString("import sys");
    PyRun_SimpleString("sys.path.append('.')");

    return true;
}

bool PythonHandler::configPythonFunction(const QString& pathName, const QString &moduleName, const QString &functionName)
{
    setSystemPath(pathName);
    // 导入模块
    PyObject *pName = PyUnicode_DecodeFSDefault(moduleName.toUtf8().constData());
    PyObject *pModule = PyImport_Import(pName);
    Py_DECREF(pName);
    if (!pModule) return false;
    // 获取函数对象
    p_func = PyObject_GetAttrString(pModule, functionName.toUtf8().constData());
    if (!p_func || !PyCallable_Check(p_func)) return false;
    // python函数导入成功
    return true;
}

bool PythonHandler::callPythonFunction(const QVariant &parameter, QVariant &retParameter)
{
    if (!m_initialized) return false;
    if(!p_func) return false;
    PyObject *pArgs = PyTuple_New(1);
    if (!pArgs) return false;
    PyObject *pValue = nullptr;
    if(parameter.type() == QVariant::ByteArray)
    {
        QByteArray utf8 = parameter.toByteArray();
        pValue = PyUnicode_DecodeUTF8(utf8.constData(), utf8.size(), nullptr);
    }
    else
    {
        Py_INCREF(Py_None);
        pValue = Py_None;
    }
    if (!pValue || PyTuple_SetItem(pArgs, 0, pValue) != 0) return false;
    PyObject *pResult = PyObject_CallObject(p_func, pArgs);
    Py_DECREF(pArgs);
    if (!pResult) return false;
    Py_DECREF(pResult); // 使用完返回值后释放
    // 转换Python结果为QVariant
    QVariant result;
    if (PyUnicode_Check(pResult)) {
        PyObject *pStr = PyUnicode_AsUTF8String(pResult);
        result = QByteArray(PyBytes_AsString(pStr));
        Py_DECREF(pStr);
    }
    retParameter = result.toByteArray();
    Py_DECREF(pResult);
    return true;
}

void PythonHandler::setSystemPath(const QString &pathName)
{
    PyRun_SimpleString("import sys");
    PyRun_SimpleString(QString("sys.path.append('%1')").arg(pathName).toStdString().data());
}
