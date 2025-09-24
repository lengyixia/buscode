#include "FibexFile.h"
#include "Fibex.h"

#include <QRegularExpression>
#include <QFile>
#include <QFileInfo>
#include <QXmlStreamReader>
#include <QDomDocument>
#include <QDomElement>
#include "flexrayArxmlParser/autosararxmlparser.h"

//#define F_NO_DEBUG

namespace ASAM {
namespace FIBEX {

File::File():m_fibex(nullptr),m_fileName("")
{
}

File::~File()
{
    QMutexLocker lock(&fibexMutex);
    if(m_fibex){
        delete m_fibex;
        m_fibex=nullptr;
    }
}

Fibex *File::fibex() {
    return m_fibex;
}
QString File::filename() {
    return m_fileName;
}

bool File::load(const QString &fileName, const QString &externalPath)
{
    bool ret = true;
    m_fileName="";
    if(fileName.isEmpty())
        return false;
    QFile inFile(fileName);
    std::shared_ptr<AutosarArxmlParser> parser=std::make_shared<AutosarArxmlParser>();
    parser->initParser(fileName);


#ifndef F_NO_DEBUG
    qDebug() << "Fibex File: " << fileName;
#endif

    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug()<<"open file fail:"<<fileName;
        return false;
    }

#ifndef F_NO_DEBUG
    qDebug() << "Starting fibex load";
#endif

    QDomDocument doc;
    QString errorStr;
    int errorLine;
    int errorColumn;

    if (!doc.setContent(&inFile, false, &errorStr, &errorLine, &errorColumn))
    {
        qDebug() << "Error: Parse error at line " << errorLine << ", "
                  << "column " << errorColumn << ": "
                  << qPrintable(errorStr);
		
        inFile.close();
        return false;
    }
    if(m_fibex)
        {
            delete m_fibex;
        }
    m_fibex=new Fibex();
    QDomElement root = doc.documentElement();

    qDebug() << root.tagName();
    qInfo()<<"externalPath:"<<externalPath;
    m_fibex->load(root,externalPath);

#ifndef F_NO_DEBUG
    qDebug() << "m_fibex load finish";
#endif
    inFile.close();
#ifndef F_NO_DEBUG
    qDebug() << "inFile closed";
#endif
    m_fileName = fileName;
    return ret;
}

}
}
