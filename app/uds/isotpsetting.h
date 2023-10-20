#ifndef ISOTPSETTING_H
#define ISOTPSETTING_H
#include "iproject.h"
#include <QObject>

class ISOTPSetting : public QObject
{
    Q_OBJECT
public:
    explicit ISOTPSetting(IProject *p, QObject *parent = nullptr);

    void configureISOTPSetting();
    void configureReceiveData(int chn);
    void configureTransmitData(int chn);
    void receiveMessageConfiguration(int chn);
    void flowControlMessageConfiguration(int chn);
    void getISOTPSettings();
    void writeToDevice();

signals:

public slots:

public:
    //Tx:
    quint32 TxRequestId;
    bool TxPadWith00;
    bool TxIncludeExtendedID;
    bool TxOverridSTmin;
    quint8 TxStminValue;  //YY
    quint32 TxRevFlowCtrlCanId;
    quint8 TxRevFlowCtrlExtendedID;
    bool TxDisISOTPFrameOnly;

    //Rx:
    quint32 RxRevID;
    quint8 RxRevExtendedID;
    bool RxRevExtendedIDIncluded;
    quint32 RxRevIDMask;
    quint8 RxRevExtendedIDMask;
    bool RxRevExtendedIDMaskIncluded;
    bool RxRevSendFlwCtrlFrmFF;
    bool RxRevDisOnlyISOTPFrame;
    //flow control
    quint32 RxFlwCtrlCanId;
    quint8 RxFlwCtrlExtendedId;
    bool RxFlwCtrlExtendedIdIncluded;
    bool RxFlwCtrlPadWith00;
    bool RxFlwCtrlFlowStatus;
    quint8 RxFlwCtrlBlockSize;
    quint8 RxFlwCtrlSTmin;

    quint8 m_currentChannel;
    IProject *pro;
};

#endif // ISOTPSETTING_H
