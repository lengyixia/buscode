#include "project.h"
//#include "hal.h"
//#include "busengine.h"
#include "xbusframe.h"
//#include "settingsmanager.h"
#include "windows.h"

#include <QProcess>
#include <QFileInfo>
#include <QThread>
#include <QSettings>
#include <QMessageBox>
#include <QApplication>
#include <QDir>
#include <QDebug>
#include <QTimer>
/// @date: 2023.08.30 change by name
/// @brief:
static const char SAINT_ENGINE_NAME[] = "Saint Bus Engine 2.exe";
static const char ICITS_ENGINE_NAME[] = "iEngine.exe";

Project::~Project()
{
    m_workerThread->quit();
    m_workerThread->wait();
}

/*!
 * \brief Project::initHAL
 *
 * \param mode Since we have implement all connections in iEngine, this
 * parameter is unused now.
 *
 */
void Project::initHAL(int mode)
{
    Q_UNUSED(mode);

    if (!openBusEngine()) {
        int ret = QMessageBox::warning(NULL,
                                       tr("Warning"),
                                       tr("The bus engine app has not been found, please reinstall the BusInsight application to fix it."),
                                       QMessageBox::Ok,
                                       QMessageBox::Ok);

        switch (ret) {
            case (QMessageBox::Ok):
            {
                QTimer::singleShot(250, qApp, SLOT(quit()));
                break;
            }
            default:
                break;
        }
        return;
    }

//    registerHAL(new BusEngine(this));
//    setupSig(hals[0]);
}

//void Project::setupSig(HAL *hal)
//{
//    if(current != NULL && current != hal) {
//        disconnect(this, &Project::sigRefreshDevice, current, &HAL::slotRefreshDevice);
//        disconnect(this, &Project::sigOpenDevice, current, &HAL::slotOpenDevice);
//        disconnect(this, &Project::sigCloseDevice, current, &HAL::slotCloseDevice);
//        disconnect(this, &Project::sigSendRawData, current, &HAL::sendRawData);
//        disconnect(this, &Project::sigSendFrame, current, &HAL::sendFrame);
//        disconnect(this, &Project::sigServerChanged, current, &HAL::changeServer);
//        disconnect(current, &HAL::updateDeviceList, this, &Project::updateDeviceList);
//        disconnect(current, &HAL::updateDeviceConnState, this, &Project::updateDeviceConnState);
//        disconnect(current, &HAL::cmdFrameResponse, this, &Project::halCmdFrameResponse);
//        disconnect(current, &HAL::upgradeFrameResponse, this, &Project::halUpgradeResponse);
//        disconnect(current, &HAL::normalFrame, this, &Project::handleFrame);
//        disconnect(current, &HAL::reConDev, this, &Project::reConDev);
//    }

//    current = hal;
//    m_workerThread = new QThread;
//    current->moveToThread(m_workerThread);
//    connect(m_workerThread, &QThread::started, current, &HAL::run);
//    connect(m_workerThread, &QThread::finished, m_workerThread, &QThread::deleteLater);
//    connect(this, &Project::sigRefreshDevice, current, &HAL::slotRefreshDevice, Qt::QueuedConnection);
//    connect(this, &Project::sigOpenDevice, current, &HAL::slotOpenDevice, Qt::QueuedConnection);
//    connect(this, &Project::sigCloseDevice, current, &HAL::slotCloseDevice, Qt::QueuedConnection);
//    connect(this, &Project::sigSendRawData, current, &HAL::sendRawData);

//    connect(this, &Project::sigSendFrame, current, &HAL::sendFrame);
//    connect(this, &Project::sigServerChanged, current, &HAL::changeServer);
//    connect(current, &HAL::updateDeviceList, this, &Project::updateDeviceList);
//    connect(current, &HAL::updateDeviceConnState, this, &Project::updateDeviceConnState);
//    connect(current, &HAL::cmdFrameResponse, this, &Project::halCmdFrameResponse);
//    connect(current, &HAL::upgradeFrameResponse, this, &Project::halUpgradeResponse);
//    connect(current, &HAL::isotpFrameResponse, this, &Project::halIsotpResponse);
//    connect(current, &HAL::normalFrame, this, &Project::handleFrame);
//    connect(current, &HAL::reConDev, this, &Project::reConDev);
//#ifdef XMSG_TEST
//    connect(current, &HAL::canMessageReceived, this, &Project::handle_canMessageReceived);
//#endif
//    SetPriorityClass(GetCurrentProcess(), REALTIME_PRIORITY_CLASS);
//    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
//    m_workerThread->start(QThread::TimeCriticalPriority);

