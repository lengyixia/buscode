#include "pycontainer.h"
#include "PythonQt.h"
#include "PythonQtScriptingConsole.h"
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

PyContainer::PyContainer(QObject *parent)
    : QObject(parent)
    , m_console(nullptr)
{
    {
        m_wrapperModule = PythonQt::self()->createModuleFromFile("SapaPyLib", "SapaPyLib.py"); //加载"SapaPyLib.py"的python模块
        m_context = PythonQt::self()->getMainModule(); //获取主python模块
        QString runPath = QDir::homePath() + "/AppData/Local/SapaProject/python/";
        QString code = "import sys\nif \'" + runPath + "\' not in sys.path:\n    sys.path.append(\'" + runPath +"\')";
        m_context.evalScript(code); //将目录添加到Python系统路径中
    }
    //将BsMessage和BsSignalInfo两个c++类注册到python中，这将允许python使用c++类的实例
    PythonQt::self()->registerCPPClass("BsMessage", "", "bsWrapper", PythonQtCreateObject<BsMessageWrapper>);
    PythonQt::self()->registerCPPClass("BsSignalInfo", "", "bsWrapper", PythonQtCreateObject<BsSignalInfoWrapper>);
}

PyContainer::~PyContainer()
{
    if ((nullptr != m_console)&& (nullptr == m_console->parent()))
    {
        delete m_console;
    }
//    delete m_bsCore;
//    PythonQt::cleanup();
}

void PyContainer::evalFile(const QString &filePath)
{
    PYTHONQT_GIL_SCOPE;
    m_context.evalFile(filePath); //evaluates the given script code from file
}

//执行python脚本，并返回结果
QVariant PyContainer::evalScript(const QString &script, int start)
{
    QVariant result;

    PYTHONQT_GIL_SCOPE; //保证线程安全
    result = m_context.evalScript(script, start); //evaluates the given script code and returns the result value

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

//调用由callable参数指定的Python函数或方法，传递参数args和关键字参数kwargs
QVariant PyContainer::call(const QString &callable, const QVariantList &args, const QVariantMap &kwargs)
{
    //call the given python object (in the scope of the current object), returns the result converted to a QVariant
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
    //该函数没有用过？（jyq）
    if (m_console) {
        m_console->show();
    }
}

void PyContainer::addObject(const QString &name, QObject *object)
{
    //add the given object to the module as a variable with name (it can be removed via clearVariable)
    PYTHONQT_GIL_SCOPE;
    m_context.addObject(name, object);
}

void PyContainer::addBsCore(BsCore *bscore)
{
    PYTHONQT_GIL_SCOPE;
    m_wrapperModule.addObject("m_bscore", bscore);
}

//用文件中评估的内容创建一个 Python 模块。该模块与指定的 moduleName 相关联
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
}

void PyContainer::deleteModule(QString moduleName){
    if(m_modules.contains(moduleName))
        m_modules.remove(moduleName);
}

const QHash<QString, PythonQtObjectPtr> &PyContainer::modules() const
{
    return m_modules;
}
