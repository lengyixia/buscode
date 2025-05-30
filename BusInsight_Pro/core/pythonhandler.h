#ifndef PYTHONHANDLER_H
#define PYTHONHANDLER_H

#undef slots
extern "C" {
    #include <Python.h>
}
#define slots Q_SLOTS

#include <QObject>
#include <QString>
#include <QVariant>

class PythonHandler : public QObject {
    Q_OBJECT
public:
    explicit PythonHandler(QObject *parent = nullptr);
    ~PythonHandler();

    bool initialize();
    bool callPythonFunction(quint16 methodId, const QVariant &arg, QVariant &retParameter);
    bool configPythonFunction(const QString& pathName, const QString &moduleName, const QList<QPair<QString, quint16>> &funcPairList);
    void clearPythonFunction();
    bool getBindPythonFilePath(QString &pythonPath);

signals:
    void functionCallSucceeded(const QString &funRetData);

private:
    void setSystemPath(const QString &pathName);

private:
    bool m_initialized;
    QString m_moduleName;
    QString m_functionName;
    QString m_pythonPath;
    QMap<quint16, PyObject*> m_funcMap;
    PyObject *p_func = nullptr;
};

#endif // PYTHONHANDLER_H
