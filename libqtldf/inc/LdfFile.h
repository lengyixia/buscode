#ifndef LDFFILE_H
#define LDFFILE_H

#include "vector_ldf_export.h"
#include "platform.h"
#include "LdfNetwork.h"

namespace ASAM {
namespace LDF {

//表示一个LDF文件，用于加载和解析LDF文件中的内容
class VECTOR_LDF_EXPORT File
{
public:
    File();
    ~File();
    bool load(const QString &fileName);
    LdfNetwork* network() { return m_pNetwork; }
    QString fileName() { return m_fileName; }

private:
    // TODO(tang):need a return status to deal with error parse
    void parseLinProtocolVersion(QString &line);
    void parseLinLanguageVersion(QString &line);
    void parseBaudrate(QString &line);
    void parseNodes(QString &line);
    void parseSiganals(QString &line);
    void parseFrames(QString &line);
    void parseEventTriggeredFrames(QString &line);
    void parseNodeAttributes(QString &line);
    void parseScheduleTables(QString &line);
    void parseSignalGroups(QString &line);
    void parseSignalEncodingTypes(QString &line);
    void parseSignalRepresentation(QString &line);

    QString m_fileName;
    LdfNetwork *m_pNetwork = nullptr;

    QStack<QChar> m_filedStack; //stack used to adjust a definition field in ldf
};

}
}

#endif // LDFFILE_H
