//
// To check python environment ready or not, you can execute sys.path in
// console
//
//

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "PythonQt.h"
#include "gui/PythonQtScriptingConsole.h"
#include "CustomObjects.h"
#include "qapplogging.h"
#include "pycontainer.h"
#include "scriptinterfacewindow.h"
#include "bscore.h"

#include <QGroupBox>
#include <QFuture>
#include <QtConcurrent>

static void msleep(int ms)
{
    QTime dieTime = QTime::currentTime().addMSecs(ms);

    while (QTime::currentTime() < dieTime) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    }
}

#if 0
static void runPython_pyCallCppObject(QFutureWatcher<void>& watcher, const QString &name)
{
    QFuture<void> future = QtConcurrent::run(std::function<void()>([name]() mutable
    {
        PyContainer pyContainer;

        pyContainer.evalScript(QString("print(\"execute in thread %1\")\n").arg(name));
        pyContainer.registerCPPClassBlocking("CustomObject", "","example", (void *)PythonQtCreateObject<CustomObjectWrapper>);
        CustomQObjectObject *co = new CustomQObjectObject();
        pyContainer.addObject("co", co);
        pyContainer.evalFile("pyCallCppObject.py");
        qDebug() << "CustomQObjectObject.m_firstName" << co->title();
    }));

    watcher.setFuture(future);
}

static void runPython_cppCallPy(QFutureWatcher<void>& watcher, const QString &name)
{
    QFuture<void> future = QtConcurrent::run(std::function<void()>([name]() mutable
    {
        PyContainer pyContainer;
        QVariant ret;

        pyContainer.evalScript(QString("print(\"execute in thread %1\")\n").arg(name));
        ret = pyContainer.evalScript(QString("3*3\n"), Py_eval_input);
        qDebug() << "evalScript return" << ret;

        pyContainer.evalFile("cppCallPy.py");
        ret = pyContainer.call("printStr", QVariantList()<<1<<2);
        qDebug() << "pyFunc return" << ret;
    }));

    watcher.setFuture(future);
}

static void runPython_keyPress(QFutureWatcher<void>& watcher, const QString &name)
{
    QFuture<void> future = QtConcurrent::run(std::function<void()>([name]() mutable
    {
        PyContainer pyContainer;
        QVariant ret;

        pyContainer.evalFile("pyKeyPress.py");
    }));

    watcher.setFuture(future);
}
#endif

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

//    auto connection1 = QObject::connect(PythonQt::self(), &PythonQt::pythonStdOut, [](const QString &s){
//        qDebug() << "pyStdout:" << s;
//    });

//    auto connection2 = QObject::connect(PythonQt::self(), &PythonQt::pythonStdErr, [](const QString &s){
//        qDebug() << "pyStderr:" << s;
//    });

//    BsCore *bs = new BsCore();
//    m_pyContainer = new PyContainer(bs);
//    m_pyContainer->createConsole(nullptr);
//    m_pyContainer->showConsole();

//    QFutureWatcher<void> watcherA;
//    runPython_pyCallCppObject(watcherA, "watcherA");
//    runPython_cppCallPy(watcherA, "watcherA");
//    runPython_keyPress(watcherA, "watcherA");

    qDebug() << "main thread work done.";
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionScripting_Interface_triggered()
{
    if (!m_scriptInterfaceWindow) {
        m_scriptInterfaceWindow = new ScriptInterfaceWindow(this);
    }
    m_scriptInterfaceWindow->show();
}
