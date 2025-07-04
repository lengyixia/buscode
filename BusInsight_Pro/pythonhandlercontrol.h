#ifndef PYTHONHANDLERCONTROL_H
#define PYTHONHANDLERCONTROL_H

#include <QObject>
#include <QMap>
class PythonHandler;

class PythonHandlerControl : public QObject
{
    Q_OBJECT
public:
    explicit PythonHandlerControl(QObject *parent = nullptr);
    bool configPythonHandler(const quint16 &serviceId, const QString& pathName, const QString &moduleName, const QList<QPair<QString, quint16>> &funcPairList);
    void removePythonHandler(const quint16 &serviceId);
    bool getInstancePythonLoadStatus(const quint16 &serviceId);
    bool callPythonFunction(const quint16 &serviceId, quint16 methodId, const QVariant &arg, QVariant &retParameter);
    bool getInstanceBindPython(const quint16 &serviceId, QString &pythonPath);
    void clearPythonHandler();
signals:

private:
    QMap<quint16, PythonHandler*> m_pythonMap;
};

#endif // PYTHONHANDLERCONTROL_H
