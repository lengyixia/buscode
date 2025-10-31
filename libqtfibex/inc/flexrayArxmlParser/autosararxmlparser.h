#ifndef AUTOSARARXMLPARSER_H
#define AUTOSARARXMLPARSER_H

#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <QString>
#include <QMap>
#include <memory>
#include <QtMath>

struct AutosarSwBaseType;
struct AutosarUnit;
struct AutosarCompuScale;
struct AutosarCompuMethod;
struct AutosarSystemSignal;
struct AutosarIsignal;
struct AutosarSigToPduMapping;
struct AutosarISigIPduInfo;
struct AutosarPDUInfo;
struct AutosarFlexrayFrame;
struct AutosarPduToFrameMapping;
struct AutosarIsignalGroup;
struct AutosarFlexrayCommunicationConnector;
struct FrameInfo;
struct AutosarFlexrayEcu;

typedef std::shared_ptr<AutosarSwBaseType> AutosarSwBaseTypePtr;
typedef std::shared_ptr<AutosarUnit> AutosarUnitPtr;
typedef std::shared_ptr<AutosarCompuScale> AutosarCompuScalePtr;
typedef std::shared_ptr<AutosarCompuMethod> AutosarCompuMethodPtr;
typedef std::shared_ptr<AutosarSystemSignal> AutosarSystemSignalPtr;
typedef std::shared_ptr<AutosarIsignal> AutosarIsignalPtr;
typedef std::shared_ptr<AutosarSigToPduMapping> AutosarSigToPduMappingPtr;
typedef std::shared_ptr<AutosarISigIPduInfo> AutosarISigIPduInfoPtr;
typedef std::shared_ptr<AutosarPDUInfo> AutosarPDUInfoPtr;
typedef std::shared_ptr<AutosarFlexrayFrame> AutosarFlexrayFramePtr;
typedef std::shared_ptr<AutosarPduToFrameMapping> AutosarPduToFrameMappingPtr;
typedef std::shared_ptr<AutosarIsignalGroup> AutosarIsignalGroupPtr;
typedef std::shared_ptr<AutosarFlexrayCommunicationConnector> AutosarFlexrayCommunicationConnectorPtr;
typedef std::shared_ptr<FrameInfo> FrameInfoPtr;
typedef std::shared_ptr<AutosarFlexrayEcu> AutosarFlexrayEcuPtr;

struct AutosarSwBaseType
{
    QString shortname;
    QString category;
    QString basetypeEncoding;
    uint8_t basetypeSize;
};

struct AutosarUnit
{
    QString shortname;
    QString displayname;
};

struct AutosarCompuScale
{
    QString compuConst;
    int64_t lowerlimit;
    int64_t upperlimit;
    std::vector<double> numberList;
    std::vector<double> denominatorList;
};

struct AutosarCompuMethod
{
    QString shortname;
    QString category;
    QString unit;
    std::vector<AutosarCompuScalePtr> compuscaleVec;
    QString getTextTable(int64_t key)
    {
        for(auto &compuscale:compuscaleVec)
        {
            if(key>=compuscale->lowerlimit&&key<=compuscale->upperlimit)
            {
                return compuscale->compuConst;
            }
        }
        return "";
    }
    bool getPhysicalValue(int64_t codeValue,double &phyValue)
    {
        // 计算分子多项式值
        double numerator=0.0;
        if(compuscaleVec.size()==0)
            return false;
        for(size_t i=0;i<compuscaleVec[0]->numberList.size();++i)
        {
            numerator+=compuscaleVec[0]->numberList[i]*pow(codeValue,i);
        }
        // 计算分母多项式值
        double denominator=0.0;
        for(size_t i=0;i<compuscaleVec[0]->denominatorList.size();++i)
        {
            denominator+=compuscaleVec[0]->denominatorList[i]*pow(codeValue,i);
        }
        if(denominator==0)
            return false;
        phyValue=numerator/denominator;
        return true;
    }
};

struct AutosarSystemSignal
{
    QString category;
    bool dyanmicLength;
};

