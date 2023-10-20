#ifndef PYCONTAINER_H
#define PYCONTAINER_H

#include "PythonQt.h"
#include <QObject>
#include <QFuture>
/// @date: 2023.08.30 change by name
/// @brief:
class BsCore;
class PythonQtScriptingConsole;

class PyContainer : public QObject
{
    Q_OBJECT
public:


    explicit PyContainer(QObject *parent = nullptr);
    ~PyContainer();
    void evalFile(const QString &filePath);
    QVariant evalScript(const QString& script, int start = Py_file_input);
//    void testRunPythonFile(const QString &filePath);
    QVariant call(const QString& callable, const QVariantList& args = QVariantList(), const QVariantMap& kwargs = QVariantMap());
    void createConsole(QWidget* parent = nullptr, Qt::WindowFlags i = 0);
    PythonQtScriptingConsole *createNewConsole(QWidget* parent = nullptr, Qt::WindowFlags i = 0);
    void showConsole();
    PythonQtObjectPtr &context() {return m_context;}
    void addObject(const QString &name, QObject *object);
    void addBsCore(BsCore* bscore);
//    void addBsCore();
    void evalFileByModuleName(const QString &filePath, const QString &moduleName);
    QVariant callByModuleName(const QString &moduleName,
                              const QString& callable,
//                              const QString &scriptPath,
                              const QVariantList& args = QVariantList(),
                              const QVariantMap& kwargs = QVariantMap());
    void deleteModule(QString moduleName);

    const QHash<QString, PythonQtObjectPtr> &modules() const;

signals:
    void registerCPPClass(const char *typeName,
                          const char *parentTypeName = nullptr,
                          const char *package = nullptr,
                          void *wrapperCreator = nullptr,
                          void *shell = nullptr);

private:
    PythonQtObjectPtr m_context;
    PythonQtObjectPtr m_wrapperModule;
    PythonQtScriptingConsole *m_console;
    QHash<QString, PythonQtObjectPtr> m_modules;

};

#endif // PYCONTAINER_H
