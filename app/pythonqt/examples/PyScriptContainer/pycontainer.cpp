#include "pycontainer.h"
#include "PythonQt.h"
#include "gui/PythonQtScriptingConsole.h"
#include "qapplogging.h"

#include <QThread>
#include <QEventLoop>
#include <QTimer>

#ifdef PYTHONQT_GIL_SCOPE
#undef PYTHONQT_GIL_SCOPE
#define PYTHONQT_GIL_SCOPE
#endif

PyContainer::PyContainer(BsCore *core, QObject *parent)
    : QObject(parent)
    , m_console(nullptr)
    , m_bsCore(core)
{
    connect(this, &PyContainer::eventTrigger, this, &PyContainer::eventOperation);
    PythonQt::init(PythonQt::IgnoreSiteModule|PythonQt::RedirectStdOut);

    {
        m_context = PythonQt::self()->getMainModule();
        m_wrapperModule = PythonQt::self()->createUniqueModule();
//        m_context.evalScript(QString("import sys\n"));
////        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\SquishPython270\\\\python\\\\Lib')\n"));
////        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\SquishPython270\\\\python\\\\Lib\\\\site-packages')\n"));

//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\Lib')\n"));
//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\Lib\\\\site-packages')\n"));
//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\libs')\n"));
//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\DLLs')\n"));
//        m_context.evalScript(QString("sys.path.insert(0, 'd:\\\\xPortable\\\\Tools\\\\python\\\\Wpy32-2710\\\\python-2.7.10\\\\lib\\\\plat-win')\n"));
    }

    if (m_bsCore) {
        PythonQt::self()->registerCPPClass("BsMessage", "", "bsWrapper", PythonQtCreateObject<BsMessageWrapper>);
        PythonQt::self()->registerCPPClass("Timer", "", "bsWrapper", PythonQtCreateObject<QTimer>);
//        m_context.addObject("m_bscore", m_bsCore);
        m_wrapperModule.addObject("m_bscore", m_bsCore);
        connect(m_bsCore, &BsCore::pyTimeout, this, &PyContainer::pyTimeoutEvent);
    }
//    PythonQt::self()->registerCPPClass(typeName,
//                                       parentTypeName,
//                                       package,
//                                       (PythonQtQObjectCreatorFunctionCB *)wrapperCreator,
//                                       (PythonQtShellSetInstanceWrapperCB *)shell
//                                       );

    m_wrapperModule.evalFile("D:/gitSource/studyCode/pyStudy/build-PythonQt-mingw730_32_qt5101-Debug/lib/PythonQt_module0.py");
//    PyContainerManager &pyMgr = PyContainerManager::instance();
//    connect(this, &PyContainer::registerCPPClass, &pyMgr, &PyContainerManager::registerCPPClass);
}

PyContainer::~PyContainer()
{
    if ((nullptr != m_console)
        && (nullptr == m_console->parent())
            ) {
        delete m_console;
    }

//    delete m_bsCore;
//    PythonQt::cleanup();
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

void PyContainer::eventOperation(BsCore::eventType type, const QVariant &para)
{
    QString fucName = "";
    if (!m_bsCore->getRegisterFuc(type, para, fucName)) {
        return;
    }

    m_context.call(fucName);
}

void PyContainer::pyTimeoutEvent(const QString &name)
{
    eventOperation(BsCore::eTimer, name);
}
