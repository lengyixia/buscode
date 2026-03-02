#ifndef AUTOSARARXMLLIB_H
#define AUTOSARARXMLLIB_H
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <unordered_map>

#include "data_structures.h"

class  AutosarArxmlLib
{
public:
    AutosarArxmlLib();
    ~AutosarArxmlLib();
    int parse(const std::string &filePath);

    // 用于测试的接口
    std::unordered_map<std::string,Autosar::SwBaseTypePtr> getSwDataBaseMap() { return m_swBaseMap; }
    std::unordered_map<std::string,Autosar::CompuMethodPtr> getCompuMethodMap() { return m_compuMethodMap; }

    // 正式使用的接口
    std::vector<Autosar::FramePtr> getCanFrame();
    std::vector<Autosar::CanFrameTriggeringPtr> getCanFrameTriggerings();
    std::vector<Autosar::CanClusterPtr> getCanCluster();
    std::vector<Autosar::LinClusterPtr> getLinCluster();
    std::vector<Autosar::FlexrayClusterPtr> getFlexrayCluster();
    std::vector<Autosar::EcuInstancePtr> getEcuInstance();

private:
    xmlDoc* p_doc=nullptr;
    xmlXPathContext* p_curXpathctx=nullptr;
    std::unordered_map<std::string,Autosar::SwBaseTypePtr> m_swBaseMap;
    std::unordered_map<std::string,Autosar::CompuMethodPtr> m_compuMethodMap;
    std::unordered_map<std::string,Autosar::SystemSignalPtr> m_systemSignalMap;
    std::unordered_map<std::string,Autosar::ISignalPtr> m_isignalMap;
    std::unordered_map<std::string,Autosar::ISignalIPduPtr> m_isignalIPduMap;
    std::unordered_map<std::string,Autosar::PDUPtr> m_pduMap;
    std::unordered_map<std::string,Autosar::FramePtr> m_canFrameMap;
    std::unordered_map<std::string,Autosar::FramePtr> m_flexrayFrameMap;
    std::unordered_map<std::string,Autosar::FramePtr> m_linFrameMap;
    std::unordered_map<std::string,Autosar::EcuInstancePtr> m_ecuMap;
    std::unordered_map<std::string,Autosar::FlexrayClusterPtr> m_flexrayClusterMap;
    std::unordered_map<std::string,Autosar::CanClusterPtr> m_canClusterMap;
    std::unordered_map<std::string,Autosar::LinClusterPtr> m_linClusterMap;
    std::unordered_map<std::string,Autosar::UnitPtr> m_unitMap;
    std::unordered_map<std::string,Autosar::ISignalGroupPtr> m_isignalGroupMap;
    std::unordered_map<std::string,Autosar::SignalToPduMappingPtr> m_signalToPduMappingMap;
    std::unordered_map<std::string,Autosar::FlexrayControllerPtr> m_flerxrayControllerMap;
    std::unordered_map<std::string,Autosar::DataConstrsPtr> m_dataConstrMap;
    std::set<std::string> m_set;

    int parseBaseTypes();
    int parseUnit();
    int parseCompuMethods();
    int parseSystemSignal();
    int parseDataConstr();
    int parseISignal();
    int parseISignalGroup();
    int parseISignalIPdu();
    int parsePdu();
    int parseCanFrame();
    int parseFlexrayFrame();
    int parseLinFrame();
    int parseEcuInstance();
    int parseFlexrayCluster();
    int parseCanCluster();
    int parseLinCluster();
    int parseE2e();

    std::string getXmlElementText(const std::string& path,xmlXPathContextPtr ptr);
    std::string getXmlElementText(const std::string& path,xmlXPathObjectPtr ptr);
    std::string getXmlElementTagText(const std::string& path,const std::string &target,xmlXPathContextPtr ptr);
    std::vector<double> getVValueContents(const std::string& path,xmlXPathContextPtr ptr);
};
#endif // AUTOSARARXMLLIB_H
