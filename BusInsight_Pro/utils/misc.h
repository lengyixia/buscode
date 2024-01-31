#pragma once
#include <Qt>
#include <QByteArray>
#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QDir>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

namespace appsk {
namespace utils {

quint64 byteArray2Ux(const QByteArray &ba, int len);
QByteArray ux2ByteArray(quint64 v, int len);
double byteArray2Double(const QByteArray &ba);
QByteArray double2ByteArray(double b);
QByteArray hexString2ByteArray(const QString &s);
quint64 bcd2Dec(const QByteArray &bcd);
QByteArray dec2Bcd(quint64 dec);
static const QString execPyDir = QDir::homePath() + "/AppData/Local/SapaProject/python";

static bool copyFileToDir(const QString &sourceFilePath, const QString &dirPath)
{
    QFileInfo fileInfo(sourceFilePath);
    if (!fileInfo.exists()) {
        return false;
    }

    QDir dir(dirPath);
    if (!dir.exists()) {
        return false;
    }

    QString fileName = dirPath + "/" + fileInfo.fileName();
    qInfo() << "fileName: " << fileName;
    QString destPath = dirPath + "/" + fileInfo.fileName();
    QFile destFile(destPath);
    if (destFile.exists()) {
        destFile.close();
        destFile.remove();
    }
    if (!QFile::copy(sourceFilePath, destPath)) {
        return false;
    }

    return true;
}

static bool copyDir(const QString &source,const QString &destination, bool override = true)
{
    QDir directory(source);
    if (!directory.exists())
    {
        return false;
    }

    QDir dstDir(destination);
    dstDir.mkpath(destination);

    QString srcPath = QDir::toNativeSeparators(source);
    if (!srcPath.endsWith(QDir::separator()))
        srcPath += QDir::separator();
    QString dstPath = QDir::toNativeSeparators(destination);
    if (!dstPath.endsWith(QDir::separator()))
        dstPath += QDir::separator();


    bool error = false;
    QStringList fileNames = directory.entryList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden);
    for (QStringList::size_type i=0; i != fileNames.size(); ++i)
    {
        QString fileName = fileNames.at(i);
        QString srcFilePath = srcPath + fileName;
        QString dstFilePath = dstPath + fileName;
        QFileInfo fileInfo(srcFilePath);
        if (fileInfo.isFile() || fileInfo.isSymLink())
        {
            if (override)
            {
                QFile::setPermissions(dstFilePath, QFile::WriteOwner);
            }
            QFile::copy(srcFilePath, dstFilePath);
        }
        else if (fileInfo.isDir())
        {
            if (!copyDir(srcFilePath, dstFilePath, override))
            {
                error = true;
            }
        }
    }
    return !error;
}

static int copyPyDependentFilesToDir(const QString &pyFileName, const QString &destDir)
{
    QFile f(pyFileName);
    if (!f.exists()) {
        return -1;
    }

    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return -1;
    }

    QTextStream fStream(&f);

    QString line;
    QRegularExpression regex1;
    QRegularExpression regex2;
    QRegularExpressionMatch match;
    regex1.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex1.setPattern("^import +([\\w.]+)( +as +\\w+)?");
    regex2.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex2.setPattern("^from +([\\w.]+) +import [\\w*]+");
    while (fStream.readLineInto(&line)) {
        QString dependentObj = "";
        match = regex1.match(line);
        if (match.hasMatch()) {
            dependentObj = match.captured(1);
        }

        match = regex2.match(line);
        if (match.hasMatch()) {
            dependentObj = match.captured(1);
        }

        if (dependentObj.isEmpty()) {
            continue;
        }

        QString uppestDependent = dependentObj.split(".").at(0);

        if (uppestDependent == "SapaPyLib") {
            continue;
        }

        QString absUppestDependent = QFileInfo(pyFileName).absolutePath() + "/" + uppestDependent;

        if (QFileInfo(absUppestDependent).isDir()) {
            copyDir(absUppestDependent, destDir + "/" + uppestDependent);
        } else {
            if (QFileInfo(absUppestDependent + ".sapy").exists()) {
                copyFileToDir(absUppestDependent + ".sapy", destDir);
                copyPyDependentFilesToDir(absUppestDependent + ".sapy", destDir);
            } else if (QFileInfo(absUppestDependent + ".py").exists()) {
                copyFileToDir(absUppestDependent + ".py", destDir);
                copyPyDependentFilesToDir(absUppestDependent + ".py", destDir);
            } else {
                qInfo() << "change success";
                continue;
            }
        }
    }

    return 0;
}

