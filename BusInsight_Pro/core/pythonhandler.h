#ifndef PYTHONHANDLER_H
#define PYTHONHANDLER_H

#undef slots
extern "C" {
    #include <Python.h>
}
#define slots Q_SLOTS

#include <QObject>
#include <QThread>
#include <QString>
#include <QVariant>

class PythonHandler : public QObject {
    Q_OBJECT
public:
    explicit PythonHandler(QObject *parent = nullptr);
    ~PythonHandler();

    bool initialize();
    bool callPythonFunction(const QVariant &arg, QVariant &retParameter);
    bool configPythonFunction(const QString& pathName, const QString &moduleName, const QString &functionName);
    void clearPythonFunction();

signals:
    void functionCallSucceeded(const QString &funRetData);

private:
    void setSystemPath(const QString &pathName);

private:
    QThread *m_pythonThread;
    bool m_initialized;
    QString m_moduleName;
    QString m_functionName;
    PyObject *p_func = nullptr;
};

#endif // PYTHONHANDLER_H
