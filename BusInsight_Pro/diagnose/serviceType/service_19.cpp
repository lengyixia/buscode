#include "Service_19.h"
#include "ui_service_19.h"

Service_19::Service_19(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_19)
{
    ui->setupUi(this);

    ui->stkWidgetReadDTC->setCurrentIndex(0);

    for(int i=0x1A;i<=0x7f;i++)
    {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
       if (i == 0x42) {
                ui->cmbSubFunction0x19->addItem(base + " reportWWHOBDDTCByMaskRecord");
        } else if (i == 0x55) {
                ui->cmbSubFunction0x19->addItem(base + " reportWWHOBDDTCWithPermanentStatus");
        } else {
                ui->cmbSubFunction0x19->addItem(base);
            }
    }

    ui->cmbDTCStatusMask0x19->blockSignals(true);
    ui->cmbDTCExtendedDataRecord0x02_0x19->blockSignals(true);
    ui->cmbDTCBytesHighExtDataRecord0x19->blockSignals(true);
    ui->cmbDTCBytesMediumExtDataRecord0x19->blockSignals(true);
    ui->cmbDTCExtendedDataRecord0x19->blockSignals(true);
    ui->cmbFunctionalGroupIdentifier0x55_0x19->blockSignals(true);
    ui->cmbFunctionalGroupIdentifier0x42_0x19->blockSignals(true);
    ui->cmbDTCSeverityMask0x42_0x19->blockSignals(true);
    ui->cmbDTCStatusMask0x42_0x19->blockSignals(true);
    ui->cmbDTCBytesHighSeverity0x19->blockSignals(true);
    ui->cmbDTCBytesMediumSeverity0x19->blockSignals(true);
    ui->cmbDTCBytesLowSeverity0x19->blockSignals(true);
    ui->cmbDTCSeverityMask0x19->blockSignals(true);
    ui->cmbDTCStatusMaskSeverity0x19->blockSignals(true);
    ui->cmbDTCBytesHigh0x19_0x19->blockSignals(true);
    ui->cmbDTCBytesMedium0x19_0x19->blockSignals(true);
    ui->cmbDTCBytesLow0x19_0x19->blockSignals(true);
    ui->cmbDTCExtendedDataRecord0x19_0x19->blockSignals(true);
    ui->cmbMemorySelection0x19_0x19->blockSignals(true);

    ui->cmbDTCBytesHigh0x18_0x19->blockSignals(true);
    ui->cmbDTCBytesMedium0x18_0x19->blockSignals(true);
    ui->cmbDTCBytesLow0x18_0x19->blockSignals(true);
    ui->cmbDTCSnapShotRecord0x18_0x19->blockSignals(true);
    ui->cmbMemorySelection0x18_0x19->blockSignals(true);

    ui->cmbDTCStatusMask0x17_0x19->blockSignals(true);
    ui->cmbMemorySelection0x17_0x19->blockSignals(true);

    ui->cmbDTCStoredDataRecordNumber0x19->blockSignals(true);

    ui->cmbDTCBytesHigh0x04_0x19->blockSignals(true);
    ui->cmbDTCBytesMedium0x04_0x19->blockSignals(true);
    ui->cmbDTCBytesLow0x04_0x19->blockSignals(true);
    ui->cmbDTCSnapShotRecord0x19->blockSignals(true);

    ui->cmbDTCBytesLowExtDataRecord0x19->blockSignals(true);
    for(int i=0;i<=0xff;i++)
    {
      QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
      ui->cmbDTCStatusMask0x19->addItem(base);
      ui->cmbDTCExtendedDataRecord0x02_0x19->addItem(base);
      ui->cmbDTCBytesHighExtDataRecord0x19->addItem(base);
      ui->cmbDTCBytesMediumExtDataRecord0x19->addItem(base);
      ui->cmbDTCExtendedDataRecord0x19->addItem(base);
      ui->cmbFunctionalGroupIdentifier0x55_0x19->addItem(base);
      ui->cmbFunctionalGroupIdentifier0x42_0x19->addItem(base);
      ui->cmbDTCSeverityMask0x42_0x19->addItem(base);
      ui->cmbDTCStatusMask0x42_0x19->addItem(base);
      ui->cmbDTCBytesHighSeverity0x19->addItem(base);
      ui->cmbDTCBytesMediumSeverity0x19->addItem(base);
      ui->cmbDTCBytesLowSeverity0x19->addItem(base);
      ui->cmbDTCSeverityMask0x19->addItem(base);
      ui->cmbDTCStatusMaskSeverity0x19->addItem(base);
      ui->cmbDTCBytesHigh0x19_0x19->addItem(base);
      ui->cmbDTCBytesMedium0x19_0x19->addItem(base);
      ui->cmbDTCBytesLow0x19_0x19->addItem(base);
      ui->cmbDTCExtendedDataRecord0x19_0x19->addItem(base);
      ui->cmbMemorySelection0x19_0x19->addItem(base);

      ui->cmbDTCBytesHigh0x18_0x19->addItem(base);
      ui->cmbDTCBytesMedium0x18_0x19->addItem(base);
      ui->cmbDTCBytesLow0x18_0x19->addItem(base);
      ui->cmbDTCSnapShotRecord0x18_0x19->addItem(base);
      ui->cmbMemorySelection0x18_0x19->addItem(base);

      ui->cmbDTCStatusMask0x17_0x19->addItem(base);
      ui->cmbMemorySelection0x17_0x19->addItem(base);

      ui->cmbDTCStoredDataRecordNumber0x19->addItem(base);

      ui->cmbDTCBytesHigh0x04_0x19->addItem(base);
      ui->cmbDTCBytesMedium0x04_0x19->addItem(base);
      ui->cmbDTCBytesLow0x04_0x19->addItem(base);
      ui->cmbDTCSnapShotRecord0x19->addItem(base);

      ui->cmbDTCBytesLowExtDataRecord0x19->addItem(base);

    }
    ui->cmbDTCStatusMask0x19->blockSignals(false);
    ui->cmbDTCExtendedDataRecord0x02_0x19->blockSignals(false);
    ui->cmbDTCBytesHighExtDataRecord0x19->blockSignals(false);
    ui->cmbDTCBytesMediumExtDataRecord0x19->blockSignals(false);
    ui->cmbDTCExtendedDataRecord0x19->blockSignals(false);
    ui->cmbFunctionalGroupIdentifier0x55_0x19->blockSignals(false);
    ui->cmbFunctionalGroupIdentifier0x42_0x19->blockSignals(false);
    ui->cmbDTCSeverityMask0x42_0x19->blockSignals(false);
    ui->cmbDTCStatusMask0x42_0x19->blockSignals(false);
    ui->cmbDTCBytesHighSeverity0x19->blockSignals(false);
    ui->cmbDTCBytesMediumSeverity0x19->blockSignals(false);
    ui->cmbDTCBytesLowSeverity0x19->blockSignals(false);
    ui->cmbDTCSeverityMask0x19->blockSignals(false);
    ui->cmbDTCStatusMaskSeverity0x19->blockSignals(false);
    ui->cmbDTCBytesHigh0x19_0x19->blockSignals(false);
    ui->cmbDTCBytesMedium0x19_0x19->blockSignals(false);
    ui->cmbDTCBytesLow0x19_0x19->blockSignals(false);
    ui->cmbDTCExtendedDataRecord0x19_0x19->blockSignals(false);
    ui->cmbMemorySelection0x19_0x19->blockSignals(false);

    ui->cmbDTCBytesHigh0x18_0x19->blockSignals(false);
    ui->cmbDTCBytesMedium0x18_0x19->blockSignals(false);
    ui->cmbDTCBytesLow0x18_0x19->blockSignals(false);
    ui->cmbDTCSnapShotRecord0x18_0x19->blockSignals(false);
    ui->cmbMemorySelection0x18_0x19->blockSignals(false);

    ui->cmbDTCStatusMask0x17_0x19->blockSignals(false);
    ui->cmbMemorySelection0x17_0x19->blockSignals(false);

    ui->cmbDTCStoredDataRecordNumber0x19->blockSignals(false);

    ui->cmbDTCBytesHigh0x04_0x19->blockSignals(false);
    ui->cmbDTCBytesMedium0x04_0x19->blockSignals(false);
    ui->cmbDTCBytesLow0x04_0x19->blockSignals(false);
    ui->cmbDTCSnapShotRecord0x19->blockSignals(false);

    ui->cmbDTCBytesLowExtDataRecord0x19->blockSignals(false);
    ui->cmbSubFunction0x19->blockSignals(true);
    ui->cmbSubFunction0x19->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->cmbSubFunction0x19->blockSignals(false);
    subFunction0x19SubPageInit(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x19->setChecked(item->serviceData.at(0)&0x80);

    //用户数据初始化
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

    QList<QCheckBox*> boxList=ui->dtcMaskFieldFrame->findChildren<QCheckBox*>();
    for(auto box:boxList)
    {
        connect(box,&QCheckBox::toggled,this,[&](bool ton)
                {
            QCheckBox* send=qobject_cast<QCheckBox*>(QObject::sender());
            QString name=send->text();
            name=name.left(5);
            name.remove(0,4);
            int index=name.toInt();

            int value=ui->cmbDTCStatusMask0x17_0x19->currentIndex();

            if(ton)
                value|=(1<<index);
            else
                value&=~(1<<index);

            ui->cmbDTCStatusMask0x17_0x19->setCurrentIndex(value);

            QByteArray arr;
            arr.append(value);
            arr.append(ui->cmbMemorySelection0x17_0x19->currentIndex());
            setUserDefineDataArray(arr);

        });
    }


   boxList=ui->dtcmask2->findChildren<QCheckBox*>();
    for(auto& box:boxList)
    {
        connect(box,&QCheckBox::toggled,this,[&](bool ton)
                {
                    QCheckBox* send=qobject_cast<QCheckBox*>(QObject::sender());
                    QString name=send->text();
                    name=name.left(5);
                    name.remove(0,4);
                    int index=name.toInt();

                    int value=ui->cmbDTCStatusMask0x19->currentIndex();

                    if(ton)
                        value|=(1<<index);
                    else
                        value&=~(1<<index);

                    ui->cmbDTCStatusMask0x19->setCurrentIndex(value);

                    QByteArray arr;
                    arr.append(value);
                    setUserDefineDataArray(arr);

                });
    }

    boxList=ui->serviceMaskleft->findChildren<QCheckBox*>();
    for(auto& box:boxList)
    {
        connect(box,&QCheckBox::toggled,this,[&](bool ton)
                {
                    QCheckBox* send=qobject_cast<QCheckBox*>(QObject::sender());
                    QString name=send->text();
                    name=name.left(5);
                    name.remove(0,4);
                    int index=name.toInt();

                    int value=ui->cmbDTCSeverityMask0x19->currentIndex();

                    if(ton)
                        value|=(1<<index);
                    else
                        value&=~(1<<index);

                    ui->cmbDTCSeverityMask0x19->setCurrentIndex(value);

                    QByteArray arr;
                    arr.append(value);
                    arr.append(ui->cmbDTCStatusMaskSeverity0x19->currentIndex());
                    setUserDefineDataArray(arr);
                });
    }

    boxList=ui->statusMskRight->findChildren<QCheckBox*>();
    for(auto& box:boxList)
    {
        connect(box,&QCheckBox::toggled,this,[&](bool ton)
                {
                    QCheckBox* send=qobject_cast<QCheckBox*>(QObject::sender());
                    QString name=send->text();
                    name=name.left(5);
                    name.remove(0,4);
                    int index=name.toInt();

                    int value=ui->cmbDTCStatusMaskSeverity0x19->currentIndex();

                    if(ton)
                        value|=(1<<index);
                    else
                        value&=~(1<<index);

                    ui->cmbDTCStatusMaskSeverity0x19->setCurrentIndex(value);

                    QByteArray arr;
                    arr.append(ui->cmbDTCSeverityMask0x19->currentIndex());
                    arr.append(value);
                    setUserDefineDataArray(arr);

                });
    }
}

Service_19::~Service_19()
{
    delete ui;
}



void Service_19::on_cmbSubFunction0x19_currentIndexChanged(int index)
{
    int stkWidgetIndex = 0;
    item->useDataKind=0;
    Service_19::SUB_FUNCTION_TYPE type = static_cast<SUB_FUNCTION_TYPE>(index);
    switch (type) {
    case Service_19::reportDTCReserved:
    case Service_19::reportSupportedDTC:
    case Service_19::reportFirstTestFailedDTC:
    case Service_19::reportFirstConfirmedDTC:
    case Service_19::reportMostRecentTestFailedDTC:
    case Service_19::reportMostRecentConfirmedDTC:
    case Service_19::reportDTCFaultDetectionCounter:
    case Service_19::reportDTCWithPermanentStatus:
        stkWidgetIndex = 0;
        item->useDataKind=2;
        break;
    case Service_19::reportDTCExtDataRecordByRecordNumber:
        stkWidgetIndex = 2;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCExtendedDataRecord0x02_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportNumberOfDTCByStatusMask:
    case Service_19::reportDTCByStatusMask:
    case Service_19::reportMirrorMemoryDTCByStatusMask:
    case Service_19::reportNumberOfMirrorMemoryDTCByStatusMask:
    case Service_19::reportNumberOfEmissionsOBDDTCByStatusMask:
    case Service_19::reportEmissionsOBDDTCByStatusMask:
        stkWidgetIndex = 17;
        {
        if(item->userDefineData.isEmpty())
        {
            QByteArray arr;
            arr.append(ui->cmbDTCStatusMask0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            ui->cmbDTCStatusMask0x19->setCurrentIndex(item->userDefineData.toUInt());
        }
        }
        break;
    case Service_19::reportDTCStoredDataByRecordNumber:
        stkWidgetIndex = 4;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCStoredDataRecordNumber0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportDTCSnapshotIdentification:
        stkWidgetIndex = 0;
        item->useDataKind=2;
        break;
    case Service_19::reportDTCSnapshotRecordByDTCNumber:
        stkWidgetIndex = 3;
        {
                QByteArray arr;
                arr.append(ui->cmbDTCBytesHigh0x04_0x19->currentIndex());
                arr.append(ui->cmbDTCBytesMedium0x04_0x19->currentIndex());
                arr.append(ui->cmbDTCBytesLow0x04_0x19->currentIndex());
                arr.append(ui->cmbDTCSnapShotRecord0x19->currentIndex());
                setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportDTCExtDataRecordByDTCNumber:
    case Service_19::reportMirrorMemoryDTCExtDataRecordByDTCNumber:
        stkWidgetIndex = 16;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex());
            arr.append(ui->cmbDTCExtendedDataRecord0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportNumberOfDTCBySeverityMaskRecord:
    case Service_19::reportDTCBySeverityMaskRecord:
        stkWidgetIndex = 8;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCSeverityMask0x19->currentIndex());
            arr.append(ui->cmbDTCStatusMaskSeverity0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportSeverityInformationOfDTC:
        stkWidgetIndex = 9;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHighSeverity0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMediumSeverity0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLowSeverity0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportUserDefMemoryDTCSnapshotRecordByDTCNumber:
        stkWidgetIndex = 6;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
            arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
            arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportUserDefMemoryDTCExtDataRecordByDTCNumber:
        stkWidgetIndex = 7;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
            arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
            arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportWWHOBDDTCByMaskRecord:
        stkWidgetIndex = 10;
        {
            QByteArray arr;
            arr.append(ui->cmbFunctionalGroupIdentifier0x42_0x19->currentIndex());
            arr.append(ui->cmbDTCSeverityMask0x42_0x19->currentIndex());
            arr.append(ui->cmbDTCStatusMask0x42_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportWWHOBDDTCWithPermanentStatus:
        stkWidgetIndex = 11;
        {
            QByteArray arr;
            arr.append(ui->cmbFunctionalGroupIdentifier0x55_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    case Service_19::reportUserDefMemoryDTCByStatusMask:
        stkWidgetIndex = 5;
        {
            QByteArray arr;
            arr.append(ui->cmbDTCStatusMask0x17_0x19->currentIndex());
            arr.append(ui->cmbMemorySelection0x17_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        break;
    default:
        stkWidgetIndex = 0;
        item->useDataKind=2;
    }
    ui->stkWidgetReadDTC->setCurrentIndex(stkWidgetIndex);

    QByteArray arr;
    char ch=index;
    if(ui->ckSuppressPosRes0x19->isChecked())
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


void Service_19::on_ckSuppressPosRes0x19_toggled(bool checked)
{
    QByteArray arr;
    char ch=ui->cmbSubFunction0x19->currentIndex();
    if(checked)
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


void Service_19::on_cmbDTCStatusMask0x19_currentIndexChanged(int index)
{
    ui->cbDTCStatusMaskBit0->setChecked(index & (1 << 0));
    ui->cbDTCStatusMaskBit1->setChecked(index & (1 << 1));
    ui->cbDTCStatusMaskBit2->setChecked(index & (1 << 2));
    ui->cbDTCStatusMaskBit3->setChecked(index & (1 << 3));
    ui->cbDTCStatusMaskBit4->setChecked(index & (1 << 4));
    ui->cbDTCStatusMaskBit5->setChecked(index & (1 << 5));
    ui->cbDTCStatusMaskBit6->setChecked(index & (1 << 6));
    ui->cbDTCStatusMaskBit7->setChecked(index & (1 << 7));

    QByteArray arr;
    arr.append(index);
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCExtendedDataRecord0x02_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(index);
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesHighExtDataRecord0x19_currentIndexChanged(int index)
{

        QByteArray arr;
        arr.append(ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex());
        arr.append(ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex());
        arr.append(ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex());
        arr.append(ui->cmbDTCExtendedDataRecord0x19->currentIndex());
        setUserDefineDataArray(arr);

}


void Service_19::on_cmbDTCBytesMediumExtDataRecord0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesLowExtDataRecord0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCExtendedDataRecord0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbFunctionalGroupIdentifier0x42_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbFunctionalGroupIdentifier0x42_0x19->currentIndex());
    arr.append(ui->cmbDTCSeverityMask0x42_0x19->currentIndex());
    arr.append(ui->cmbDTCStatusMask0x42_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCSeverityMask0x42_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbFunctionalGroupIdentifier0x42_0x19->currentIndex());
    arr.append(ui->cmbDTCSeverityMask0x42_0x19->currentIndex());
    arr.append(ui->cmbDTCStatusMask0x42_0x19->currentIndex());
    setUserDefineDataArray(arr);

    ui->cbDTCSeverityMaskBit0_0x42->setChecked(index & (1 << 0));
    ui->cbDTCSeverityMaskBit1_0x42->setChecked(index & (1 << 1));
    ui->cbDTCSeverityMaskBit2_0x42->setChecked(index & (1 << 2));
    ui->cbDTCSeverityMaskBit3_0x42->setChecked(index & (1 << 3));
    ui->cbDTCSeverityMaskBit4_0x42->setChecked(index & (1 << 4));
    ui->cbDTCSeverityMaskBit5_0x42->setChecked(index & (1 << 5));
    ui->cbDTCSeverityMaskBit6_0x42->setChecked(index & (1 << 6));
    ui->cbDTCSeverityMaskBit7_0x42->setChecked(index & (1 << 7));
}


void Service_19::on_cmbDTCStatusMask0x42_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbFunctionalGroupIdentifier0x42_0x19->currentIndex());
    arr.append(ui->cmbDTCSeverityMask0x42_0x19->currentIndex());
    arr.append(ui->cmbDTCStatusMask0x42_0x19->currentIndex());
    setUserDefineDataArray(arr);

    ui->cbDTCStatusMaskBit0_0x42_0x19->setChecked(index & (1 << 0));
    ui->cbDTCStatusMaskBit1_0x42_0x19->setChecked(index & (1 << 1));
    ui->cbDTCStatusMaskBit2_0x42_0x19->setChecked(index & (1 << 2));
    ui->cbDTCStatusMaskBit3_0x42_0x19->setChecked(index & (1 << 3));
    ui->cbDTCStatusMaskBit4_0x42_0x19->setChecked(index & (1 << 4));
    ui->cbDTCStatusMaskBit5_0x42_0x19->setChecked(index & (1 << 5));
    ui->cbDTCStatusMaskBit6_0x42_0x19->setChecked(index & (1 << 6));
    ui->cbDTCStatusMaskBit7_0x42_0x19->setChecked(index & (1 << 7));
}


void Service_19::on_cmbDTCBytesHighSeverity0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHighSeverity0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMediumSeverity0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLowSeverity0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesMediumSeverity0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHighSeverity0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMediumSeverity0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLowSeverity0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesLowSeverity0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHighSeverity0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMediumSeverity0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLowSeverity0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCSeverityMask0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCSeverityMask0x19->currentIndex());
    arr.append(ui->cmbDTCStatusMaskSeverity0x19->currentIndex());
    setUserDefineDataArray(arr);
    ui->cbDTCSeverityMaskBit0->setChecked(index & (1 << 0));
    ui->cbDTCSeverityMaskBit1->setChecked(index & (1 << 1));
    ui->cbDTCSeverityMaskBit2->setChecked(index & (1 << 2));
    ui->cbDTCSeverityMaskBit3->setChecked(index & (1 << 3));
    ui->cbDTCSeverityMaskBit4->setChecked(index & (1 << 4));
    ui->cbDTCSeverityMaskBit5->setChecked(index & (1 << 5));
    ui->cbDTCSeverityMaskBit6->setChecked(index & (1 << 6));
    ui->cbDTCSeverityMaskBit7->setChecked(index & (1 << 7));
}


void Service_19::on_cmbDTCStatusMaskSeverity0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCSeverityMask0x19->currentIndex());
    arr.append(ui->cmbDTCStatusMaskSeverity0x19->currentIndex());
    setUserDefineDataArray(arr);
    ui->cbDTCStatusMaskSeverityBit0->setChecked(index & (1 << 0));
    ui->cbDTCStatusMaskSeverityBit1->setChecked(index & (1 << 1));
    ui->cbDTCStatusMaskSeverityBit2->setChecked(index & (1 << 2));
    ui->cbDTCStatusMaskSeverityBit3->setChecked(index & (1 << 3));
    ui->cbDTCStatusMaskSeverityBit4->setChecked(index & (1 << 4));
    ui->cbDTCStatusMaskSeverityBit5->setChecked(index & (1 << 5));
    ui->cbDTCStatusMaskSeverityBit6->setChecked(index & (1 << 6));
    ui->cbDTCStatusMaskSeverityBit7->setChecked(index & (1 << 7));
}


void Service_19::on_cmbDTCBytesHigh0x19_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesMedium0x19_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesLow0x19_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCExtendedDataRecord0x19_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbMemorySelection0x19_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
    arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCStatusMask0x17_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCStatusMask0x17_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x17_0x19->currentIndex());
    setUserDefineDataArray(arr);
    ui->cbDTCStatusMaskBit0_0x17_0x19->setChecked(index & (1 << 0));
    ui->cbDTCStatusMaskBit1_0x17_0x19->setChecked(index & (1 << 1));
    ui->cbDTCStatusMaskBit2_0x17_0x19->setChecked(index & (1 << 2));
    ui->cbDTCStatusMaskBit3_0x17_0x19->setChecked(index & (1 << 3));
    ui->cbDTCStatusMaskBit4_0x17_0x19->setChecked(index & (1 << 4));
    ui->cbDTCStatusMaskBit5_0x17_0x19->setChecked(index & (1 << 5));
    ui->cbDTCStatusMaskBit6_0x17_0x19->setChecked(index & (1 << 6));
    ui->cbDTCStatusMaskBit7_0x17_0x19->setChecked(index & (1 << 7));
}


void Service_19::on_cmbMemorySelection0x17_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCStatusMask0x17_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x17_0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCStoredDataRecordNumber0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCStoredDataRecordNumber0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesHigh0x04_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesMedium0x04_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCBytesLow0x04_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}


void Service_19::on_cmbDTCSnapShotRecord0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x04_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x19->currentIndex());
    setUserDefineDataArray(arr);
}