static bool getSameFileInDiffDir(const QString &fileName, const QString &destDirPath, QString &newFilePath)
{
    if (QFileInfo(destDirPath + "/" + fileName).exists()) {
        newFilePath = destDirPath + "/" + fileName;
        return true;
    } else {
        return false;
    }
}

static bool isInString(QString line, char flag)
{
    int count = 0;
    int index = line.indexOf(flag);
    for(int i = 0; i < index; i++) {
        if (line[i] == '"' || line[i] == '\'') {
            count++;
        }
    }
    if (count % 2 == 0)
        return false;
    else return true;
}

static QString convertSapyToPy(const QString& sapyPath, const QString& destDir)
{
    QFile sapyFile(sapyPath);
    if (!sapyFile.open(QIODevice::ReadOnly))
        return "";
    QStringList list = sapyPath.split('/');
    QString pyName = list[list.size() - 1].replace(".sapy", ".py");
    QString destPath;
    destPath = destDir +'/'+ pyName;
    QFile pyFile(destPath);
    if (!pyFile.open(QIODevice::Append | QIODevice::WriteOnly | QIODevice::Truncate))
        return "";
    while(!sapyFile.atEnd()) {
       QString line = sapyFile.readLine();
       if (line.simplified().startsWith('#')) {
           pyFile.write(line.toUtf8());
           continue;
       }
       if (line.contains("$") && !isInString(line, '$')) {
           QString databaseText = line.mid(line.indexOf("$"), line.indexOf(QRegExp("[,)]"), line.indexOf("$")) - line.indexOf("$"));
           line.replace(databaseText, "\"" + databaseText + "\"");
       }
       pyFile.write(line.toUtf8());
    }
    sapyFile.close();
    pyFile.close();
    return destPath;
}

static int convertSapyDependentFilesToLogPath(const QString &sapyFileName, const QString &destPath = execPyDir)
{
    QFile f(sapyFileName);
    if (!f.exists()) {
        return -1;
    }

    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return -1;
    }

    QTextStream fStream(&f);

    QString line;
    QRegularExpression regex1;
    QRegularExpression regex2;
    QRegularExpressionMatch match;
    regex1.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex1.setPattern("^import +([\\w.]+)( +as +\\w+)?");
    regex2.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex2.setPattern("^from +([\\w.]+) +import [\\w*]+");
    while (fStream.readLineInto(&line)) {
        QString dependentObj = "";
        match = regex1.match(line);
        if (match.hasMatch()) {
            dependentObj = match.captured(1);
        }

        match = regex2.match(line);
        if (match.hasMatch()) {
            dependentObj = match.captured(1);
        }

        if (dependentObj.isEmpty()) {
            continue;
        }

        QString uppestDependent = dependentObj.split(".").at(0);

        if (uppestDependent == "SapaPyLib") {
            continue;
        }

        QString absUppestDependent = QFileInfo(sapyFileName).absolutePath() + "/" + uppestDependent;
        if (QFileInfo(absUppestDependent).isDir()) {
            QString destination = destPath + "/" + uppestDependent;
            copyDir(absUppestDependent, destination);
        } else {
            if (QFileInfo(absUppestDependent + ".sapy").exists()) {
                convertSapyToPy(absUppestDependent + ".sapy", destPath);
                convertSapyDependentFilesToLogPath(absUppestDependent + ".sapy", destPath);
            } else if (QFileInfo(absUppestDependent + ".py").exists()) {
                copyFileToDir(absUppestDependent + ".py", destPath);
                convertSapyDependentFilesToLogPath(absUppestDependent + ".py", destPath);
            } else {
                continue;
            }
        }
    }

    return 0;
}