struct AutosarIsignal
{
    QString shortname;
    QString dataTypePolicy;
    double initValue;
    uint length;
    AutosarSwBaseTypePtr baseType;
    AutosarCompuMethodPtr compuMethod;
    AutosarSystemSignalPtr systemSignal;
};

struct AutosarISigIPduInfo
{
    QString shortname;
    uint length;
    bool nmvoteinformation;
    float timeOffset; //s
    float timeCycle; //S
    QList<AutosarSigToPduMapping> signalToPduMappings;
    uint unusedBitPattern;
};

struct AutosarSigToPduMapping
{
    AutosarIsignalPtr iSignal;
    AutosarIsignalGroupPtr iSignalGroup;
    QString byteOrder;
    uint startPosition;
    QString transferProperty;
    uint ubBitPosition;
};

struct AutosarPDUInfo
{
    QString shortname;
    uint bitlen;
};

struct AutosarFlexrayFrame
{
    QString shortname;
    uint framelength;
    QList<AutosarPduToFrameMappingPtr> pduToFrameMapping;
};

struct AutosarPduToFrameMapping
{
    QString shortname;
    QString packingByteOrder;
    uint startPosition;
    AutosarISigIPduInfoPtr isigIPduMapping;
    AutosarPDUInfoPtr pduInfoMapping;
};

struct AutosarIsignalGroup
{
    QString shortname;
    QList<AutosarIsignalPtr> signalList;
    // systemgroup感觉没什么用没有进行定义
};



struct AutosarFlexrayCommunicationConnector
{
    QString shortname;
    QMap<QString,bool> m_framePortMap; // 映射frameport与direction
};

struct FrameInfo
{
    uint baseCycle;
    QString cycleRepetition;
    uint slotid;
    AutosarFlexrayFramePtr framePtr;
};

struct AutosarFlexrayEcu
{
    QList<FrameInfoPtr> txFrames;
    QList<FrameInfoPtr> rxFrames;
};

class AutosarArxmlParser
{
public:
    AutosarArxmlParser();
    bool initParser(const QString &filePath);
private:
    xmlDoc *p_arxmlDocPtr=nullptr;
    xmlXPathContextPtr p_curXpathPtr=nullptr;
    QMap<QString,AutosarSwBaseTypePtr> m_basetypeMap;
    QMap<QString,AutosarCompuMethodPtr> m_compuMethodMap;
    QMap<QString,AutosarUnitPtr> m_unitMap;
    QMap<QString,AutosarSystemSignalPtr> m_systemMap;
    QMap<QString,AutosarIsignalPtr> m_isignalMap;
    QMap<QString,AutosarISigIPduInfoPtr> m_iSigIPduInfoMap;
    QMap<QString,AutosarPDUInfoPtr> m_pduInfoMap;
    QMap<QString,AutosarFlexrayFramePtr> m_frameMap;
    QMap<QString,AutosarIsignalGroupPtr> m_iSigGroupMap;
    QMap<QString,AutosarFlexrayCommunicationConnectorPtr> m_flexrayCommunicationMap;
    QMap<QString,AutosarFlexrayEcuPtr> m_flexrayEcuMap;


    bool parseFileXMLNNode(QString &xmln,xmlNodePtr rootNodePtr);
    bool parseDataTypesNode();
    bool parseUnitNode();
    bool parseCompuMethodsNode();
    bool parseSystemSignalsNode();
    bool parseISignal();
    bool parseISignalGroupsNode();
    bool parseIsignalIPduNode();
    bool parsePduNode();
    bool parseFlexrayFrameNode();
    bool parseFlexrayCommunicationConnector();
    bool parseFlexrayCluster();
    bool fillTextTableCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec);
    bool fillLinearCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec);
    bool fillScaleLinearAndTextTable(std::vector<AutosarCompuScalePtr> &compuscaleVec);
    QString getXmlElementText(const QString& path,xmlXPathContextPtr ptr);
    QString getXmlElementText(const QString& path,xmlXPathObjectPtr ptr);
    QString getXmlElementTagText(const QString& path,const QString &target,xmlXPathContextPtr ptr);
};

#endif // AUTOSARARXMLPARSER_H