void Service_19::on_cmbDTCBytesHigh0x18_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
    setUserDefineDataArray(arr);
}

void Service_19::on_cmbDTCBytesMedium0x18_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
    setUserDefineDataArray(arr);
}

void Service_19::on_cmbDTCBytesLow0x18_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
    setUserDefineDataArray(arr);
}

void Service_19::on_cmbDTCSnapShotRecord0x18_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
    setUserDefineDataArray(arr);
}

void Service_19::on_cmbMemorySelection0x18_0x19_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
    arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
    arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
    setUserDefineDataArray(arr);
}

void Service_19::subFunction0x19SubPageInit(int index)
{
    int stkWidgetIndex = 0;
    item->useDataKind=0;
    Service_19::SUB_FUNCTION_TYPE type = static_cast<SUB_FUNCTION_TYPE>(index);
    switch (type) {
    case Service_19::reportDTCReserved:
    case Service_19::reportSupportedDTC:
    case Service_19::reportFirstTestFailedDTC:
    case Service_19::reportFirstConfirmedDTC:
    case Service_19::reportMostRecentTestFailedDTC:
    case Service_19::reportMostRecentConfirmedDTC:
    case Service_19::reportDTCFaultDetectionCounter:
    case Service_19::reportDTCWithPermanentStatus:
        stkWidgetIndex = 0;
        item->useDataKind=2;
        break;
    case Service_19::reportDTCExtDataRecordByRecordNumber:
        stkWidgetIndex = 2;
        {
        if(item->userDefineData.isEmpty())
        {
            QByteArray arr;
            arr.append(ui->cmbDTCExtendedDataRecord0x02_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            ui->cmbDTCExtendedDataRecord0x02_0x19->setCurrentIndex(static_cast<uint8_t>(item->userDefineData.at(0)));
        }
        }
        break;
    case Service_19::reportNumberOfDTCByStatusMask:
    case Service_19::reportDTCByStatusMask:
    case Service_19::reportMirrorMemoryDTCByStatusMask:
    case Service_19::reportNumberOfMirrorMemoryDTCByStatusMask:
    case Service_19::reportNumberOfEmissionsOBDDTCByStatusMask:
    case Service_19::reportEmissionsOBDDTCByStatusMask:
        stkWidgetIndex = 17;
        {
        if(item->userDefineData.isEmpty())
        {
            QByteArray arr;
            arr.append(ui->cmbDTCStatusMask0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            ui->cmbDTCStatusMask0x19->setCurrentIndex(static_cast<uint8_t>(item->userDefineData.at(0)));
        }
        }
        break;
    case Service_19::reportDTCStoredDataByRecordNumber:
        stkWidgetIndex = 4;
        {
        if(item->userDefineData.isEmpty())
        {
            QByteArray arr;
            arr.append(ui->cmbDTCStoredDataRecordNumber0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            ui->cmbDTCStoredDataRecordNumber0x19->setCurrentIndex(static_cast<uint8_t>(item->userDefineData.at(0)));
        }
        }
        break;
    case Service_19::reportDTCSnapshotIdentification:
        stkWidgetIndex = 0;
        item->useDataKind=2;
        break;
    case Service_19::reportDTCSnapshotRecordByDTCNumber:
        stkWidgetIndex = 3;
        {
        if(item->userDefineData.size()<4)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHigh0x04_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMedium0x04_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLow0x04_0x19->currentIndex());
            arr.append(ui->cmbDTCSnapShotRecord0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 highIndex, mediumIndex, lowIndex, snapShotIndex;
            in >> highIndex >> mediumIndex >> lowIndex >> snapShotIndex;
            ui->cmbDTCBytesHigh0x04_0x19->setCurrentIndex(highIndex);
            ui->cmbDTCBytesMedium0x04_0x19->setCurrentIndex(mediumIndex);
            ui->cmbDTCBytesLow0x04_0x19->setCurrentIndex(lowIndex);
            ui->cmbDTCSnapShotRecord0x19->setCurrentIndex(snapShotIndex);
        }
        }
        break;
    case Service_19::reportDTCExtDataRecordByDTCNumber:
    case Service_19::reportMirrorMemoryDTCExtDataRecordByDTCNumber:
        stkWidgetIndex = 16;
        {
        if(item->userDefineData.size()<4)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex());
            arr.append(ui->cmbDTCExtendedDataRecord0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 highIndex, mediumIndex, lowIndex, snapShotIndex;
            in >> highIndex >> mediumIndex >> lowIndex >> snapShotIndex;
            ui->cmbDTCBytesHighExtDataRecord0x19->setCurrentIndex(highIndex);
            ui->cmbDTCBytesMediumExtDataRecord0x19->setCurrentIndex(mediumIndex);
            ui->cmbDTCBytesLowExtDataRecord0x19->setCurrentIndex(lowIndex);
            ui->cmbDTCExtendedDataRecord0x19->setCurrentIndex(snapShotIndex);
        }
        }
        break;
    case Service_19::reportNumberOfDTCBySeverityMaskRecord:
    case Service_19::reportDTCBySeverityMaskRecord:
        stkWidgetIndex = 8;
        {
        if(item->userDefineData.size()<2)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCSeverityMask0x19->currentIndex());
            arr.append(ui->cmbDTCStatusMaskSeverity0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 securityMask, statusMask;
            in >> securityMask >> statusMask;
            ui->cmbDTCSeverityMask0x19->setCurrentIndex(securityMask);
            ui->cmbDTCStatusMaskSeverity0x19->setCurrentIndex(statusMask);
        }
        }
        break;
    case Service_19::reportSeverityInformationOfDTC:
        stkWidgetIndex = 9;
        {
        if(item->userDefineData.size()<3)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHighSeverity0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMediumSeverity0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLowSeverity0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 highIndex, mediumIndex, lowIndex;
            in >> highIndex >> mediumIndex >> lowIndex;
            ui->cmbDTCBytesHighSeverity0x19->setCurrentIndex(highIndex);
            ui->cmbDTCBytesMediumSeverity0x19->setCurrentIndex(mediumIndex);
            ui->cmbDTCBytesLowSeverity0x19->setCurrentIndex(lowIndex);
        }
        }
        break;
    case Service_19::reportUserDefMemoryDTCSnapshotRecordByDTCNumber:
        stkWidgetIndex = 6;
        {
        if(item->userDefineData.size()<5)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHigh0x18_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMedium0x18_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLow0x18_0x19->currentIndex());
            arr.append(ui->cmbDTCSnapShotRecord0x18_0x19->currentIndex());
            arr.append(ui->cmbMemorySelection0x18_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 high, medium, low, snapShot, memorySelection;
            in >> high >> medium >> low >> snapShot >> memorySelection;
            ui->cmbDTCBytesHigh0x18_0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMedium0x18_0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLow0x18_0x19->setCurrentIndex(low);
            ui->cmbDTCSnapShotRecord0x18_0x19->setCurrentIndex(snapShot);
            ui->cmbMemorySelection0x18_0x19->setCurrentIndex(memorySelection);
        }
        }
        break;
    case Service_19::reportUserDefMemoryDTCExtDataRecordByDTCNumber:
        stkWidgetIndex = 7;
        {
        if(item->userDefineData.size() < 5)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCBytesHigh0x19_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesMedium0x19_0x19->currentIndex());
            arr.append(ui->cmbDTCBytesLow0x19_0x19->currentIndex());
            arr.append(ui->cmbDTCExtendedDataRecord0x19_0x19->currentIndex());
            arr.append(ui->cmbMemorySelection0x19_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 high, medium, low, extendedDataRecord, memorySelection;
            in >> high >> medium >> low >> extendedDataRecord >> memorySelection;
            ui->cmbDTCBytesHigh0x19_0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMedium0x19_0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLow0x19_0x19->setCurrentIndex(low);
            ui->cmbDTCExtendedDataRecord0x19_0x19->setCurrentIndex(extendedDataRecord);
            ui->cmbMemorySelection0x19_0x19->setCurrentIndex(memorySelection);
        }

        }
        break;
    case Service_19::reportWWHOBDDTCByMaskRecord:
        stkWidgetIndex = 10;
        {
        if(item->userDefineData.size()<12)
        {
            QByteArray arr;
            arr.append(ui->cmbFunctionalGroupIdentifier0x42_0x19->currentIndex());
            arr.append(ui->cmbDTCSeverityMask0x42_0x19->currentIndex());
            arr.append(ui->cmbDTCStatusMask0x42_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 aNum, bNum, cNum;
            in >> aNum >> bNum >> cNum;
            ui->cmbFunctionalGroupIdentifier0x42_0x19->setCurrentIndex(aNum);
            ui->cmbDTCSeverityMask0x42_0x19->setCurrentIndex(bNum);
            ui->cmbDTCStatusMask0x42_0x19->setCurrentIndex(cNum);
        }
        }
        break;
    case Service_19::reportWWHOBDDTCWithPermanentStatus:
        stkWidgetIndex = 11;
        {
        if(item->userDefineData.isEmpty())
        {
            QByteArray arr;
            arr.append(ui->cmbFunctionalGroupIdentifier0x55_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            ui->cmbFunctionalGroupIdentifier0x55_0x19->setCurrentIndex(item->userDefineData.toUInt());
        }
        }
        break;
    case Service_19::reportUserDefMemoryDTCByStatusMask:
        stkWidgetIndex = 5;
        {
        if(item->userDefineData.size()<2)
        {
            QByteArray arr;
            arr.append(ui->cmbDTCStatusMask0x17_0x19->currentIndex());
            arr.append(ui->cmbMemorySelection0x17_0x19->currentIndex());
            setUserDefineDataArray(arr);
        }
        else
        {
            QDataStream in(&item->userDefineData, QIODevice::ReadOnly);
            quint8 aNum, bNum;
            in >> aNum >> bNum;
            ui->cmbDTCStatusMask0x17_0x19->setCurrentIndex(aNum);
            ui->cmbMemorySelection0x17_0x19->setCurrentIndex(bNum);
        }
        }
        break;
    default:
        stkWidgetIndex = 0;
        item->useDataKind=2;
    }
    ui->stkWidgetReadDTC->setCurrentIndex(stkWidgetIndex);

    QByteArray arr;
    char ch=index;
    if(ui->ckSuppressPosRes0x19->isChecked())
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


