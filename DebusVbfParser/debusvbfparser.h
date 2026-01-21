#ifndef DEBUSVBFPARSER_H
#define DEBUSVBFPARSER_H

#include "DebusVbfParser_global.h"
#include "VbfStruct.h"

#include <map>
using namespace std;

class DEBUSVBFPARSER_EXPORT DebusVbfParser
{
public:
    DebusVbfParser();
    int parseVbfFile(const string &filePath, VBF *vbfInfo);
private:
    map<QString/*filePath*/, VBF*/*parse result*/> m_vbfParseResults;
};

#endif // DEBUSVBFPARSER_H