#if 0
                static bool decimalMode;

                static uint64_t parseStringToNum(QByteArray input)
                {
                        uint64_t temp = 0;

                        input = input.toUpper();
                        if (input.startsWith("0X") || input.startsWith("X")) //hex number
                        {
                                if (input.length() < 3) temp = 0;
                                else temp = input.right(input.size() - 2).toLongLong(NULL, 16);
                        }
                        else if (input.startsWith("B")) //binary number
                        {
                                input = input.right(input.size() - 1); //remove the B
                                for (int i = 0; i < input.length(); i++)
                                {
                                        if (input[i] == '1') temp += (uint64_t)1 << (input.length() - i - 1);
                                }
                        }
                        else //decimal number
                        {
                                temp = input.toLongLong();
                        }

                        return temp;
                }

                static uint64_t parseStringToNum(QString input)
                {
                        return parseStringToNum(input.toUtf8());
                }

                // either with "0x" prepend or not return the right value
                static uint64_t parseHexStringToNum(const QString &input)
                {
                        return input.toLongLong(NULL, 16);
                }

                static uint64_t parseHexStringToNum(const QVariant &input)
                {
                        return input.toString().toLongLong(NULL, 16);
                }

                static long getTimeMS()
                {
                        QDateTime stamp = QDateTime::currentDateTime();
                        return (long)(((stamp.time().hour() * 3600) + (stamp.time().minute() * 60) + (stamp.time().second()) * 1000) + stamp.time().msec());
                }

                //prints hex numbers in uppercase with 0's filling out the number depending
                //on the size needed. Promotes hex numbers to either 2, 4, or 8 digits
                static QString formatHexNum(uint64_t input)
                {
                        if (input < 256)
                                return "0x" + QString::number(input, 16).toUpper().rightJustified(2,'0');
                        if (input < 65536)
                                return "0x" + QString::number(input, 16).toUpper().rightJustified(4,'0');
                        if (input < 4294967296)
                                return "0x" + QString::number(input, 16).toUpper().rightJustified(8,'0');
                        return "0x" + QString::number(input, 16).toUpper().rightJustified(16,'0');
                }

                static QString formatHexNumber(uint64_t input)
                {
                        if (input < 256)
                                return QString::number(input, 16).toUpper().rightJustified(2,'0');
                        if (input < 65536)
                                return QString::number(input, 16).toUpper().rightJustified(4,'0');
                        if (input < 4294967296)
                                return QString::number(input, 16).toUpper().rightJustified(8,'0');
                        return QString::number(input, 16).toUpper().rightJustified(16,'0');
                }

                static QString formatByteArray(const QByteArray *pba)
                {
                        QString tempStr;

                        for (int i = 0; i < pba->count(); i++)
                        {
                                tempStr.append(formatHexNumber(pba->at(i)&0xFF));
                                if (i < pba->count()-1)
                                        tempStr.append(" ");
                        }
                        return tempStr;
                }

                static QString formatByteArrayML(const QByteArray *pba)
                {
                        QString tempStr;

                        for (int i = 0; i < pba->count(); i++)
                        {
                                tempStr.append(formatHexNumber(pba->at(i)&0xFF));
                                if (i < pba->count()-1)
                                {
                                        if ((i+1) % 16 == 0) tempStr.append("\n");
                                        else tempStr.append(" ");
                                }
                        }
                        return tempStr;
                }

                //uses decimalMode to see if it should show value as decimal or hex
                static QString formatNumber(uint64_t value)
                {
                        if (decimalMode)
                        {
                                return QString::number(value, 10);
                        }
                        else return formatHexNum(value);
                }

                static QString formatByteAsBinary(uint8_t value)
                {
                        QString output;
                        for (int b = 7; b >= 0; b--)
                        {
                                if (value & (1 << b)) output += "1";
                                else output += "0";
                        }
                        return output;
                }

        static QString getDateTimeFormat1()
        {
            QDateTime time = QDateTime::currentDateTime();
            QString date = QLocale( QLocale::C ).toString(time, "yyyyMMddhhmmss");
            
            return date;
        }

                static int isDigitStr(QString src)
                {
                        QByteArray ba = src.toLatin1();
                        const char *s = ba.data();

                        while(*s && *s>='0' && *s<='9') s++;

                        return ((*s) ? -1 : 0);
                }



#endif

/// @date: 2024.01.31 change by whm
/// @brief:如果没有注释下面的代码，使用qt语言家会卡死
//#ifdef QDOUBLEVALIDATOR_FIX

//#include <QDoubleValidator>
//class MyDoubleValidator : public QDoubleValidator
//{
//public:
//    MyDoubleValidator(double bottom, double top, int decimals, QObject *parent = 0)
//        :QDoubleValidator( bottom, top, decimals, parent) {};
//    QValidator::State validate(QString &input, int &pos) const
//    {
//        /*
//         * Original Qt Documentation:
//         * ---------
//         * QDoubleValidator::validate()
//         * Returns Intermediate if input contains a double that is
//         * outside the range or is in the wrong format; e.g. with too many
//         * digits after the decimal point or is empty.
//         * ---------
//         * Problem: Not what the user expects.
//         * Example: Range 0.0-10.0 with 1 digit (QDoubleValidator( 0, 10, 1, parent ) ):
//         * QDoubleValidator::validate() reports intermediate for "10.3".
//         * However we expect invalid instead and QLineEdit to decline input.
//         * Fix this by overloading the validate() operator.
//         */
//        const QValidator::State origState = QDoubleValidator::validate( input, pos );
//        if( ( origState == QValidator::Intermediate ) && ( input.toDouble() > top() ) )
//        {
//            return QValidator::Invalid;
//        }
//        else
//        {
//            return origState;
//        }
//    }
//};
//#endif

} // namespace utils

} // namespace appsk
