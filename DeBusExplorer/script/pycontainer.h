#ifndef PYCONTAINER_H
#define PYCONTAINER_H

#include "PythonQt.h"
#include <QObject>
#include <QFuture>

class BsCore;
class PythonQtScriptingConsole;

/**
 * @brief The PyContainer class：这个类实现了对PythonQt库的封装，PythonQt库的使用说明见
 * https://mevislab.github.io/pythonqt/Developer.html
 */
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
    PythonQtScriptingConsole *m_console; //控制台指针
    QHash<QString, PythonQtObjectPtr> m_modules;

};

#endif // PYCONTAINER_H
