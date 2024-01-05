#ifndef PYCONTAINER_H
#define PYCONTAINER_H

#include "PythonQt.h"

#include <QObject>

class PythonQtScriptingConsole;

template <typename T, typename D = T>
class Singleton
{
    friend D;

public:
    static T& instance();

private:
    Singleton() = default;
    ~Singleton() = default;
    Singleton( const Singleton& ) = delete;
    Singleton& operator=( const Singleton& ) = delete;
};

template <typename T, typename D>
T& Singleton<T, D>::instance()
{
    static D inst;
    return inst;
}

class PyContainerManager : public QObject, public Singleton<PyContainerManager>
{
    Q_OBJECT
public:
    void init();

public slots:
    void registerCPPClass(const char *typeName,
                          const char *parentTypeName,
                          const char *package,
                          void *wrapperCreator,
                          void *shell);

signals:
    void registerClassFinished();

private:

};

class PyContainer : public QObject
{
    Q_OBJECT
public:
    explicit PyContainer(QObject *parent = nullptr);
    ~PyContainer();
    void evalFile(const QString &filePath);
    QVariant evalScript(const QString& script, int start = Py_file_input);
    QVariant call(const QString& callable, const QVariantList& args = QVariantList(), const QVariantMap& kwargs = QVariantMap());
    void createConsole(QWidget* parent = nullptr, Qt::WindowFlags i = 0);
    void showConsole();
    PythonQtObjectPtr &context() {return m_context;}
    void addObject(const QString &name, QObject *object);
    void registerCPPClassBlocking(const char *typeName,
                                  const char *parentTypeName = nullptr,
                                  const char *package = nullptr,
                                  void *wrapperCreator = nullptr,
                                  void *shell = nullptr);

signals:
    void registerCPPClass(const char *typeName,
                          const char *parentTypeName = nullptr,
                          const char *package = nullptr,
                          void *wrapperCreator = nullptr,
                          void *shell = nullptr);

private:
    PythonQtObjectPtr m_context;
    PythonQtScriptingConsole *m_console;
};

#endif // PYCONTAINER_H
