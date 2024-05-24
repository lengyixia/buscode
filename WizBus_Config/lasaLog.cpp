#include<QReadWriteLock>
#include<QCoreApplication>
#include<QFile>
#include<QTextStream>

//设置日志格式
void outputMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(type);
    Q_UNUSED(context);
    //日志保存在软件所在路径
    static QReadWriteLock lock;
    QWriteLocker locker(&lock);
    QFile file(QCoreApplication::applicationDirPath() + "/WizBus_Config log.txt");
    file.open(QIODevice::WriteOnly | QIODevice::Append);
    QTextStream textStream(&file);
    textStream << msg << "\r\n";
    file.flush();
    file.close();
}