////#ifndef F_NO_DEBUG
//    qDebug()<< "HAL driver mode is" << hal->getMode();
////#endif
//}

#ifdef XMSG_TEST
#include "xcanmessage.h"
void Project::handle_canMessageReceived(const QSharedPointer<XMessage> &msg)
{
    const QSharedPointer<XCanMessage> canMsg = msg.dynamicCast<XCanMessage>();
    qDebug() << canMsg->id();
}
#endif

bool executeFile(QString f)
{
    QFileInfo file(f);
#ifndef F_NO_DEBUG
    qDebug() << QObject::tr("f = %1").arg(f);
#endif
    if(file.exists()) {
        QProcess *busEngine = new QProcess();
        busEngine->startDetached("\"" + f + "\"");
        Sleep(1000);
        return true;
    }
    return false;
}

bool Project::checkSaintBusEngine()
{
#ifdef Q_OS_WIN
    QString path1 = "C:\\Program Files\\Saint Bus Engine 2\\", path2 = "C:\\Program Files (x86)\\Saint Bus Engine 2\\";
    QString exe = "Saint Bus Engine 2.exe", cmd, resut;
    QProcess pros;

    cmd = "tasklist -fi \"imagename eq " + exe + "\"";
    pros.start(cmd);
    pros.waitForFinished();
    resut = pros.readAllStandardOutput();
    if(!resut.contains(exe)) {
        if(executeFile(path1 + exe) == false) {
            if(executeFile(path2 + exe) == false)
                return false;
        }
    }
    return true;
#else
    return false;
#endif
}

bool Project::checkiEngine()
{
    QSettings settings;
    QString path = settings.value("InstallPath", QDir::currentPath().replace("/", "\\")).toString() + "\\";
    QString exe, cmd, resut;
    QProcess pros;

#ifdef Q_OS_WIN
    exe = "iEngine.exe";
    cmd = "tasklist -fi \"imagename eq " + exe + "\"";
#else
    exe = "/iengine";
    cmd = "ps aux";
#endif
    pros.start(cmd);
    pros.waitForFinished();
    resut = pros.readAllStandardOutput();
    if(!resut.contains(exe)) {
        if(executeFile(path + exe) == false) {
            return false;
        }
    }

    return true;
}

static bool isTaskExist(QString taskName)
{
    QString cmdStr, resStr;
    QProcess pros;

    cmdStr = "tasklist -fi \"imagename eq " + taskName + "\"";
    pros.start(cmdStr);
    pros.waitForFinished();
    resStr = pros.readAllStandardOutput();
    if (resStr.contains(taskName)) {
        return true;
    }

    return false;
}

bool Project::openBusEngine()
{
    if (isTaskExist(ICITS_ENGINE_NAME)) {
        return true;
    }

    // not already exist, try to execute
    QSettings settings;
    QString path = settings.value("InstallPath", QDir::currentPath().replace("/", "\\")).toString() + "\\";
    if (executeFile(path + ICITS_ENGINE_NAME) == true) {
        return true;
    }

    QString path1 = "C:\\Program Files\\busInsight\\";
    QString path2 = "C:\\Program Files (x86)\\busInsight\\";
    if (executeFile(path1 + ICITS_ENGINE_NAME) ||
            executeFile(path2 + ICITS_ENGINE_NAME)) {
        return true;
    }

    return false;
}

void Project::getAllDevice(int mode)
{
//    if(current == NULL)
//        initHAL(mode);

    //emit sigRefreshDevice();
}

void Project::sendMsgRaw(const QByteArray &raw)
{
//    emit sigSendRawData(raw);
}
