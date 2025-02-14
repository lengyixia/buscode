#include "../inc/FXFibex.h"
#include "../inc/LogDb.h"

#include <QDomElement>
#include <QDebug>
#include <QFile>
#include <qregularexpression.h>

namespace ASAM {
namespace FIBEX {

QMap<QString,PMap> FXFibex::externalDataMap;

FXFibex::FXFibex()
{
}

FXFibex::~FXFibex()
{
    if (m_elements) delete m_elements;
    if (m_processingInformation) delete m_processingInformation;
    if (m_requirements) delete m_requirements;
}

bool FXFibex::load(const QDomElement &element, const QString &path)
{
    bool ret = true;
    readExternalData(path);
    QDomNode child = element.firstChild();
    while (!child.isNull()) {
        const QDomElement &childElement = child.toElement();
#ifndef F_NO_DEBUG
        QLOG_TRACE() << "FXFibex::load" << childElement.tagName();
#endif
        if (childElement.tagName() == "fx:PROCESSING-INFORMATION") {
            if (!m_processingInformation) {
                m_processingInformation = new FXProcessingInformation(this);
                m_processingInformation->load(childElement);
            }
        } else if (childElement.tagName() == "fx:ELEMENTS") {
            if (!m_elements) {
                m_elements = new FXElements(this);
                m_elements->load(child.toElement());
            }
        } else if (childElement.tagName() == "fx:PROJECT") {

        } else if (childElement.tagName() == "fx:PROTOCOLS") {

        } else if (childElement.tagName() == "fx:REQUIREMENTS") {
            if (!m_requirements) {
                m_requirements = new FXRequirements(this);
                m_requirements->load(child.toElement());
            }
        }

        child = child.nextSibling();
    }

    return ret;
}

void FXFibex::readExternalData(const QString &path)
{
    if(path.isEmpty())
    {
        QLOG_DEBUG()<<"external file path:"<<"empty";
        return;
    }

    QFile file(path);
    if(!file.open(QIODevice::ReadOnly))
    {
        QLOG_DEBUG()<<"open err:"<<path;
        return;
    }
    QDomDocument document;
#if (QT_VERSION >= QT_VERSION_CHECK(6,0,0))
    auto ret=document.setContent(&file);
    if(!bool(ret))
    {
        QLOG_DEBUG()<<"open external file fail!";
        return;
    }

#else
    bool ret= document.setContent(&file);
    if(!ret)
    {
        QLOG_DEBUG()<<"open external file fail!";
        return;
    }
#endif



    QDomElement element=document.documentElement();
    QDomNodeList list=element.childNodes();
    for(int i=0;i<list.size();i++)
    {
        QDomElement subelem=list.at(i).toElement();
        if(subelem.isNull())
            continue;
        QDomNodeList mlist=subelem.childNodes();
        if(mlist.isEmpty())
            continue;
        QString str=subelem.attribute("name");
        QRegularExpression exp;
        exp.setPattern("^\\d+_");
        str.remove(exp);
        PMap pmap;
        pmap.reset(new ValueMap);
        externalDataMap.insert(str,pmap);
        QDomElement ele=subelem.firstChildElement();
        while(!ele.isNull())
        {
            QString description=ele.attribute("description");
            QString value=ele.attribute("value");
            pmap->insert(description,value);
            ele=ele.nextSiblingElement();
        }

    }
    file.close();
}

}
}
