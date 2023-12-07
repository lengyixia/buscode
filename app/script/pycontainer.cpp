#include "pycontainer.h"
#include "PythonQt.h"
#include "gui/PythonQtScriptingConsole.h"
#include "bscore.h"
//#include "qapplogging.h"

#include <QThread>
#include <QEventLoop>
#include <QTimer>
#include <QtConcurrent>


#ifdef PYTHONQT_GIL_SCOPE
#undef PYTHONQT_GIL_SCOPE
#define PYTHONQT_GIL_SCOPE
#endif
/// @date: 2023.08.30 change by name
/// @brief:
PyContainer::PyContainer(QObject *parent)
    : QObject(parent)
    , m_console(nullptr)
{
//    PythonQt::init();
//    PythonQt::init(/*PythonQt::IgnoreSiteModule|*/PythonQt::RedirectStdOut);
//    auto connection1 = QObject::connect(PythonQt::self(), &PythonQt::pythonStdOut, [&](const QString &s){
//        qInfo() << "pyStdout:" << s;
//    });
//    auto connection2 = QObject::connect(PythonQt::self(), &PythonQt::pythonStdErr, [&](const QString &s){
//        qInfo() << "pyStderr:" << s;
//    });

    {
//        m_wrapperModule = PythonQt::self()->getMainModule();
        //:/SapaPyLib_Jedi/sapa_jedi.py
        /// @date: 2023.09.5 change by ly
        /// @brief:
        m_wrapperModule = PythonQt::self()->createModuleFromFile("SapaPyLib", ":/resource/SapaPyLib_Jedi/SapaPyLib.py");
//        m_context = PythonQt::self()->createModuleFromFile("SapaPyLib", "SapaPyLib.py");
        m_context = PythonQt::self()->getMainModule();
        QString runPath = QDir::homePath() + "/AppData/Local/SapaProject/python/";
//        QString runPath = "C:/Users/lai/Desktop/wizbus4/businisight_pro/app/src/app/resource/";
        QString code = "import sys\nif \'" + runPath + "\' not in sys.path:\n    sys.path.append(\'" + runPath +"\')";
        m_context.evalScript(code);
    }
    PythonQt::self()->registerCPPClass("BsMessage", "", "bsWrapper", PythonQtCreateObject<BsMessageWrapper>);
    PythonQt::self()->registerCPPClass("BsSignalInfo", "", "bsWrapper", PythonQtCreateObject<BsSignalInfoWrapper>);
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
//    m_wrapperModule.evalFile(filePath);
}

QVariant PyContainer::evalScript(const QString &script, int start)
{
    QVariant result;

    PYTHONQT_GIL_SCOPE;
    result = m_context.evalScript(script, start);

    return result;
}

//void PyContainer::testRunPythonFile(const QString &filePath)
//{
//    qInfo()<<"1";
//    PythonQtObjectPtr testModule = PythonQt::self()->createModuleFromFile("sapyTestModule", filePath);
//    qInfo()<<"2";
////    testModule.evalFile(filePath);
//    qInfo()<<"3";
//}

QVariant PyContainer::call(const QString &callable, const QVariantList &args, const QVariantMap &kwargs)
{
    PYTHONQT_GIL_SCOPE;
    return m_context.call(callable, args, kwargs);
}

void PyContainer::createConsole(QWidget *parent, Qt::WindowFlags i)
{
    m_console = new PythonQtScriptingConsole(parent, m_context, i);
}

PythonQtScriptingConsole *PyContainer::createNewConsole(QWidget* parent, Qt::WindowFlags i)
{
    PythonQtObjectPtr context = PythonQt::self()->getMainModule();
    PythonQtScriptingConsole *console = new PythonQtScriptingConsole(parent, context, i);
    return console;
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

void PyContainer::addBsCore(BsCore *bscore)
{
    PYTHONQT_GIL_SCOPE;
//    BsCore &bscore = AppSingleton<BsCore>::instance();
    m_wrapperModule.addObject("m_bscore", bscore);
//    m_context.addObject("m_bscore", bscore);
}

void PyContainer::evalFileByModuleName(const QString &filePath, const QString &moduleName)
{
    m_modules.insert(moduleName, PythonQt::self()->createModuleFromFile(moduleName, filePath));
}

QVariant PyContainer::callByModuleName(const QString &moduleName,
                          const QString& callable,
//                          const QString &scriptPath,
                          const QVariantList& args,
                          const QVariantMap& kwargs)
{
    if (!m_modules.contains(moduleName)) {
        return QVariant();
    }

    PYTHONQT_GIL_SCOPE;
    return m_modules[moduleName].call(callable, args, kwargs);
//    if (!m_modules.contains(moduleName + "-" + callable)) {
//       m_modules.insert(moduleName + "-" + callable, PythonQt::self()->createModuleFromFile(moduleName, scriptPath));
//    }
//    m_modules[moduleName + "-" + callable].call(callable, args, kwargs);
}

void PyContainer::deleteModule(QString moduleName){
    if(m_modules.contains(moduleName))
        m_modules.remove(moduleName);
}

const QHash<QString, PythonQtObjectPtr> &PyContainer::modules() const
{
    return m_modules;
}
