#ifndef EVENTTHREAD_H
#define EVENTTHREAD_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QThread>
#include "pycontainer.h"

class EventThread : public QThread
{
public:
    explicit EventThread(QObject *parent = nullptr);

    void setContent(PyContainer *container, const QString moduleName, const QString fucName, const QString scriptPath, const QVariantList para = QVariantList()) {
        m_container = container;
        m_moduleName = moduleName;
        m_fucName = fucName;
        m_scriptPath = scriptPath;
        m_para = para;
    }

protected:
    void run() override;
private:
    PyContainer *m_container;
    QString m_moduleName;
    QString m_fucName;
    QString m_scriptPath;
    QVariantList m_para;
};
Q_DECLARE_METATYPE(EventThread *);
#endif // EVENTTHREAD_H
