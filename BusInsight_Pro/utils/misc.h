#pragma once
#include <Qt>
#include <QByteArray>
#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QDir>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <globalconstants.h>

namespace appsk {
namespace utils {

quint64 byteArray2Ux(const QByteArray &ba, int len);
QByteArray ux2ByteArray(quint64 v, int len);
double byteArray2Double(const QByteArray &ba);
QByteArray double2ByteArray(double b);
QByteArray hexString2ByteArray(const QString &s);
quint64 bcd2Dec(const QByteArray &bcd);
QByteArray dec2Bcd(quint64 dec);


bool copyFileToDir(const QString &sourceFilePath, const QString &dirPath);

bool copyDir(const QString &source,const QString &destination, bool override = true);

int copyPyDependentFilesToDir(const QString &pyFileName, const QString &destDir);

bool getSameFileInDiffDir(const QString &fileName, const QString &destDirPath, QString &newFilePath);

bool isInString(QString line, char flag);

QString convertSapyToPy(const QString& sapyPath, const QString& destDir);

int convertSapyDependentFilesToLogPath(const QString &sapyFileName, const QString &destPath = Constants::execPyDir);


} // namespace utils

} // namespace appsk
