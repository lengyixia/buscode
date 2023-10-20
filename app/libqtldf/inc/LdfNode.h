#ifndef LDFNODE_H
#define LDFNODE_H

#include "vector_ldf_export.h"
#include "platform.h"
#include "LdfTypes.h"

namespace ASAM {
namespace LDF {

class VECTOR_LDF_EXPORT LdfNode
{
public:
    LdfNode(QString name, LdfNodeType nodeType);
    QString name() const { return m_name; }

private:
    QString m_name;
    LdfNodeType m_nodeType;

};

class VECTOR_LDF_EXPORT LdfMasterNode : public LdfNode
{
public:
    LdfMasterNode(QString name, double timeBase, double jitter);

private:
    double m_timeBase;
    double m_jitter;
};

class VECTOR_LDF_EXPORT LdfSlaveNode : public LdfNode
{
public:
    LdfSlaveNode(QString name);

private:
    QString m_linProtocol;
    qint32 m_configuredNAD;
};

}
}
#endif // LDFNODE_H
