#ifndef DEBUSVBFPARSER_H
#define DEBUSVBFPARSER_H

#include "DebusVbfParser_global.h"
#include "VbfStruct.h"

using namespace std;

class DEBUSVBFPARSER_EXPORT DebusVbfParser
{
public:
    DebusVbfParser();
    int parseDownloadFile(const string &filePath, FileInfo *fileInfo);
private:

};

#endif // DEBUSVBFPARSER_H
