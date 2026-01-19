#ifndef DEBUSVBFPARSER_H
#define DEBUSVBFPARSER_H

#include "DebusVbfParser_global.h"
#include "VbfStruct.h"

#include <QMap>

class DEBUSVBFPARSER_EXPORT DebusVbfParser
{
public:
    DebusVbfParser();
    int parseVbfFile(const QString &filePath, VbfInfo &vbfInfo);
private:
    QMap<QString/*filePath*/, VbfInfo/*parse result*/> m_vbfParseResults;
};

#endif // DEBUSVBFPARSER_H
