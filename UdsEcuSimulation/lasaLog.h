#pragma once
#include<QDebug>
#include<QDateTime>
#include<QTime>
#define sabug qDebug()<<"[DBUG]["<<QDateTime::currentDateTime().toString(QObject::tr("yyyy.MM.dd HH:mm:ss"))<<__FILE__<<__func__<<__LINE__<<"]"
#define sainfo qInfo()<<"[INFO]["<<QDateTime::currentDateTime().toString(QObject::tr("yyyy.MM.dd HH:mm:ss"))<<__FILE__<<__func__<<__LINE__<<"]"
#define sawarn qWarning()<<"[WARN]["<<QDateTime::currentDateTime().toString(QObject::tr("yyyy.MM.dd HH:mm:ss"))<<__FILE__<<__func__<<__LINE__<<"]"
#define sacrit qCritical()<<"[CRIT]["<<QDateTime::currentDateTime().toString(QObject::tr("yyyy.MM.dd HH:mm:ss"))<<__FILE__<<__func__<<__LINE__<<"]"
#define safatal qFatal()<<"[FTAL]["<<QDateTime::currentDateTime().toString(QObject::tr("yyyy.MM.dd HH:mm:ss"))<<__FILE__<<__func__<<__LINE__<<"]"

void outputMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg);
