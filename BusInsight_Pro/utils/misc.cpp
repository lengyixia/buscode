#include "misc.h"

namespace appsk {
namespace utils {

quint64 byteArray2Ux(const QByteArray &ba, int len)
{
    quint64 v = 0;
    for (quint8 j = 0; j < len; j++) {
        v += ((ba.at(j)&0xFFULL)<<((len-j-1)*8));
    }
    return v;
}

QByteArray ux2ByteArray(quint64 v, int len)
{
    QByteArray ba(len, 0);
    for (quint8 j = 0; j < len; j++) {
        ba[j] = (v >> ((len-j-1)*8))&0xFF;
    }
    return ba;
}

double byteArray2Double(const QByteArray &ba)
{
    quint64 v = byteArray2Ux(ba, sizeof(quint64));
    return *reinterpret_cast<double *>(&v);
}

QByteArray double2ByteArray(double b)
{
    quint64 v = *reinterpret_cast<quint64 *>(&b);
    return ux2ByteArray(v, sizeof(v));
}

QByteArray hexString2ByteArray(const QString &s)
{
    QString tmpStr = s;
    tmpStr.simplified().remove(' ');
    return QByteArray::fromHex(s.toLatin1());
}

quint64 bcd2Dec(const QByteArray &bcd)
{
    uint64_t dec = 0;

    for(int i = 0; i < bcd.count(); i++) {
        dec *= 10;
        dec += (bcd.at(i) >> 4) & 0x0F;
        dec *= 10;
        dec += bcd.at(i) & 0x0F;
    }

    return dec;
}

QByteArray dec2Bcd(quint64 dec)
{
    int tmp;
    QByteArray ba;

    while(dec > 0) {
        tmp = dec % 100;
        char c = ((tmp / 10) << 4) + ((tmp % 10) & 0x0F);
        ba.append(c);
        dec /= 100;
    }

    QByteArray reverse;
    reverse.reserve(ba.size());
    for(int i = ba.size()-1; i >= 0; --i)
        reverse.append(ba.at(i));
    return reverse;
}

int copyPyDependentFilesToDir(const QString &pyFileName, const QString &destDir)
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

        if (uppestDependent == "BusSimulyzerPyLib") {
            continue;
        }

        QString absUppestDependent = QFileInfo(pyFileName).absolutePath() + "/" + uppestDependent;

        if (QFileInfo(absUppestDependent).isDir()) {
            copyDir(absUppestDependent, destDir + "/" + uppestDependent);
        } else {
            if (QFileInfo::exists(absUppestDependent + ".sapy")) {
                copyFileToDir(absUppestDependent + ".sapy", destDir);
                copyPyDependentFilesToDir(absUppestDependent + ".sapy", destDir);
            } else if (QFileInfo::exists(absUppestDependent + ".py")) {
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

bool getSameFileInDiffDir(const QString &fileName, const QString &destDirPath, QString &newFilePath)
{
    if (QFileInfo::exists(destDirPath + "/" + fileName)) {
        newFilePath = destDirPath + "/" + fileName;
        return true;
    } else {
        return false;
    }
}

int convertSapyDependentFilesToLogPath(const QString &sapyFileName, const QString &destPath)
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

        if (uppestDependent == "BusSimulyzerPyLib") {
            continue;
        }

        QString absUppestDependent = QFileInfo(sapyFileName).absolutePath() + "/" + uppestDependent;
        if (QFileInfo(absUppestDependent).isDir()) {
            QString destination = destPath + "/" + uppestDependent;
            copyDir(absUppestDependent, destination);
        } else {
            if (QFileInfo::exists(absUppestDependent + ".sapy")) {
                convertSapyToPy(absUppestDependent + ".sapy", destPath);
                convertSapyDependentFilesToLogPath(absUppestDependent + ".sapy", destPath);
            } else if (QFileInfo::exists(absUppestDependent + ".py")) {
                copyFileToDir(absUppestDependent + ".py", destPath);
                convertSapyDependentFilesToLogPath(absUppestDependent + ".py", destPath);
            } else {
                continue;
            }
        }
    }

    return 0;
}

QString convertSapyToPy(const QString &sapyPath, const QString &destDir)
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

bool isInString(QString line, char flag)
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

bool copyDir(const QString &source, const QString &destination, bool override)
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

bool copyFileToDir(const QString &sourceFilePath, const QString &dirPath)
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

}
}
