#ifndef COMUTILS_H
#define COMUTILS_H

#include "qxnetlib_global.h"
#include "ecutypes.h"

#include <QObject>

XNL_BEGIN_NAMESPACE

class XNLSHARED_EXPORT ComUtils
{
public:
    ComUtils();

    static void Com_WriteRteSignal(const quint16 rteSignalId,
                                   double value,
                                   void *pduBuffer,
                                   bool isUpdate);
    static void Com_WriteRteSignal(const QString &name,
                                   double value,
                                   void *pduBuffer,
                                   bool isUpdate);
    static double Com_ReadSignalDataFromPdu (const quint8 *comIPduDataPtr,
                                             Com_BitPositionType bitPosition,
                                             quint16 bitSize,
                                             ComEndianess_type endian,
                                             Com_SignalType signalType);
    static const Com_ConfigType &getComConfig();
    static const Com_Arc_Config_type &getCom_Arc_Config();
    static double Com_GetSignalInitValue(quint16 rteSignalId);

};

XNL_END_NAMESPACE

#define XNL_ComConfig   XNL_NAMESPACE::ComUtils::getComConfig()
#define XNL_Com_Arc_Config XNL_NAMESPACE::ComUtils::getCom_Arc_Config()

#define XNL_RTE_GET_Signal(RteSignalId) \
    XNL_ComConfig.RteComSignalIdMap[RteSignalId].ComIsGroupSignal \
    ? reinterpret_cast<const ComSignalBase_type *>(&XNL_ComConfig.ComGroupSignal[XNL_ComConfig.RteComSignalIdMap[RteSignalId].ComHandleId]) \
    : reinterpret_cast<const ComSignalBase_type *>(&XNL_ComConfig.ComSignal[XNL_ComConfig.RteComSignalIdMap[RteSignalId].ComHandleId])

#define XNL_GET_Signal(SignalId) \
    (&XNL_ComConfig.ComSignal[SignalId])

#define XNL_GET_FrFrame(FrFrameId) \
    (&XNL_ComConfig.ComFrFrame[FrFrameId])

#define XNL_GET_GroupSignal(GroupSignalId) \
    (&XNL_ComConfig.ComGroupSignal[GroupSignalId])

#define XNL_GET_RteComSignalMap(RteSignalId) \
    (&XNL_ComConfig.RteComSignalIdMap[RteSignalId])

#define XNL_GET_ArcSignal(SignalId) \
    (&XNL_Com_Arc_Config.ComSignal[SignalId])


#endif // COMUTILS_H
