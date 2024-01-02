#include "LdfNode.h"

namespace ASAM {
namespace LDF {

LdfNode::LdfNode(QString name, LdfNodeType nodeType) :
    m_name(name),
    m_nodeType(nodeType)
{

}

LdfMasterNode::LdfMasterNode(QString name, double timeBase, double jitter) :
    LdfNode(name, LdfNodeType::eMasterNode),
    m_timeBase(timeBase),
    m_jitter(jitter)
{

}

LdfSlaveNode::LdfSlaveNode(QString name) :
    LdfNode(name, LdfNodeType::eSlaveNode),
    m_linProtocol(),
    m_configuredNAD()
{

}

}
}


