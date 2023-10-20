#ifndef ARXMLPARSER_H
#define ARXMLPARSER_H
#include <QObject>
#include "platform.h"
#include "vector_dbc_export.h"
#include "Network.h"
#include "Status.h"
#include "DbcHandle.h"
#include <QDomElement>
#define SIG_MAPS_SIZE 6
namespace Vector{
namespace DBC{
class VECTOR_DBC_EXPORT ArxmlParser
{
public:
    ArxmlParser(Network *pNetwork);

    QMultiMap<QString,QString> sigMaps;
    QMultiMap<QString,QString> messageMaps;
    QMultiMap<QString,QString> nodeMaps;

    Status loadArxml(const QString &fileName);
    void readTopology(QDomElement &packgeDom);
    void readCommunication(QDomElement &packgeDom);
    void readDataTypes(QDomElement &packgeDom);
    QDomElement getFirstChild(QDomElement &ele,QString &tagName);
    template <typename T>
    bool readAttributeTemplate(T& a,QString attriName,AttributeValueType valueType,QString value);
    void readxmlAttriDefinition(QString objectType,QString attriName,QString valueType,QStringList valueList);
private:
    Network *m_pNetwork;
    QMap<QString,Pdu> m_pdus;

};

}
}


#endif // ARXMLPARSER_H
