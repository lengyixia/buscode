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




#ifdef XMSG_TEST
#include "xcanmessage.h"
void Project::handle_canMessageReceived(const QSharedPointer<XMessage> &msg)
{
    const QSharedPointer<XCanMessage> canMsg = msg.dynamicCast<XCanMessage>();
    qDebug() << canMsg->id();
}
#endif


void Project::sendMsgRaw(const QByteArray &raw)
{
//    emit sigSendRawData(raw);
}
