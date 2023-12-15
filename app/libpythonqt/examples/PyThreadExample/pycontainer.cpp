#include "pycontainer.h"
#include "PythonQt.h"
#include "gui/PythonQtScriptingConsole.h"
#include "qapplogging.h"

#include <QThread>
#include <QEventLoop>

PyContainer::PyContainer(QObject *parent)
    : QObject(parent)
    , m_console(nullptr)
{
    {
        PYTHONQT_GIL_SCOPE;
        m_context = PythonQt::self()->createUniqueModule();
        m_context.evalScript(QString("import sys\n"));
//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\SquishPython270\\\\python\\\\Lib')\n"));
//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\SquishPython270\\\\python\\\\Lib\\\\site-packages')\n"));

        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\Lib')\n"));
        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\Lib\\\\site-packages')\n"));
        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\libs')\n"));
        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\DLLs')\n"));
        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\lib\\\\plat-win')\n"));

    }

    PyContainerManager &pyMgr = PyContainerManager::instance();
    connect(this, &PyContainer::registerCPPClass, &pyMgr, &PyContainerManager::registerCPPClass);
}

PyContainer::~PyContainer()
{
    if ((nullptr != m_console)
        && (nullptr == m_console->parent())
            ) {
        delete m_console;
    }
}

void PyContainer::evalFile(const QString &filePath)
{
    PYTHONQT_GIL_SCOPE;
    m_context.evalFile(filePath);
}

QVariant PyContainer::evalScript(const QString &script, int start)
{
//    qDebug() << "PyContainer::evalScript() Thread : " << QThread::currentThreadId();
    QVariant result;

    PYTHONQT_GIL_SCOPE;
    result = m_context.evalScript(script, start);

    return result;
}

QVariant PyContainer::call(const QString &callable, const QVariantList &args, const QVariantMap &kwargs)
{
    PYTHONQT_GIL_SCOPE;
    return m_context.call(callable, args, kwargs);
}

void PyContainer::createConsole(QWidget *parent, Qt::WindowFlags i)
{
    m_console = new PythonQtScriptingConsole(parent, m_context, i);
}

void PyContainer::showConsole()
{
    if (m_console) {
        m_console->show();
    }
}

void PyContainer::addObject(const QString &name, QObject *object)
{
    PYTHONQT_GIL_SCOPE;
    m_context.addObject(name, object);
}

void PyContainer::registerCPPClassBlocking(const char *typeName,
                                           const char *parentTypeName,
                                           const char *package,
                                           void *wrapperCreator,
                                           void *shell)
{
    emit registerCPPClass(typeName, parentTypeName, package, wrapperCreator, shell);

    PyContainerManager &pyMgr = PyContainerManager::instance();
    QEventLoop loop;
    auto connection = QObject::connect(&pyMgr, &PyContainerManager::registerClassFinished, &loop, &QEventLoop::quit);
    loop.exec();
    QObject::disconnect(connection);

    return;
}

void PyContainerManager::init()
{
    PythonQt::init(PythonQt::IgnoreSiteModule|PythonQt::RedirectStdOut);
    //PythonQt::init();
    PythonQt::setEnableThreadSupport(true);

    PyEval_SaveThread();
}

void PyContainerManager::registerCPPClass(const char *typeName,
                                          const char *parentTypeName,
                                          const char *package,
                                          void *wrapperCreator,
                                          void *shell)
{
    PYTHONQT_GIL_SCOPE;
    PythonQt::self()->registerCPPClass(typeName,
                                       parentTypeName,
                                       package,
                                       (PythonQtQObjectCreatorFunctionCB *)wrapperCreator,
                                       (PythonQtShellSetInstanceWrapperCB *)shell
                                       );
    emit registerClassFinished();
}
