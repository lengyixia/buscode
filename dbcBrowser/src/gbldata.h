#ifndef GBLDATA_H
#define GBLDATA_H

#include <QString>
#include <QMap>
#include <QIcon>

#include <set>
#include <list>
#include <map>
#include <string>

#include "libqtdbc/inc/DBC.h"

#define DBC_ATTR_DBNAME "DBName"

#define ITEM_ICON_Network   QStringLiteral("itemNetwork")
#define ITEM_ICON_ECU       QStringLiteral("itemECU")
#define ITEM_ICON_Node      QStringLiteral("itemNode")
#define ITEM_ICON_ENV       QStringLiteral("itemENV")
#define ITEM_ICON_Message   QStringLiteral("itemMessage")
#define ITEM_ICON_Signal    QStringLiteral("itemSignal")
#define ITEM_ICON_Val       QStringLiteral("itemVal")

#define TYPE_TX_OBJECT              0
#define TYPE_RX_OBJECT              1

#define ROLE_DBC_MARK               Qt::UserRole + 1
#define ROLE_DBC_VALUE              Qt::UserRole + 2
//#define DBC_CATEGORY_MARK           DBC_ROLE_MARK
//#define DBC_OBJECT_MARK             Qt::UserRole + 2
//#define DBC_ITEM_MARK               Qt::UserRole + 3

#define MARK_CATEGORY_NETWORK       1
#define MARK_CATEGORY_ECU           2
#define MARK_CATEGORY_ENV           3
#define MARK_CATEGORY_NODE          4
#define MARK_CATEGORY_MESSAGE       5
#define MARK_CATEGORY_SIGNAL        6
#define MARK_CATEGORY_END           MARK_CATEGORY_SIGNAL

#define MARK_OBJECT_NETWORK         (MARK_CATEGORY_END+1)
#define MARK_OBJECT_ECU             (MARK_CATEGORY_END+2)
#define MARK_OBJECT_ENV             (MARK_CATEGORY_END+3)
#define MARK_OBJECT_NODE            (MARK_CATEGORY_END+4)
#define MARK_OBJECT_MESSAGE         (MARK_CATEGORY_END+5)
#define MARK_OBJECT_SIGNAL          (MARK_CATEGORY_END+6)
#define MARK_OBJECT_END             MARK_OBJECT_SIGNAL

#define MARK_ITEM_CAT_NETWORK_TXMESSAGE     (MARK_OBJECT_END+1)
#define MARK_ITEM_CAT_NETWORK_SIGNALS       (MARK_OBJECT_END+2)
#define MARK_ITEM_CAT_NETWORK_NODE          (MARK_OBJECT_END+3)
#define MARK_ITEM_CAT_ECU_ECU               (MARK_OBJECT_END+4)
#define MARK_ITEM_CAT_NODES_NODE            (MARK_OBJECT_END+5)
#define MARK_ITEM_CAT_NODES_TXMESSAGES      (MARK_OBJECT_END+6)
#define MARK_ITEM_CAT_NODES_RXMESSAGES      (MARK_OBJECT_END+7)
#define MARK_ITEM_CAT_NODES_TXMAPSIGS       (MARK_OBJECT_END+8)
#define MARK_ITEM_CAT_NODES_RXMAPSIGS       (MARK_OBJECT_END+9)
#define MARK_ITEM_CAT_NODES_TXMESSAGES_MSG  (MARK_OBJECT_END+10)
#define MARK_ITEM_CAT_NODES_RXMESSAGES_MSG  (MARK_OBJECT_END+11)
#define MARK_ITEM_CAT_NODES_TXMAPSIGS_SIG   (MARK_OBJECT_END+12)
#define MARK_ITEM_CAT_NODES_RXMAPSIGS_SIG   (MARK_OBJECT_END+13)
#define MARK_ITEM_CAT_MESSAGES_MSG          (MARK_OBJECT_END+14)
#define MARK_ITEM_CAT_MESSAGES_MSG_SIGNAL   (MARK_OBJECT_END+15)
#define MARK_ITEM_CAT_SIGNALS_SIG           (MARK_OBJECT_END+16)

class GblData
{
public:
    static QMap<QString, QIcon> m_publicIconMap;

    static void initVariables();
    static QString dbcGetDBName(const QString &fileName, Vector::DBC::Network *network);
    static int dbcGetNetworkAttributes(QMap<QString, Vector::DBC::Attribute *> &mapNA, Vector::DBC::Network *pNetwork);
    static int dbcGetNodeAttributes(QMap<QString, Vector::DBC::Attribute *> &mapNA, Vector::DBC::Network *pNetwork, Vector::DBC::Node *pNode);
    static int dbcGetMessageAttributes(QMap<QString, Vector::DBC::Attribute *> &mapNA, Vector::DBC::Network *pNetwork, Vector::DBC::Message *pMsg);
    static int dbcGetSignalAttributes(QMap<QString, Vector::DBC::Attribute *> &mapNA, Vector::DBC::Network *pNetwork, Vector::DBC::Signal *pSignal);
    static QString dbcGetStrAttributeValue(Vector::DBC::Attribute *attr,Vector::DBC::AttributeDefinition::ObjectType objectType,Vector::DBC::Network *network);
    static QStringList *dbcGetAttributeDefinitionEnum(Vector::DBC::AttributeDefinition::ObjectType objType, QString sName, Vector::DBC::Network *network);
    static void dbcGetAttributesDefault(QMap<QString, QString> &mapAttr, Vector::DBC::AttributeDefinition::ObjectType objectType, Vector::DBC::Network *network)   ;
    static void dbcGetAttributeDefinitions(std::set<std::string> &setAttrsName, Vector::DBC::AttributeDefinition::ObjectType objectType, Vector::DBC::Network *network);
    static QList<Vector::DBC::Message *> dbcGetTxMessages4Node(const QString nodeName, Vector::DBC::Network *network);
    static QList<Vector::DBC::Message *> dbcGetRxMessages4Node(const QString nodeName, Vector::DBC::Network *network);
    static QString dbcGetMessageSignalGroup(const QString sigName, const Vector::DBC::Message *message);
    static Vector::DBC::Signal *dbcGetTxSignal4Node(const QString nodeName, const QString sigName, Vector::DBC::Message **message, Vector::DBC::Network *network);
    static Vector::DBC::Signal *dbcGetRxSignal4Node(const QString nodeName, const QString sigName, Vector::DBC::Message **message, Vector::DBC::Network *network);
    static QString dbcDumpAttributeDefinitionByName(QString name, Vector::DBC::Network *network);
    static QString dbcAttributeDefinition2Str(const Vector::DBC::AttributeDefinition &ad);
    static QStringList dbcGetRxNodesByMessage(const Vector::DBC::Message *pMsg);

    GblData();
};

#endif // GBLDATA_H
