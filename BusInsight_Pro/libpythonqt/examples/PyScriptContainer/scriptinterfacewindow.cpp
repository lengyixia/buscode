#include "scriptinterfacewindow.h"
#include "ui_scriptinterfacewindow.h"
#include "qapplogging.h"
#include "pycontainer.h"
#include "qxnetlib/inetclient.h"
#include "bscore.h"

#include <QFileDialog>
#include <QVariant>

using namespace XNL_NAMESPACE;

ScriptInterfaceWindow::ScriptInterfaceWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ScriptInterfaceWindow)
{
    qRegisterMetaType<BsMessage>("BsMessage");

    ui->setupUi(this);

    //m_currPyFilePath = "d:\\gitSource\\PythonQt\\examples\\PyScriptContainer\\bsCore.py";
    m_currPyFilePath = "d:\\gitSource\\studyCode\\pyStudy\\PythonQt\\examples\\PyScriptContainer\\bsCore.py";

    //    connect(m_nc, &INetClient::rteSignalUpdated, this, &Widget::sigValueUpdated);
//    connect(m_nc, &INetClient::rteSignalAliveTimeout, this, &Widget::handleSigAliveTimeout);

    // m_bsCore must not have parent, since pythonQt will delete it
    m_bsCore = new BsCore(this);

    m_nc = new INetClient(this);
    QStringList sl = m_nc->availableDevices();
    if (!sl.isEmpty()) {
        QString devName = (sl.count() > 1)?sl.at(1):sl.first();
        if (!devName.isEmpty()) {
            m_nc->connectDevice(devName);
            //nc->setServerAddress();
        }
    }

//    connect(m_nc, &INetClient::netFrameReceived, this, [&](const QSharedPointer<NetFrame> &fp){
//        qDebug() << "NetFrame rx:" << fp->data().toHex(' ');
//        BsMessage msg;
//        msg.m_data = fp->data();
//        auto v = QVariant::fromValue(msg);
//        emit m_bsCore->frameReceived(v);

//    });

    connect(m_bsCore, &BsCore::rawSend, m_nc, &INetClient::sendRawData);

    m_pyContainer = new PyContainer(m_bsCore, this);
    connect(m_nc, &INetClient::netFrameReceived, this, [&](const QSharedPointer<NetFrame> &fp){
        qDebug() << "NetFrame rx:" << fp->data().toHex(' ');
        BsMessage msg;
        msg.m_data = fp->data();
        auto v = QVariant::fromValue(msg);
        m_pyContainer->call("on_messageReceived", QVariantList() << v);
    });

    auto connection1 = QObject::connect(PythonQt::self(), &PythonQt::pythonStdOut, [&](const QString &s){
        qDebug() << "pyStdout:" << s;
        outputPyLine(s);
    });
    auto connection2 = QObject::connect(PythonQt::self(), &PythonQt::pythonStdErr, [&](const QString &s){
        qDebug() << "pyStderr:" << s;
        outputPyLine(s);
    });
}

ScriptInterfaceWindow::~ScriptInterfaceWindow()
{
    delete m_pyContainer;
    delete ui;
}

void ScriptInterfaceWindow::outputPyLine(const QString &s)
{
    static QString line;
    QTextCursor prev_cursor = ui->pteLog->textCursor();
    ui->pteLog->moveCursor (QTextCursor::End);
    ui->pteLog->insertPlainText (s);
    ui->pteLog->setTextCursor (prev_cursor);

//    auto text = s;
//    line.append(text);
//    qDebug() << "line" << line;
//    if (s.endsWith('\n')) {
//        ui->pteLog->appendPlainText(text);
//        line.clear();
//    }
}

void ScriptInterfaceWindow::keyPressEvent(QKeyEvent *event)
{
    m_pyContainer->call("on_key", QVariantList() << event->key());

}

void ScriptInterfaceWindow::on_pbLoad_clicked()
{
    m_currPyFilePath = QFileDialog::getOpenFileName(this, "Load Script", QString(), "*.py");
    if (!m_currPyFilePath.isNull()) {
        ui->leFilePath->setText(QFileInfo(m_currPyFilePath).absoluteFilePath());
    }
}

void ScriptInterfaceWindow::on_pbRun_clicked()
{
    QVariant ret;

//    QString fileName = "D:/gitSource/studyCode/pyStudy/build-PythonQt-mingw730_32_qt5101-Debug/lib/BusInsightWrapper.py";
//    m_pyContainer->evalFile(fileName);
//    m_pyContainer->evalScript(QString("from PythonQt import bssdascore  \n"));
    m_pyContainer->evalFile(m_currPyFilePath);
//    m_pyContainer->call("on_start");
    emit m_pyContainer->eventTrigger(BsCore::eStart, "default");

//    ret = m_pyContainer->call("printStr", QVariantList()<<1<<2);
//    qDebug() << "pyFunc return" << ret;
}

void ScriptInterfaceWindow::on_pbStop_clicked()
{

}

void ScriptInterfaceWindow::on_pbClear_clicked()
{
    ui->pteLog->clear();
}
