#ifndef PYCONTAINER_H
#define PYCONTAINER_H

#include "PythonQt.h"
#include "bscore.h"

#include <QObject>

class PythonQtScriptingConsole;

class PyContainer : public QObject
{
    Q_OBJECT
public:
    explicit PyContainer(BsCore *core, QObject *parent = nullptr);
    ~PyContainer();
    void evalFile(const QString &filePath);
    QVariant evalScript(const QString& script, int start = Py_file_input);
    QVariant call(const QString& callable, const QVariantList& args = QVariantList(), const QVariantMap& kwargs = QVariantMap());
    void createConsole(QWidget* parent = nullptr, Qt::WindowFlags i = 0);
    void showConsole();
    PythonQtObjectPtr &context() {return m_context;}
    void addObject(const QString &name, QObject *object);
    BsCore *getBsCore() const {return m_bsCore;}

signals:
    void registerCPPClass(const char *typeName,
                          const char *parentTypeName = nullptr,
                          const char *package = nullptr,
                          void *wrapperCreator = nullptr,
                          void *shell = nullptr);
    void eventTrigger(BsCore::eventType type, const QVariant &para);

public slots:
    void eventOperation(BsCore::eventType type, const QVariant &para);
    void pyTimeoutEvent(const QString &name);

private:
    PythonQtObjectPtr m_context;
    PythonQtObjectPtr m_wrapperModule;
    PythonQtScriptingConsole *m_console;
    BsCore *m_bsCore;
};

#endif // PYCONTAINER_H
