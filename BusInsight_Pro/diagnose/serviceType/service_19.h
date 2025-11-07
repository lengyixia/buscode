#ifndef Service_2e_H
#define Service_2e_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_19;
}

class Service_19 : public ServiceBase
{
    Q_OBJECT

public:
    enum SUB_FUNCTION_TYPE {
        reportDTCReserved = 0x00,
        reportNumberOfDTCByStatusMask = 0X01,
        reportDTCByStatusMask = 0x02,

        reportDTCSnapshotIdentification = 0x03,
        reportDTCSnapshotRecordByDTCNumber = 0x04,

        reportDTCStoredDataByRecordNumber = 0x05,

        reportDTCExtDataRecordByDTCNumber = 0x06,

        reportNumberOfDTCBySeverityMaskRecord = 0x07,

        reportDTCBySeverityMaskRecord = 0x08,

        reportSeverityInformationOfDTC = 0x09,

        reportSupportedDTC = 0x0A,
        reportFirstTestFailedDTC = 0x0B,
        reportFirstConfirmedDTC = 0x0C,
        reportMostRecentTestFailedDTC = 0x0D,
        reportMostRecentConfirmedDTC = 0x0E,
        reportMirrorMemoryDTCByStatusMask = 0x0F,

        reportMirrorMemoryDTCExtDataRecordByDTCNumber = 0x10,


        reportNumberOfMirrorMemoryDTCByStatusMask = 0x11,
        reportNumberOfEmissionsOBDDTCByStatusMask = 0x12,

        reportEmissionsOBDDTCByStatusMask = 0x13,

        reportDTCFaultDetectionCounter = 0x14,
        reportDTCWithPermanentStatus = 0x15,

        reportDTCExtDataRecordByRecordNumber = 0x16,

        reportUserDefMemoryDTCByStatusMask = 0x17,

        reportUserDefMemoryDTCSnapshotRecordByDTCNumber = 0x18,

        reportUserDefMemoryDTCExtDataRecordByDTCNumber = 0x19,

        reportWWHOBDDTCByMaskRecord = 0x42,

        reportWWHOBDDTCWithPermanentStatus = 0x55
    };
    explicit Service_19(ModelItem* item,QWidget *parent = nullptr);
    ~Service_19();

private slots:


    void on_cmbSubFunction0x19_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x19_toggled(bool checked);

    void on_cmbDTCStatusMask0x19_currentIndexChanged(int index);

    void on_cmbDTCExtendedDataRecord0x02_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesHighExtDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesMediumExtDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesLowExtDataRecord0x19_currentIndexChanged(int index);

    void on_cmbDTCExtendedDataRecord0x19_currentIndexChanged(int index);

    void on_cmbFunctionalGroupIdentifier0x42_0x19_currentIndexChanged(int index);

    void on_cmbDTCSeverityMask0x42_0x19_currentIndexChanged(int index);

    void on_cmbDTCStatusMask0x42_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesHighSeverity0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesMediumSeverity0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesLowSeverity0x19_currentIndexChanged(int index);

    void on_cmbDTCSeverityMask0x19_currentIndexChanged(int index);

    void on_cmbDTCStatusMaskSeverity0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesHigh0x19_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesMedium0x19_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesLow0x19_0x19_currentIndexChanged(int index);

    void on_cmbDTCExtendedDataRecord0x19_0x19_currentIndexChanged(int index);

    void on_cmbMemorySelection0x19_0x19_currentIndexChanged(int index);

    void on_cmbDTCStatusMask0x17_0x19_currentIndexChanged(int index);

    void on_cmbMemorySelection0x17_0x19_currentIndexChanged(int index);

    void on_cmbDTCStoredDataRecordNumber0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesHigh0x04_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesMedium0x04_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesLow0x04_0x19_currentIndexChanged(int index);

    void on_cmbDTCSnapShotRecord0x19_currentIndexChanged(int index);


    void on_cmbDTCBytesHigh0x18_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesMedium0x18_0x19_currentIndexChanged(int index);

    void on_cmbDTCBytesLow0x18_0x19_currentIndexChanged(int index);

    void on_cmbDTCSnapShotRecord0x18_0x19_currentIndexChanged(int index);

    void on_cmbMemorySelection0x18_0x19_currentIndexChanged(int index);

private:
    Ui::Service_19 *ui;
    void subFunction0x19SubPageInit(int index);
};

#endif // Service_2e_H
