#include "debusvbfdownloaderlib.h"

#include "debusvbfparser.h"
#include "vbfdownloadermanager.h"

int vbfDownloadLibInit()
{
    pVbfDownLoaderManager = std::make_shared<VbfDownLoaderManager>();
    return VbfDownloadLib::SUCCESS;
}

int openVbfFile(const char *filePath, VbfDownloadLib::VBFFILEHANDLE *handle)
{
    return pVbfDownLoaderManager->loadVbfFile(filePath, handle);
}

int closeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle)
{
    return pVbfDownLoaderManager->removeVbfFile(handle);
}

int moveVbfFileUp(VbfDownloadLib::VBFFILEHANDLE handle)
{

}
