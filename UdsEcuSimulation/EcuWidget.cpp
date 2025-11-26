#include"EcuWidget.h"
#include"ui_EcuWidget.h"
#include"SDev_Types.h"
#include"lasaLog.h"
#include"SDev_CAN.h"
#include"SDev_LIN.h"
#include"SDev_Common.h"
#include"DataReceiver.h"
#include"RequestWidget.h"
#include"ResponseWidget.h"
#include"DaqTreeModel.h"
#include"aboutdialog.h"
#include<QProcess>
#include<QMenu>
#include<QAction>
#include<QMouseEvent>
#include<QMessageBox>
#include<QFileDialog>
#include<QTimer>
#include<QNetworkInterface>
#include<QNetworkDatagram>
#include<QHostInfo>
#include<QRandomGenerator>
#include<QTime>
#include<QUuid>
#include<QPair>
#include<QDataStream>
#include<QStandardPaths>

#define DataRole Qt::UserRole+1

QString transformString(const QString& input) {
    // 检查输入字符串长度是否为偶数
    if (input.length() % 2 != 0) {
        return input; // 若长度为奇数，返回原字符串
    }

    QString result;
    // 从后往前，每两个字符为一组添加到结果中
    for (int i = input.length(); i > 0; i -= 2) {
        if (i >= 2) {
            result += input.mid(i - 2, 2);
        }
    }

    return result;
}

QString getTmpDir()
{
    QString dirPath=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)+"/"+"DySapaProject/"+"test0xfd";
    QDir dir;
    dir.mkdir(dirPath);
    return dirPath;
}

quint8 calculateChecksum(const QByteArray &data,int dataSize)
{
    int actualSize=qMin(dataSize, data.size());
    if (actualSize<=0)
    {
        return 0;
    }
    quint32 sum=0;
    for (int i=0;i<actualSize;++i)
    {
        sum+=static_cast<quint8>(data.at(i));
    }
    return static_cast<quint8>(sum & 0xFF);
}

QByteArray hexString2ByteArray(const QString &s)
{
    return QByteArray::fromHex(s.toLatin1());
}

QMap<uint32_t,MeasuredInfo> EcuWidget::m_measurementAddrInfoMapping;
QMap<uint32_t,QVariant> EcuWidget::m_historyValue;

EcuWidget::EcuWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EcuWidget)
    ,mp_cellEdtorDialog{new CellEditorDialog{this}}
{
    ui->setupUi(this);
    setWindowTitle(tr("ECU Simulation"));
    m_projectFilePath=m_settings.value("m_projectFilePath",QApplication::applicationDirPath()+"/EcuSimulationInit.ini").toString();
    if(!QFile::exists(m_projectFilePath))
    {
        m_projectFilePath=QApplication::applicationDirPath()+"/EcuSimulationInit.ini";
    }
    mp_setting=new QSettings{m_projectFilePath,QSettings::IniFormat,this};
    ui->tableWidget_canData->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableWidget_CalibrationcanData->setContextMenuPolicy(Qt::CustomContextMenu);
    initUi();
    initConnect();
    loadSetting();
    initDevice();
    connect(&m_udpSocket,&QUdpSocket::readyRead,this,&EcuWidget::onUdpReadyRead);
    connect(&m_tcpServer,&QTcpServer::newConnection,this,&EcuWidget::onNewConnection);
    ui->comboBox_canBaudrate->setCurrentText("500K");
    ui->checkBox_enableCanFD->setEnabled(true);
    ui->checkBox_enableCanFD->setCheckState(Qt::Unchecked);
    ui->checkBox_enableBrs->setEnabled(false);
    ui->comboBox_canFdDataLen->setEnabled(false);
    ui->comboBox_canFdBaudrate->setEnabled(false);
    ui->labelEnableBrs->setEnabled(false);
    ui->label->setEnabled(false);
    ui->label_19->setEnabled(false);
    connect(ui->checkBox_enableCanFD,SIGNAL(clicked()),this,SLOT(on_CanfdcheckboxClicked()));
    QTimer::singleShot(50,this,[&](){adjusttableWidget_canDataColumnWidth();});
    m_timer.setTimerType(Qt::PreciseTimer);
    m_timer.setInterval(5);
    m_announceVinTimer.setTimerType(Qt::PreciseTimer);
    m_announceVinTimer.setInterval(1000);
    connect(&m_announceVinTimer,&QTimer::timeout,this,[&]()
    {
        QHostAddress targetAddress{"192.168.99.255"};
        auto ret{this->announceVin(targetAddress,13400)};
        //--m_announceTime;
        if(0==m_announceTime)
        {
            m_announceVinTimer.stop();
        }
    });
    connect(&m_timer,&QTimer::timeout,this,&EcuWidget::sendDaqData);
    m_clearLogTimer.setInterval(60*1000*60);
    connect(&m_clearLogTimer,&QTimer::timeout,this,&EcuWidget::clearCalibrationLog);
    m_clearLogTimer.start();
    on_checkBox_calibrationEnableCanFD_clicked(false);
    ui->stackedWidget->setCurrentIndex(0);
}

EcuWidget::~EcuWidget()
{
    saveSetting();
    delete mp_setting;
    delete mp_cellEdtorDialog;
    delete ui;
}

void EcuWidget::onGetNewDiagData(const QString &requestData)
{
    ui->textBrowser_canData->append("\n["+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+requestData.toUtf8());
    ui->textBrowser_canData->update();
    if(requestData.startsWith("36"))
    {
        QString tmpRequestData=requestData.mid(2);
        quint8 blockNumber=tmpRequestData.left(2).toUInt(nullptr,16);
        // 判断接收到的块序号与期望接收到的块序号作比较，如果不同返回否定应答
        if(blockNumber!=m_nextBlockNumber)
        {
            QString responseData;
            responseData.append("7f");
            responseData.append("73");
            sendResponseData(responseData);
            return;
        }
        tmpRequestData=tmpRequestData.mid(2);
        auto tmpRequestArray=QByteArray::fromHex(tmpRequestData.toLatin1());
        QFile *lastDownLoadFile=m_downLoadFileMap[m_lastDownLoadFile];
        if(!lastDownLoadFile)
        {
            return;
        }
        QDataStream stream(lastDownLoadFile);
        stream.writeRawData((char*)tmpRequestArray.data(),tmpRequestArray.size());
        quint8 checkSum=calculateChecksum(tmpRequestArray,tmpRequestArray.size());
        QString responseData;
        responseData.append("76"); // 肯定应答
        responseData.append(QString("%1").arg(blockNumber,2,16,QLatin1Char('0')));
        responseData.append(QString("%1").arg(checkSum,2,16,QLatin1Char('0')));
        sendResponseData(responseData);
        m_nextBlockNumber++;
        return;
    }
    if(requestData.startsWith("34"))
    {
        m_nextBlockNumber=1;
        QString tmpRequestData=requestData.mid(4);
        quint8 addressAndLengthIdentifier=tmpRequestData.left(2).toUInt(nullptr,16);
        quint8 memoryAddressSize=addressAndLengthIdentifier>>4;
        tmpRequestData=tmpRequestData.mid(2);
        QString memoryAddress=tmpRequestData.left(memoryAddressSize*2);
        memoryAddress=transformString(memoryAddress);
        qDebug()<<memoryAddress;
        QString dirPath=getTmpDir();
        qDebug()<<dirPath;
        QFile *downLoadFile=new QFile(QString("%1/%2.txt").arg(dirPath).arg(memoryAddress));
        if(!downLoadFile->open(QIODevice::WriteOnly))
        {
            qDebug()<<"无法打开文件:"<<downLoadFile->errorString();
            delete downLoadFile;
            return;
        }
        m_downLoadFileMap.insert(memoryAddress,downLoadFile);
        m_lastDownLoadFile=memoryAddress;
    }
    if(requestData.startsWith("37"))
    {
        if(m_downLoadFileMap.contains(m_lastDownLoadFile))
        {
            QFile *lastDownLoadFile=m_downLoadFileMap[m_lastDownLoadFile];
            if(!lastDownLoadFile)
                return;
            lastDownLoadFile->close();
            delete lastDownLoadFile;
            m_downLoadFileMap.remove(m_lastDownLoadFile);
            m_lastDownLoadFile.clear();
        }
    }
    for(auto& data:ResponseDataList)
    {
        if(!data->isEnable)
            continue;
        if(data->request==requestData)
        {
            if(data->ackDelay)
            {
                QString dlayData=QString("7f%1%78").arg(requestData.left(2),2,'0');
                sendResponseData(dlayData);
            }
            sendResponseData(data->Resonse);
        }
    }

}

void EcuWidget::enableCalibrationCanfd(const bool enable)
{

    auto canFdOptionRet{SDev_SetCanfdOption(ui->comboBox_curCanPort_2->currentText().toUtf8().data(),
                                         enable,
                                         ui->checkBox_calibrationEnableBrs->isChecked())};
    sainfo<<"wbSetCanfdOption:"<<canFdOptionRet;
    auto enableDoCanFdRet{SDev_EnableDoCanCanfd(ui->comboBox_curCanPort_2->currentText().toUtf8().data(),
                                             enable,
                                             ui->comboBox_calibrationCanFdDataLen->currentText().toUShort())};
    sainfo<<"wbEnableDoCanCanfd:"<<enableDoCanFdRet;
    setCalibrationCanfdBaudrate();
}

void EcuWidget::onGetNewCtoDiagData(const QString &requestData)
{
    bool hasUserRespose{false};
    for(auto data:CtodataList)
    {
        if(!data->isEnable)
            continue;
        if(data->request==requestData)
        {
            sendCtoResponseData(data->Resonse);
            hasUserRespose=true;
        }
    }
    if(!hasUserRespose)
    {
        if(requestData.left(2).toUpper()=="F4")
        {
            bool ok{false};
            auto byteNumer{requestData.mid(2,2).toUInt(&ok)};
            if(ok)
            {
                QString response{"ff"};
                for(uint i{0};i!=byteNumer;++i)
                {
                    response.append(QString{"%1"}.arg(i,2,16,QChar{'0'}));
                }
                sendCtoResponseData(response);
            }

        }
        else if(requestData.left(2).toUpper()=="F6"||requestData.left(2).toUpper()=="F0")
        {

            QString response{"ff"};
            sendCtoResponseData(response);
        }
    }
}

void EcuWidget::onGetNewDaqData(const QByteArray & msg)
{
    ms.clear();
    ms=msg;
    QDataStream in{msg};
    in.setByteOrder(QDataStream::LittleEndian);
    DataType cmd{};
    in>>cmd;
    switch (cmd)
    {
    case DataType::ClearDaq://d6
    {
        saveLastValue();
        m_daqEventList.clear();
        m_tmpDaqList.clear();
        m_odtNumber=0;
        if(nullptr!=m_daqTreeModel)
        {
            m_daqTreeModel->updateData();
            delete m_daqTreeModel;
            m_daqTreeModel=nullptr;
        }
        ui->treeViewDaq->setModel(nullptr);
        ui->treeViewDaq->update();
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::CreateDaq://d5
    {
        in.skipRawData(1);
        quint16 daqCount{0};
        in>>daqCount;
        ECU::DaqList daqList;
        for( quint16 i=0;i<daqCount;++i)
        {
            daqList.m_daqListNumber=i;
            m_tmpDaqList.append(daqList);
        }
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::CreateOdt://d4
    {
        in.skipRawData(1);
        quint16 targetDaqListNumber{0};
        in>>targetDaqListNumber;
        quint8 odtCount{0};
        in>>odtCount;

        ECU::DaqList *targetDaqList{nullptr};
        for(auto &daqList:m_tmpDaqList)
        {
            if(daqList.m_daqListNumber==targetDaqListNumber)
            {
                targetDaqList=&daqList;
                break;
            }
        }
        if(nullptr==targetDaqList)
            return;
        ECU::DaqOdt daqOdt;
        for(qint8 i{0};i<odtCount;++i)
        {
            daqOdt.m_daqOdtNumber=m_odtNumber;
            ++m_odtNumber;
            targetDaqList->m_odtList.append(daqOdt);
        }
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::CreateEntry://d3
    {
        in.skipRawData(1);
        quint16 daqListNumber{0};
        in>>daqListNumber;
        quint8 odtNumber{0};
        in>>odtNumber;
        quint8 odtEntriesCount{0};
        in>>odtEntriesCount;
        ECU::DaqOdt *targetDaqOdt{nullptr};
        for(auto &daqList:m_tmpDaqList)
        {
            if(daqList.m_daqListNumber==daqListNumber)
            {
                for(auto &daqOdt:daqList.m_odtList)
                {
                    if(odtNumber==daqOdt.m_daqOdtNumber)
                    {
                        targetDaqOdt=&daqOdt;
                        break;
                    }
                }
            }
        }
        if(nullptr==targetDaqOdt)
        {
            sawarn<<"nullptr==targetDaqOdt";
            return;
        }
        ECU::OdtEntry entry;
        for(quint8 i{0};i<odtEntriesCount;++i)
        {
            entry.m_odtEntryNumber=i;
            targetDaqOdt->m_odtEntryList.append(entry);
        }
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::GetDaqResolutionInfo://d9
    {
        QByteArray data;
        QDataStream out{&data,QIODevice::WriteOnly};
        out.setByteOrder(QDataStream::LittleEndian);
        out<<(quint8)0xFF;
        out<<(quint8)0x01;//GRANULARITY_ODT_ENTRY_SIZE_DAQ
        out<<(quint8)0xFF;//MAX_ODT_ENTRY_SIZE_DAQ
        out<<(quint8)0x01;//GRANULARITY_ODT_ENTRY_SIZE_STIM
        out<<(quint8)0xFF;//MAX_ODT_ENTRY_SIZE_STIM
        out<<(quint8)0x62;
        out<<(quint16)0x01;
        onSendDaqResponseData(data);
        break;
    }
    case DataType::GetDaqProcessorInfo://da
    {
        QByteArray data;
        QDataStream out{&data,QIODevice::WriteOnly};
        out.setByteOrder(QDataStream::LittleEndian);
        out<<(quint8)0xFF;
        out<<(quint8)0x93;//DAQ_PROPERTIES
        out<<(quint16)65535;//MAX_DAQ
        out<<(quint16)0x0A;//MAX_EVENT_CHANNEL
        out<<(quint8)0x00;
        out<<(quint8)0x20;
        onSendDaqResponseData(data);
        break;
    }
    case DataType::StartStopSynch://dd
    {
        quint8 mode{0};
        in>>mode;
        if(0x00==mode)
        {
            for(auto &event:m_daqEventList)
            {
                event->m_cycleTimer.stop();
            }
        }
        else
        {
            int row{0};
            for(auto &daqEvent:m_daqEventList)
            {
                daqEvent->m_row=row;
                daqEvent->m_name=QString{"DAQ Event Channel %1"}.arg(daqEvent->m_eventChannelNumber);
                ++row;
                for(auto &daqList:daqEvent->m_daqLists)
                {
                    daqList->m_row=row;
                    daqList->m_name=QString{"DAQ List %1"}.arg(daqList->m_daqListNumber);
                    ++row;
                    for(auto &daqOdt:daqList->m_odtList)
                    {
                        daqOdt.m_row=row;
                        daqOdt.m_name=QString{"ODT %1"}.arg(daqOdt.m_daqOdtNumber);
                        ++row;
                        for(auto &odtEntry:daqOdt.m_odtEntryList)
                        {
                            odtEntry.m_row=row;
                            odtEntry.m_name=QString{"ODT Entry %1"}.arg(odtEntry.m_odtEntryNumber);
                            ++row;
                        }
                    }
                }
            }
            for(auto &event:m_daqEventList)
            {
                event->m_cycleTimer.start();
            }
            if(nullptr==m_daqTreeModel)
            {
                m_daqTreeModel=new DaqTreeModel{m_daqEventList,ui->treeViewDaq};
                m_daqTreeModel->m_font=this->font();
            }
            else
            {
                delete m_daqTreeModel;
                m_daqTreeModel=new DaqTreeModel{m_daqEventList,ui->treeViewDaq};
                m_daqTreeModel->m_font=this->font();
            }
            ui->treeViewDaq->setModel(m_daqTreeModel);
            ui->treeViewDaq->expandAll();

        }
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::GetDaqClock://dc
    {
        quint32 timestamp=(QTime::currentTime().msecsSinceStartOfDay()%65535);
        QByteArray data;
        QDataStream out{&data,QIODevice::WriteOnly};
        out.setByteOrder(QDataStream::LittleEndian);
        out<<(quint8)0xFF;
        out<<(quint8)0x00;
        out<<(quint8)0x00;
        out<<(quint8)0x00;
        out<<timestamp;
        onSendDaqResponseData(data);
        break;
    }
    case DataType::StartStopDaqList://de
    {
        quint8 mode{0};//00 = stop 01 = start 02 = select
        in>>mode;
        quint16 daqListNumber{0};
        in>>daqListNumber;
        ECU::DaqList *targetDaqList{nullptr};
        for(auto &daqList:m_tmpDaqList)
        {
            if(daqList.m_daqListNumber==daqListNumber)
            {
                targetDaqList=&daqList;
                break;
            }
        }
        if(nullptr==targetDaqList)
        {
            sabug<<"nullptr==targetDaqList:"<<" mode:"<<hex<<(int)mode<<" daqListNumber:"<<(int)daqListNumber;
            return;
        }
        targetDaqList->m_start=mode;

        QByteArray data;
        QDataStream out{&data,QIODevice::WriteOnly};
        out.setByteOrder(QDataStream::LittleEndian);
        out<<(quint8)0xff;
        out<<(quint8)0x00;
        onSendDaqResponseData(data);
        break;
    }
    case DataType::SetDaqPtr://e2
    {
        in.skipRawData(1);
        in>>m_daqPtr.m_daqListNumber;
        in>>m_daqPtr.m_odtNumber;
        in>>m_daqPtr.m_odtEntryNumber;
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::WriteDaq://e1
    {
        ECU::OdtEntry *targetOdtEntry{nullptr};
        for(auto &daqList:m_tmpDaqList)
        {
            if(daqList.m_daqListNumber==m_daqPtr.m_daqListNumber)
            {
                for(auto &daqOdt:daqList.m_odtList)
                {
                    if(m_daqPtr.m_odtNumber==daqOdt.m_daqOdtNumber)
                    {
                        for(auto &odtEntry:daqOdt.m_odtEntryList)
                        {
                            if(m_daqPtr.m_odtEntryNumber==odtEntry.m_odtEntryNumber)
                            {
                                targetOdtEntry=&odtEntry;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if(nullptr==targetOdtEntry)
        {
            sawarn<<"nullptr==targetOdtEntry";
            return;
        }
        in>>targetOdtEntry->m_bitOffset;
        in>>targetOdtEntry->m_byteSize;
        in>>targetOdtEntry->m_extensionAddress;
        in>>targetOdtEntry->m_address;
        targetOdtEntry->setOdtEntryValue();
        sendDaqResponseData(0xff);
        break;
    }
    case DataType::SetDaqListMode://e0
    {
        quint8 mode{0};
        in>>mode;
        quint16 daqListNumber{0};
        in>>daqListNumber;
        quint16 eventChannelNumber{0};
        in>>eventChannelNumber;
        quint8 transmissionRatePrescaler{0};
        in>>transmissionRatePrescaler;
        quint8 daqListPriority{0};
        in>>daqListPriority;
        ECU::DaqEvent *targetEvent{nullptr};
        for(auto &daqEvent:m_daqEventList)
        {
            if(daqEvent->m_eventChannelNumber==eventChannelNumber)
            {
                targetEvent=daqEvent.get();
                break;
            }
        }
        if(nullptr==targetEvent)
        {
            PDaqEvent event(new ECU::DaqEvent);
            event->m_eventChannelNumber=eventChannelNumber;
            m_daqEventList.append(event);
            targetEvent=event.get();
            connect(targetEvent,&ECU::DaqEvent::sigCycleTimerOut,this,&EcuWidget::onSendDaqResponseData);
        }
        ECU::DaqList *targetDaqList{nullptr};
        for(auto &daqList:m_tmpDaqList)
        {
            if(daqList.m_daqListNumber==daqListNumber)
            {
                targetDaqList=&daqList;
                break;
            }
        }
        if(nullptr==targetDaqList)
            return;
        targetDaqList->m_daqListPriority=daqListPriority;
        targetDaqList->m_mode=mode;
        targetEvent->m_daqLists.append(targetDaqList);
        sendDaqResponseData(0xff);
        break;
    }
    }
}

void EcuWidget::onSigGetCalibrationCanData(const quint32 &msgId,const QByteArray &data)
{
    if(msgId!=m_rxId)
    {
        //        QString hexString=data.toHex();//用qbytearray
        //        auto pre{QString{"(Wrong ID:0x%1)"}.arg(QString::number(msgId,16))};
        //        hexString.prepend(pre);
        //        showLogOnUi(hexString,true);
        return ;
    }
    QString hexString=data.toHex();//用qbytearray
    showLogOnUi(hexString,true);
    onGetNewDaqData(data);
    onGetNewCtoDiagData(hexString);
}

void EcuWidget::sendDaqData()
{
    ++m_responseValue;
    auto responseStr{QString::number(m_responseValue,16)};
    if(responseStr.length()%2!=0)
    {
        responseStr.prepend('0');
    }
    QString targetStr;
    while (responseStr.length()>0)
    {
        targetStr.append(responseStr.right(2));
        responseStr.chop(2);
    }
    while(targetStr.length()<8)
    {
        targetStr.append('0');
    }
    QString trueResponse{"00b5b8"};
    trueResponse.append(targetStr);
    sendCtoResponseData(trueResponse);
}

void EcuWidget::clearCalibrationLog()
{
    ui->textBrowser_canData_4->clear();
    ui->textBrowser_canData->clear();
}

void EcuWidget::onGetNewLinDiagData(const QString &requestData)
{
    if(requestData.startsWith("36"))
    {
        qDebug()<<requestData.size();
        QString tmpRequestData=requestData.mid(2);
        quint8 blockNumber=tmpRequestData.leftRef(2).toUInt(nullptr,16);
        qDebug()<<"blockNumber"<<blockNumber;
        // 判断接收到的块序号与期望接收到的块序号作比较，如果不同返回否定应答
        if(blockNumber!=m_nextBlockNumber)
        {
            QString responseData;
            responseData.append("7f");
            responseData.append("73");
            sendLinResponseData(responseData);
            return;
        }
        tmpRequestData=tmpRequestData.mid(2);
        auto tmpRequestArray=QByteArray::fromHex(tmpRequestData.toLatin1());
        QFile *lastDownLoadFile=m_downLoadFileMap[m_lastDownLoadFile];
        if(!lastDownLoadFile)
        {
            return;
        }
        QDataStream stream(lastDownLoadFile);
        stream.writeRawData((char*)tmpRequestArray.data(),tmpRequestArray.size());
        quint8 checkSum=calculateChecksum(tmpRequestArray,tmpRequestArray.size());
        QString responseData;
        responseData.append("76"); // 肯定应答
        responseData.append(QString("%1").arg(blockNumber,2,16,QLatin1Char('0')));
        responseData.append(QString("%1").arg(checkSum,2,16,QLatin1Char('0')));
        sendLinResponseData(responseData);
        qDebug()<<"responseData"<<responseData;
        m_nextBlockNumber++;
        return;
    }
    if(requestData.startsWith("34"))
    {
        m_nextBlockNumber=1;
        QString tmpRequestData=requestData.mid(4);
        quint8 addressAndLengthIdentifier=tmpRequestData.leftRef(2).toUInt(nullptr,16);
        quint8 memoryAddressSize=addressAndLengthIdentifier>>4;
        tmpRequestData=tmpRequestData.mid(2);
        QString memoryAddress=tmpRequestData.left(memoryAddressSize*2);
        memoryAddress=transformString(memoryAddress);
        qDebug()<<memoryAddress;
        QString dirPath=getTmpDir();
        QFile *downLoadFile=new QFile(QString("%1/%2.txt").arg(dirPath).arg(memoryAddress));
        if(!downLoadFile->open(QIODevice::WriteOnly))
        {
            qDebug()<<"无法打开文件:"<<downLoadFile->errorString();
            delete downLoadFile;
            return;
        }
        m_downLoadFileMap.insert(memoryAddress,downLoadFile);
        m_lastDownLoadFile=memoryAddress;
    }
    if(requestData.startsWith("37"))
    {
        if(m_downLoadFileMap.contains(m_lastDownLoadFile))
        {
            QFile *lastDownLoadFile=m_downLoadFileMap[m_lastDownLoadFile];
            if(!lastDownLoadFile)
                return;
            lastDownLoadFile->close();
            delete lastDownLoadFile;
            m_downLoadFileMap.remove(m_lastDownLoadFile);
            m_lastDownLoadFile.clear();
        }
    }
    for(auto& data:ResponseDataList)
    {
        if(!data->isEnable)
            continue;
        if(data->request==requestData)
        {
            ui->textBrowser_canData->append("\n["+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+requestData.toUtf8());
            if(data->ackDelay)
            {
                QString dlayData=QString("7f%1%78").arg(requestData.left(2),2,'0');
                sendLinResponseData(dlayData);
            }
            sendLinResponseData(data->Resonse);
        }
    }

}

void EcuWidget::initUi()
{
    ui->tableWidget_CalibrationcanData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->treeViewDaq->header()->setSectionResizeMode(QHeaderView::Stretch);
    mp_cellEdtorDialog->setFont(this->font());
    ui->comboBox_curIP->addItems(getAvailableIP());
    setLineEditValidator(ui->lineEdit_sourceAddress);
    setLineEditValidator(ui->lineEdit_targetAddress);
    setLineEditValidator(ui->lineEdit_eid);
    setLineEditValidator(ui->lineEdit_gid);
    setLineEditValidator(ui->lineEdit_furtherAction);
    ui->gridLayout_3->addWidget(ui->labelA2lFilePath,2,1,1,2);
}

void EcuWidget::initConnect()
{
    connect(this,&EcuWidget::sigGetLinData,this,&EcuWidget::onGetNewLinDiagData);
    connect(this,&EcuWidget::sigGetCanData,this,&EcuWidget::onGetNewDiagData);
    connect(this,&EcuWidget::sigGetCalibrationCanData,this,&EcuWidget::onSigGetCalibrationCanData);
    connect(this,&EcuWidget::sigChNamesChanged,this,&EcuWidget::onChNamesChanged);
}

void EcuWidget::setLineEditValidator(QLineEdit *lineEdit)
{
    if(lineEdit==nullptr)
        return;
    QRegExp hexRegExp("[0-9a-fA-F]+"); //十六进制数正则表达式
    QRegExpValidator *hexValidator = new QRegExpValidator(hexRegExp, lineEdit);
    lineEdit->setValidator(hexValidator);
}

void EcuWidget::loadSetting()
{
    int sz=mp_setting->beginReadArray("ResponseDataArray");
    for(int i=0;i<sz;i++)
    {
        mp_setting->setArrayIndex(i);
        ResponseTableData* dt=new ResponseTableData;
        dt->Resonse=mp_setting->value("Response").toString();
        dt->request=mp_setting->value("Request").toString();
        dt->isEnable=mp_setting->value("Enable").toBool();
        ResponseDataList<<dt;
    }
    mp_setting->endArray();

    ui->tableWidget_canData->blockSignals(true);
    for(auto data:ResponseDataList)
    {
        addNewDoipLine(data);
    }
    ui->tableWidget_canData->blockSignals(false);

    auto requestID{mp_setting->value("requestID",2).toString()};
    ui->lineEdit_canRequestID->setText(requestID);
    auto responseID{mp_setting->value("responseID",1).toString()};
    ui->lineEdit_canResponseID->setText(responseID);

    auto requestID0{mp_setting->value("caliRequestID",2).toString()};
    ui->lineEdit_canRequestID_2->setText(requestID0);
    auto responseID0{mp_setting->value("caliResponseID",1).toString()};
    ui->lineEdit_canResponseID_2->setText(responseID0);

    auto enableCanFD{mp_setting->value("enableCanFD",false).toBool()};
    ui->checkBox_enableCanFD->setChecked(enableCanFD);
    auto enableBrs{mp_setting->value("enableBrs",false).toBool()};
    ui->checkBox_enableBrs->setChecked(enableBrs);

    auto frameLen{mp_setting->value("frameLen","8").toString()};
    ui->comboBox_canFdDataLen->setCurrentText(frameLen);
    auto canExtdID{mp_setting->value("canExtdID","4").toString()};
    ui->lineEdit_extdID->setText(canExtdID);

    auto enableExtdID{mp_setting->value("enableExtdID",false).toBool()};
    ui->checkBox_extdID->setChecked(enableExtdID);

    auto canRespExtdID{mp_setting->value("canRespExtdID","3").toString()};
    ui->lineEdit_respExtdID->setText(canRespExtdID);
    auto enableRespExtdID{mp_setting->value("enableRespExtdID",false).toBool()};
    ui->checkBox_respExtdID->setChecked(enableRespExtdID);
    auto enableCanPadding{mp_setting->value("enableCanPadding",false).toBool()};
    ui->checkBox_canPadding->setChecked(enableCanPadding);
    auto enableCanFlowPadding{mp_setting->value("enableCanFlowPadding",false).toBool()};
    ui->checkBox_canFlowPadding->setChecked(enableCanFlowPadding);

    auto canPadding{mp_setting->value("canPadding","FF").toString()};
    ui->lineEdit_canPadding->setText(canPadding);
    auto canFlowPadding{mp_setting->value("canFlowPadding","FF").toString()};
    ui->lineEdit_canFlowPadding->setText(canFlowPadding);
    auto canBlockSize{mp_setting->value("canBlockSize","32").toString()};
    ui->lineEdit_blockSize->setText(canBlockSize);
    auto canSTmin{mp_setting->value("canSTmin","DD").toString()};
    ui->lineEdit_STmin->setText(canSTmin);

    //lin

    auto linPadding{mp_setting->value("linPadding","FF").toString()};
    ui->lineEdit_linPadding->setText(linPadding);
    auto linSTmin{mp_setting->value("linSTmin","DD").toString()};
    ui->lineEdit_linSTmin->setText(linSTmin);
    auto slaveNad{mp_setting->value("slaveNad","01").toString()};
    ui->lineEdit_slaveNad->setText(slaveNad);
    auto enableLinPadding{mp_setting->value("enableLinPadding",false).toBool()};
    ui->checkBox_linPadding->setChecked(enableLinPadding);

    auto linBaudrate{mp_setting->value("linBaudrate","19200").toString()};
    ui->lineEdit_linBaudrate->setText(linBaudrate);

    auto curLinPort{mp_setting->value("curLinPort","LIN3").toString()};
    ui->comboBox_curLinPort->setCurrentText(curLinPort);
    m_a2lFileFullName=mp_setting->value("m_a2lFileFullName").toString();
    //ip
    auto ipID{mp_setting->value("m_ipResponseDataHashID").toStringList()};
    auto ipData{mp_setting->value("m_ipResponseDataHashData").toStringList()};
    ui->lineEdit_sourceAddress->setText(mp_setting->value("sourceAddress","0002").toString());
    ui->lineEdit_targetAddress->setText(mp_setting->value("targetAddress","0001").toString());
    //Calibration

    int sp=mp_setting->beginReadArray("CTODataArray");
    for(int i=0;i<sp;i++)
    {
        mp_setting->setArrayIndex(i);
        CTOTableData* ct=new CTOTableData;
        ct->Resonse=mp_setting->value("Response").toString();
        ct->request=mp_setting->value("Request").toString();
        ct->isEnable=mp_setting->value("Enable").toBool();
        CtodataList<<ct;
    }
    mp_setting->endArray();

    ui->tableWidget_CalibrationcanData->blockSignals(true);
    for(auto data:CtodataList)
    {
        ui->tableWidget_CalibrationcanData->insertRow(ui->tableWidget_CalibrationcanData->rowCount());
        auto column0item{new QTableWidgetItem{data->request}};
        ui->tableWidget_CalibrationcanData->setItem(ui->tableWidget_CalibrationcanData->rowCount()-1,0,column0item);
        auto column1item{new QTableWidgetItem{data->Resonse}};
        ui->tableWidget_CalibrationcanData->setItem(ui->tableWidget_CalibrationcanData->rowCount()-1,1,column1item);


        QCheckBox *checkBox = new QCheckBox;
        checkBox->setChecked(data->isEnable);
        // 创建一个QWidget作为单元格的容器，并设置布局
        QWidget *checkBoxContainer = new QWidget();
        QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
        checkBoxLayout->addWidget(checkBox);
        checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
        checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
        checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

        checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
        ui->tableWidget_CalibrationcanData->setCellWidget(ui->tableWidget_CalibrationcanData->rowCount()-1, 2, checkBoxContainer);

        connect(checkBox, &QCheckBox::clicked, this, [=]()
        {
            bool isChecked = checkBox->isChecked();
            data->isEnable=isChecked;
            column0item->setFlags(isChecked?column0item->flags() | Qt::ItemIsEnabled : column0item->flags() & ~Qt::ItemIsEnabled);
            column0item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
            column1item->setFlags(isChecked?column1item->flags() | Qt::ItemIsEnabled : column1item->flags() & ~Qt::ItemIsEnabled);
            column1item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
        });
    }
    ui->tableWidget_CalibrationcanData->blockSignals(false);

}

void EcuWidget::saveSetting()
{
    mp_setting->setValue("requestID",ui->lineEdit_canRequestID->text());
    mp_setting->setValue("responseID",ui->lineEdit_canResponseID->text());
    mp_setting->setValue("caliRequestID",ui->lineEdit_canRequestID_2->text());
    mp_setting->setValue("caliResponseID",ui->lineEdit_canResponseID_2->text());
    mp_setting->setValue("enableCanFD",ui->checkBox_enableCanFD->isChecked());
    mp_setting->setValue("enableBrs",ui->checkBox_enableBrs->isChecked());
    mp_setting->setValue("frameLen",ui->comboBox_canFdDataLen->currentText());
    mp_setting->setValue("canExtdID",ui->lineEdit_extdID->text());
    mp_setting->setValue("enableExtdID",ui->checkBox_extdID->isChecked());
    mp_setting->setValue("canRespExtdID",ui->lineEdit_respExtdID->text());
    mp_setting->setValue("enableRespExtdID",ui->checkBox_respExtdID->isChecked());
    mp_setting->setValue("enableCanPadding",ui->checkBox_canPadding->isChecked());
    mp_setting->setValue("enableCanFlowPadding",ui->checkBox_canFlowPadding->isChecked());
    mp_setting->setValue("canPadding",ui->lineEdit_canPadding->text());
    mp_setting->setValue("canFlowPadding",ui->lineEdit_canFlowPadding->text());
    mp_setting->setValue("canBlockSize",ui->lineEdit_blockSize->text());
    mp_setting->setValue("canSTmin",ui->lineEdit_STmin->text());
    mp_setting->setValue("sourceAddress",ui->lineEdit_sourceAddress->text());
    mp_setting->setValue("targetAddress",ui->lineEdit_targetAddress->text());
    mp_setting->setValue("m_a2lFileFullName",m_a2lFileFullName);
    mp_setting->beginWriteArray("ResponseDataArray");
    for(int i=0;i<ResponseDataList.size();i++)
    {
        mp_setting->setArrayIndex(i);
        mp_setting->setValue("Request",ResponseDataList.at(i)->request);
        mp_setting->setValue("Response",ResponseDataList.at(i)->Resonse);
        mp_setting->setValue("Enable",ResponseDataList.at(i)->isEnable);
    }
    mp_setting->endArray();

    mp_setting->setValue("linBaudrate",ui->lineEdit_linBaudrate->text());
    mp_setting->setValue("slaveNad",ui->lineEdit_slaveNad->text());
    mp_setting->setValue("curLinPort",ui->comboBox_curLinPort->currentText());

    mp_setting->beginWriteArray("CTODataArray");
    for(int i=0;i<CtodataList.size();i++)
    {
        mp_setting->setArrayIndex(i);
        mp_setting->setValue("Request",CtodataList.at(i)->request);
        mp_setting->setValue("Response",CtodataList.at(i)->Resonse);
        mp_setting->setValue("Enable",CtodataList.at(i)->isEnable);
    }
    mp_setting->endArray();
}

void EcuWidget::initDevice()
{
    SDev_SetChnsChangeCallBackOBj([&](const char* nameList)
    {
        QString nameListStr{nameList};
        emit sigChNamesChanged(nameListStr);
    });
}

void EcuWidget::recvDoCanDataCallBack(const c_uint8_t* data, c_uint16_t dataLen,int err)
{
    QByteArray byteArray{(char*)data,dataLen};
    QString str(byteArray.toHex());
    emit sigGetCanData(str);
}

void EcuWidget::adjusttableWidget_canDataColumnWidth()
{
    int totalWidth = this->ui->tableWidget_canData->viewport()->width();
    float proportions[] = {0.30f, 0.06f,0.35f, 0.06f,0.06f,0.1f,0.06f}; // 列宽比例
    for (int i = 0; i < this->ui->tableWidget_canData->columnCount(); ++i)
    {
        int columnWidth = static_cast<int>(totalWidth * proportions[i]);
        this->ui->tableWidget_canData->setColumnWidth(i, columnWidth);
    }
}

void EcuWidget::addNewDoipLine(ResponseTableData *data)
{
    ui->tableWidget_canData->blockSignals(true);
    ui->tableWidget_canData->insertRow(ui->tableWidget_canData->rowCount());
    auto column0item=new QTableWidgetItem{data->request};
    column0item->setToolTip(RequestMappingModel::m_mapping.value(data->request));
    ui->tableWidget_canData->setItem(ui->tableWidget_canData->rowCount()-1,0,column0item);
    auto column1Widget{new RequestWidget};
    column1Widget->setRequestData(data->request);
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1,1,column1Widget);
    connect(column1Widget,&RequestWidget::sigRequestDataChanged,this,[column0item](const QPair<QString, QString> &data)
    {
        column0item->setText(data.first);
        column0item->setToolTip(data.second);
    });
    auto column2item=new QTableWidgetItem{data->Resonse};

    column2item->setToolTip(findSecondFromPairList(data->Resonse,ResponseMappingModel::m_mapping.values(data->request)));
    ui->tableWidget_canData->setItem(ui->tableWidget_canData->rowCount()-1,2,column2item);
    auto column3Wdiget{new ResponseWidget};
    column3Wdiget->setResponseData(data->Resonse);
    column3Wdiget->setRequestDataItem(column0item);
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1,3,column3Wdiget);
    connect(column3Wdiget,&ResponseWidget::sigResponseDataChanged,this,[column2item](const QPair<QString, QString> &data)
    {
        column2item->setText(data.first);
        column2item->setToolTip(data.second);
    });

    //添加使能回复 0x7f xx 78的功能
    QCheckBox *dleay = new QCheckBox;
    dleay->setChecked(data->ackDelay);
    // 创建一个QWidget作为单元格的容器，并设置布局
    QWidget *dlContanner = new QWidget();
    QHBoxLayout *dlayBoxLayout = new QHBoxLayout(dlContanner);
    dlayBoxLayout->addWidget(dleay);
    dlayBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
    dlayBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
    dlayBoxLayout->setSpacing(0); // 移除布局中的控件间距

    dlContanner->setLayout(dlayBoxLayout); // 应用布局
    ui->tableWidget_canData->scrollToBottom();
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1, 4, dlContanner);

    connect(dleay, &QCheckBox::clicked, this, [=]()
    {
        bool isChecked = dleay->isChecked();
        data->ackDelay=isChecked;
    });

    auto selectFileBtn{new QPushButton{tr("打开文件")}};
    connect(selectFileBtn,&QPushButton::clicked,this,&EcuWidget::onLoadResponseFromFile);
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1,5,selectFileBtn);

    QCheckBox *checkBox = new QCheckBox;
    checkBox->setChecked(data->isEnable);
    // 创建一个QWidget作为单元格的容器，并设置布局
    QWidget *checkBoxContainer = new QWidget();
    QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
    checkBoxLayout->addWidget(checkBox);
    checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
    checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
    checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

    checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
    ui->tableWidget_canData->scrollToBottom();
    ui->tableWidget_canData->setCellWidget(ui->tableWidget_canData->rowCount()-1, 6, checkBoxContainer);

    connect(checkBox, &QCheckBox::clicked, this, [=]()
    {
        bool isChecked = checkBox->isChecked();
        data->isEnable=isChecked;
        selectFileBtn->setEnabled(isChecked);//设置文件选择按钮状态
    });
    ui->tableWidget_canData->blockSignals(false);
}

QString EcuWidget::findSecondFromPairList(const QString &key, const QList<QPair<QString, QString> > &pairList)
{
    for(auto const &pair:pairList)
    {
        if(key==pair.first)
        {
            return pair.second;
        }
    }
    return "";
}

void EcuWidget::resizeEvent(QResizeEvent *event)
{
    adjusttableWidget_canDataColumnWidth();
    QWidget::resizeEvent(event);
}

void EcuWidget::sendDaqResponseData(const quint8 &command, const QByteArray &data)
{
    QByteArray data0;
    QDataStream out{&data0,QIODevice::WriteOnly};
    out.setByteOrder(QDataStream::LittleEndian);
    out<<command;
    onSendDaqResponseData(data0);
}

void EcuWidget::saveLastValue()
{
    for(auto &daqList:m_tmpDaqList)
    {
        for(auto &daqOdt:daqList.m_odtList)
        {
            for(auto &odtEntry:daqOdt.m_odtEntryList)
            {
                m_historyValue[odtEntry.m_address]=odtEntry.m_odtEntryValue;
            }
        }
    }
}

void EcuWidget::findTableWidget(QTableWidget *tableWidget, const QString &key)
{
    if(key.isEmpty())
    {
        for(int i{0};i!=tableWidget->rowCount();++i)
        {
            tableWidget->showRow(i);
        }
        return;
    }
    auto &&items{tableWidget->findItems(key,Qt::MatchStartsWith)};
    for(int i{0};i!=tableWidget->rowCount();++i)
    {
        tableWidget->hideRow(i);
    }
    foreach(auto &item,items)
    {
        tableWidget->showRow(item->row());
    }
}

void EcuWidget::onSendDaqResponseData(const QByteArray &resp)
{
    if(resp.isEmpty())
    {
        sawarn<<"data empty.";
        return;
    }
    int ret= SDev_SendCanDataMsg(ui->comboBox_curCanPort_2->currentText().toUtf8().data(),
                              ui->lineEdit_canRequestID_2->text().toUInt(nullptr,16),
                              (c_uint8_t*)resp.data(),
                              resp.size(),
                              false);
    //    if(ret!=SUCCESS)
    //    {
    //        ui->textBrowser_canData_4->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+resp.toHex()+'\n');
    //        ui->textBrowser_canData_4->update();
    //    }
}

bool EcuWidget::isValidDoipProtocolVersion(const QByteArray &wholeFrame,QPointer<QTcpSocket> &tcpSocket)
{
    if(wholeFrame[0]!=~wholeFrame[1]||!isSupportedProtocolVersion(wholeFrame[0]))
    {
        headerNegativeResponse(tcpSocket,"00");
        return false;
    }
    return true;
}

bool EcuWidget::isSupportedProtocolVersion(const quint8 &protocolVersion)
{
    return m_validProtocolVersionList.contains(protocolVersion);
}

void EcuWidget::headerNegativeResponse(QPointer<QTcpSocket> &tcpSocket,const QString &nackCode)
{
    auto processedNackCode{nackCode};
    processedNackCode=processedNackCode.remove("0x",Qt::CaseInsensitive);
    if(processedNackCode.length()<2)
    {
        processedNackCode.prepend('0');
    }
    QByteArray response{QByteArray::fromHex(QString{"02fd 0000 00000001 %1"}.arg(processedNackCode).remove(' ').toUtf8())};//version使用默认值
    ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
    tcpSocket->write(response.data(),response.length());
    if(processedNackCode=="00"||processedNackCode=="04")
    {
        tcpSocket->close();
    }
    sawarn<<"Wrong protocol header.";
}

bool EcuWidget::isPayloadLengthRight(const qint32 &length, const QByteArray &payload) const
{
    return payload.length()==length;
}

bool EcuWidget::announceVin(const QHostAddress &targetAddr, const int &targetPort)
{
    auto response{QByteArray::fromHex("02fd000400000020")};
    auto vin{ui->textEdit_vin->toPlainText()};
    vin.remove('\n');
    response.append(vin);
    response.append(QByteArray::fromHex(ui->lineEdit_sourceAddress->text().toUtf8()));
    response.append(QByteArray::fromHex(ui->lineEdit_eid->text().toUtf8()));
    response.append(QByteArray::fromHex(ui->lineEdit_gid->text().toUtf8()));
    response.append(QByteArray::fromHex(ui->lineEdit_furtherAction->text().toUtf8()));
    auto sendNum{m_udpSocket.writeDatagram(response,targetAddr,targetPort)};
    if(sendNum==response.length())
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        return true;
    }
    return false;
}

bool EcuWidget::broadInfo(const QHostAddress &targetAddr, const int &targetPort)
{
    auto response{QByteArray::fromHex("ffffff010000000cff01061f0306010001000000")};
    auto sendNum{m_udpSocket.writeDatagram(response,targetAddr,targetPort)};
    if(sendNum==response.length())
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        return true;
    }
    return false;
}

void EcuWidget::recvDoLinDataCallBack(const c_uint8_t *data, c_uint16_t dataLen, int error)
{
    QByteArray byteArray{(char*)data,dataLen};
    emit sigGetLinData(byteArray.toHex());
}

void EcuWidget::onIdChanged()
{
    if(ui->lineEdit_canRequestID->text().isEmpty()||ui->lineEdit_canResponseID->text().isEmpty())
    {
        sawarn<<"ID empty.";
        return;
    }
    bool requestOK{false};
    bool responseOK{false};

    auto requestID{ui->lineEdit_canRequestID->text().toUInt(&requestOK,16)};
    auto responseID{ui->lineEdit_canResponseID->text().toUInt(&responseOK,16)};
    if(!(requestOK&&responseOK))
    {
        sawarn<<"Invalide ID.";
        return;
    }

    auto setDoCanIdRet{SDev_SetDoCanIds(ui->comboBox_curCanPort->currentText().toUtf8().data(),requestID,responseID)};
    sainfo<<"wbSetDoCanIds:"<<setDoCanIdRet;
}

void EcuWidget::sendResponseData(const QString &resp)
{
    if(resp.isEmpty())
    {
        sawarn<<"data empty.";
        return;
    }
    QByteArray tx=QByteArray::fromHex(resp.toUtf8());
    if(tx.isEmpty())
    {
        sawarn<<"converting QString to QBtyeArray failed.";
    }
    int ret=SDev_SendDoCanData(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                            (c_uint8_t*)tx.data(),
                            tx.size(),
                            ui->checkBox_enableBrs->isChecked());
    sainfo<<"wbSendDoCanData:"<<ret;
    if(ret==SUCCESS)
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex());
        ui->textBrowser_canData->update();
    }else
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex()+QString("---fail:%1").arg(ret));
        ui->textBrowser_canData->update();
    }

}

void EcuWidget::sendCtoResponseData(const QString &resp)
{
    if(resp.isEmpty())
    {
        sawarn<<"data empty.";
        return;
    }
    QByteArray tx=QByteArray::fromHex(resp.toUtf8());
    if(tx.isEmpty())
    {
        sawarn<<"converting QString to QBtyeArray failed.";
    }
    int ret= SDev_SendCanDataMsg(ui->comboBox_curCanPort_2->currentText().toUtf8().data(),
                              ui->lineEdit_canRequestID_2->text().toUInt(nullptr,16),
                              (c_uint8_t*)tx.data(),
                              tx.size(),
                              false);
    //sainfo<<"wbSendCanDataMsg:"<<ret;
    if(ret==SUCCESS)
    {
        ui->textBrowser_canData_4->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex()+'\n');
        ui->textBrowser_canData_4->update();
    }
}

void EcuWidget::sendLinResponseData(const QString &resp)
{
    if(resp.isEmpty())
    {
        sawarn<<"data empty.";
        return;
    }
    QByteArray tx=QByteArray::fromHex(resp.toUtf8());
    if(tx.isEmpty())
    {
        sawarn<<"converting QString to QBtyeArray failed.";
    }
    auto &&linPort{ui->comboBox_curLinPort->currentText().toUtf8()};
    int ret{SDev_SendDoLinData(linPort.data(),
                            (c_uint8_t*)tx.data(),
                            tx.length(),
                            2000)};
    sabug<<"wbSendDoLinData:"<<ret;
    if(ret==SUCCESS)
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex());
        ui->textBrowser_canData->update();
    }
    else
    {
        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+tx.toHex()+QString("----fail:%1").arg(ret));
        ui->textBrowser_canData->update();
    }
}

void EcuWidget::onChNamesChanged(const QString &nameList)
{
    QString portNamesStr{nameList};
    if(portNamesStr.isEmpty())
    {
        sawarn<<"no avaliable port";
        return;
    }
    ui->comboBox_curCanPort->clear();
    ui->comboBox_curCanPort_2->clear();
    ui->comboBox_curLinPort->clear();

    auto portNameList{portNamesStr.split(',')};
    foreach(const auto& port,portNameList)
    {
        if(port[0]=='c'||port[0]=='C')
        {
            ui->comboBox_curCanPort->addItem(port);
            ui->comboBox_curCanPort_2->addItem(port);
            continue;
        }
        if(port[0]=='l'||port[0]=='L')
        {
            ui->comboBox_curLinPort->addItem(port);
        }
    }
    ui->comboBox_curCanPort->setCurrentIndex(0);
    ui->comboBox_curCanPort_2->setCurrentIndex(0);
    ui->comboBox_curLinPort->setCurrentIndex(0);
}

void EcuWidget::on_pushButton_addNewCanResponse_clicked()
{
    auto data=new ResponseTableData;
    ResponseDataList.append(data);
    addNewDoipLine(data);
}

void EcuWidget::on_pushButton_addNewCanResponse_2_clicked()
{
    ui->tableWidget_CalibrationcanData->insertRow(ui->tableWidget_CalibrationcanData->rowCount());
    auto data=new CTOTableData;
    CtodataList.append(data);

    auto column0item{new QTableWidgetItem{data->request}};
    ui->tableWidget_CalibrationcanData->setItem(ui->tableWidget_CalibrationcanData->rowCount()-1,0,column0item);
    auto column1item{new QTableWidgetItem{data->Resonse}};
    ui->tableWidget_CalibrationcanData->setItem(ui->tableWidget_CalibrationcanData->rowCount()-1,1,column1item);

    QCheckBox *checkBox = new QCheckBox;
    checkBox->setChecked(data->isEnable);
    // 创建一个QWidget作为单元格的容器，并设置布局
    QWidget *checkBoxContainer = new QWidget();
    QHBoxLayout *checkBoxLayout = new QHBoxLayout(checkBoxContainer);
    checkBoxLayout->addWidget(checkBox);
    checkBoxLayout->setAlignment(Qt::AlignCenter); // 水平和垂直居中对齐
    checkBoxLayout->setContentsMargins(0, 0, 0, 0); // 移除边距
    checkBoxLayout->setSpacing(0); // 移除布局中的控件间距

    checkBoxContainer->setLayout(checkBoxLayout); // 应用布局
    ui->tableWidget_CalibrationcanData->setCellWidget(ui->tableWidget_CalibrationcanData->rowCount()-1, 2, checkBoxContainer);
    connect(checkBox, &QCheckBox::clicked, this, [=](){
        bool isChecked = checkBox->isChecked();
        data->isEnable=isChecked;
        column0item->setFlags(isChecked?column0item->flags() | Qt::ItemIsEnabled : column0item->flags() & ~Qt::ItemIsEnabled);
        column0item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
        column1item->setFlags(isChecked?column1item->flags() | Qt::ItemIsEnabled : column1item->flags() & ~Qt::ItemIsEnabled);
        column1item->setForeground(isChecked ? QBrush(Qt::black) : QBrush(Qt::gray));
    });
}

void EcuWidget::on_tableWidget_canData_customContextMenuRequested(const QPoint &pos)
{
    auto item{ui->tableWidget_canData->itemAt(pos)};
    if(item==nullptr)
    {
        return;
    }
    QMenu menu{ui->tableWidget_canData};
    auto removeItemAction{new QAction{tr("Delete Selected"),ui->tableWidget_canData}};
    menu.addAction(removeItemAction);
    connect(removeItemAction,&QAction::triggered,[&]()
    {
        removeTableWidgetCanDataSelectedRows();
    });

    auto editItemAction{new QAction{tr("Edit"),ui->tableWidget_canData}};
    menu.addAction(editItemAction);
    connect(editItemAction,&QAction::triggered,[&](){
        on_tableWidget_canData_cellDoubleClicke(item->row(),item->column());
    });

    menu.exec(QCursor::pos());
}

void EcuWidget::on_tableWidget_CalibrationcanData_customContextMenuRequested(const QPoint &pos)
{
    auto item{ui->tableWidget_CalibrationcanData->itemAt(pos)};
    if(item==nullptr)
    {
        return;
    }
    QMenu menu{ui->tableWidget_CalibrationcanData};
    auto removeItemAction{new QAction{tr("Delete row"),ui->tableWidget_CalibrationcanData}};
    menu.addAction(removeItemAction);
    connect(removeItemAction,&QAction::triggered,[&](){
        QString key=ui->tableWidget_CalibrationcanData->item(item->row(),0)->text();
        CtodataList.removeAt(item->row());
        ui->tableWidget_CalibrationcanData->removeRow(item->row());
    });

    auto editItemAction{new QAction{tr("Edit"),ui->tableWidget_CalibrationcanData}};
    menu.addAction(editItemAction);
    connect(editItemAction,&QAction::triggered,[&](){
        on_tableWidget_CalibrationcanData_cellDoubleClicke(item->row(),item->column());
    });

    menu.exec(QCursor::pos());
}

void EcuWidget::on_tableWidget_canData_cellChanged(int row, int column)
{
    auto item=ui->tableWidget_canData->item(row,column);
    if(!item)
        return;
    switch ((UdsTableColumn)column)
    {
    case UdsTableColumn::RequestData:
    {
        ResponseDataList.at(row)->request=item->text();
        auto &&hasValidRespose{ResponseMappingModel::m_mapping.contains(item->text())};
        ui->tableWidget_canData->cellWidget(row,(int)UdsTableColumn::SelectResponseData)->setEnabled(hasValidRespose);
        break;
    }
    case UdsTableColumn::ResponseData:
    {

        ResponseDataList.at(row)->Resonse=item->text();
        break;
    }
    case UdsTableColumn::Enable:
    {
        QWidget *cellWidget = ui->tableWidget_canData->cellWidget(row, 3); // 获取第4列的控件
        QCheckBox* box=cellWidget->findChild<QCheckBox*>();
        if(box)
            ResponseDataList.at(row)->isEnable=box->checkState();
        break;
    }
    default:
        break;
    }
}

void EcuWidget::on_pushButton_clearRecv_clicked()
{
    ui->textBrowser_canData->clear();
}

void EcuWidget::onLoadResponseFromFile()
{
    auto curRow{ui->tableWidget_canData->currentRow()};
    auto filePath{QFileDialog::getOpenFileName(this,tr("Select CAN response file."),QDir::currentPath())};
    if(filePath.isEmpty())
        return;
    QFileInfo info{filePath};
    QDir::setCurrent(info.path());

    QFile responseFile{filePath};
    if(!responseFile.open(QIODevice::ReadOnly))
    {
        QMessageBox::warning(this,tr("Warning!"),tr("Open file %1 failed！！！").arg(info.fileName()));
    }

    QString fileContent{responseFile.readAll()};
    responseFile.close();
    fileContent.remove("\r\n");
    ui->tableWidget_canData->item(curRow,1)->setText(fileContent);
}

void EcuWidget::on_tableWidget_canData_cellDoubleClicke(int row, int column)
{
    if(mp_cellEdtorDialog==nullptr)
    {
        sawarn<<"dialog null.";
        return;
    }
    mp_cellEdtorDialog->setContent(ui->tableWidget_canData->item(row,column)->text());
    mp_cellEdtorDialog->setWindowTitle(tr("Cell(%1:%2)").arg(row).arg(column));
    auto ret{mp_cellEdtorDialog->exec()};
    if(ret==QDialog::Accepted)
    {
        ui->tableWidget_canData->item(row,column)->setText(mp_cellEdtorDialog->getContent());
    }

}

void EcuWidget::on_tableWidget_CalibrationcanData_cellDoubleClicke(int row, int column)
{
    if(mp_cellEdtorDialog==nullptr)
    {
        sawarn<<"dialog null.";
        return;
    }
    mp_cellEdtorDialog->setContent(ui->tableWidget_CalibrationcanData->item(row,column)->text());
    mp_cellEdtorDialog->setWindowTitle(tr("Cell(%1:%2)").arg(row).arg(column));
    auto ret{mp_cellEdtorDialog->exec()};
    if(ret==QDialog::Accepted)
    {
        ui->tableWidget_CalibrationcanData->item(row,column)->setText(mp_cellEdtorDialog->getContent());
    }
}

void EcuWidget::on_checkBox_enableCanFD_clicke(bool checked)
{
    if(ui->checkBox_enableCanFD->isChecked())
    {
        auto canFdOptionRet{SDev_SetCanfdOption(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                             true,
                                             ui->checkBox_enableBrs->isChecked())};
        sainfo<<"brs开没开？"<<ui->checkBox_enableBrs->isChecked();
        sainfo<<"wbSetCanfdOption:"<<canFdOptionRet;
        auto enableDoCanFdRet{SDev_EnableDoCanCanfd(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                                 checked,
                                                 ui->comboBox_canFdDataLen->currentText().toUShort())};
        sainfo<<"wbEnableDoCanCanfd:"<<enableDoCanFdRet;
        setCanfdBaudrate();
    }
}

void EcuWidget::on_pushButton_apply_clicked()
{
    auto &&portName{ui->comboBox_curCanPort->currentText()};
    if(m_doCanRunning)
    {
        SDev_ClearRecvDoCanDataCallBack(portName.toUtf8().data());
        SDev_CloseCanChn(portName.toUtf8().data());
        m_doCanRunning=false;
        ui->comboBox_curCanPort->setEnabled(true);
    }
    else
    {
        int openCanChRet{SDev_OpenCanChn(portName.toUtf8().data(),1000)};
        if(openCanChRet==SUCCESS)
        {
            int clearRet{SDev_ClearDoCanConfig(portName.toUtf8().data())};
            sainfo<<"wbClearDoCanConfig:"<<clearRet;
            auto enableRecvByChn{SDev_EnableRecvByCanChn(portName.toUtf8().data(),1)};
            sainfo<<"wbEnableRecvByChn:"<<enableRecvByChn;
            auto enableDoCanRet{SDev_EnableDoCanByChn(portName.toUtf8().data(),true)};
            sainfo<<"wbEnableDoCanByChn:"<<enableDoCanRet;
            for(int i{0};i!=ui->comboBox_curCanPort->count();++i)
            {
                SDev_ClearRecvDoCanDataCallBack(ui->comboBox_curCanPort->itemText(i).toUtf8().data());
            }
            auto setCallBackRet{SDev_SetDoCanRecvDataCallBackObj(portName.toUtf8().data(),[=](const c_uint8_t* data,c_uint16_t dataLen,int err)
                {
                    recvDoCanDataCallBack(data,dataLen,err);
                })};
            setCanBaudrate();
            onIdChanged();
            on_checkBox_enableCanFD_clicke(ui->checkBox_enableCanFD->isChecked());
            on_checkBox_canPadding_clicke();
            on_checkBox_extdID_clicke();
            on_checkBox_respExtdID_clicke();
            on_checkBox_canFlowPadding_clicke();
            on_lineEdit_STmin_textChange(ui->lineEdit_STmin->text());
            on_lineEdit_blockSize_textChange(ui->lineEdit_blockSize->text());
            m_doCanRunning=true;
            ui->comboBox_curCanPort->setEnabled(false);
        }
        else
        {
            QMessageBox::warning(this,tr("警告！"),tr("端口%1打开失败:%2").arg(portName).arg(openCanChRet));
        }
    }
}

void EcuWidget::on_pushButton_apply_2_clicked()
{
    auto &&portName{ui->comboBox_curCanPort_2->currentText()};
    if(m_isRunning)
    {
        SDev_ClearMsgRecvCallBack(portName.toUtf8().data());
        SDev_CloseCanChn(currentOpenchn.toUtf8().data());
        m_isRunning=false;
    }
    else
    {
        int openCanChRet{SDev_OpenCanChn(portName.toUtf8().data(),1000)};
        if(openCanChRet==SUCCESS)
        {
            currentOpenchn=portName;
            SDev_EnableRecvByChn(portName.toUtf8().data(),1);
            auto setCallBackRet{SDev_SetRecvCallBackObj(portName.toUtf8().data(),[&](PRxMsg par){
                    QByteArray byteArray(reinterpret_cast<const char*>(par->data), par->dataLeng);
                    emit sigGetCalibrationCanData(par->m_Id.msgid,byteArray);
                })};
            m_isRunning=true;
            enableCalibrationCanfd(ui->checkBox_calibrationEnableCanFD->isChecked());
            setCalibrationCanBaudrate();
        }
        else
        {
            QMessageBox::warning(this,tr("警告！"),tr("端口%1打开失败:%2").arg(portName).arg(openCanChRet));
        }
    }
}

void EcuWidget::on_checkBox_canPadding_clicke()
{
    on_lineEdit_canPadding_textChange(ui->lineEdit_canPadding->text());
}

void EcuWidget::on_lineEdit_canPadding_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoCanReqPadding(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                          data,
                                          ui->checkBox_canPadding->isChecked())};
        sainfo<<"wbSetDoCanReqPaddingData:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("Padding提示！"),tr("请输入有效十六进制数字！"));
    }

}

void EcuWidget::on_lineEdit_extdID_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoCanReqExtId(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                    data,
                                    ui->checkBox_extdID->isChecked())};
        sainfo<<"wbSetDoCanReqExtId:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("发送扩展ID提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_lineEdit_respExtdID_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoCanRespExtId(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                     data,
                                     ui->checkBox_respExtdID->isChecked())};
        sainfo<<"wbSetDoCanRespExtId:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("回复扩展ID提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_checkBox_extdID_clicke()
{
    on_lineEdit_extdID_textChange(ui->lineEdit_extdID->text());
}

void EcuWidget::on_checkBox_respExtdID_clicke()
{
    on_lineEdit_respExtdID_textChange(ui->lineEdit_respExtdID->text());
}

void EcuWidget::on_lineEdit_STmin_textChange(const QString &arg1)
{
    if(arg1.isEmpty())
        return;
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoCanFlowControlSTmin(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                            data)};
        sainfo<<"wbSetDoCanFlowControlSTmin:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("STmin值提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_lineEdit_blockSize_textChange(const QString &arg1)
{
    if(arg1.isEmpty())
        return;
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoCanFlowControlBlockSize(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                                data)};
        sainfo<<"wbSetDoCanFlowControlBlockSize:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("块大小值提示！"),tr("请输入有效十六进制数字！"));
    }
}
void EcuWidget::setCanBaudrate()
{
    bool ok=false;
    QString baudrateText=ui->comboBox_canBaudrate->currentText();
    c_uint64_t baudrate=0;
    if(baudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=baudrateText.left(baudrateText.length()-1);
        long long baseBaudrate=numberString.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<c_uint64_t>(baseBaudrate*1000);
        }
    }
    else if(baudrateText.endsWith("M",Qt::CaseInsensitive))
    {
        QString numberString1=baudrateText.left(baudrateText.length()-1);
        long long baseBaudrate=numberString1.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<c_uint64_t>(baseBaudrate*1000000);
        }
    }
    auto ret{SDev_SetCanBaudrate(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                              baudrate)};
    sainfo<<"wbSetCanBaudrate:"<<ret;
    if(ret!=0)
    {
        QMessageBox::information(this,tr("can比特率设置提示"),tr("设置失败，请重试!"));
    }
}

void EcuWidget::setCalibrationCanBaudrate()
{
    bool ok=false;
    QString baudrateText=ui->comboBox_calibrationCanBaudrate->currentText();
    c_uint64_t baudrate=0;
    if(baudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=baudrateText.left(baudrateText.length()-1);
        long long baseBaudrate=numberString.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<c_uint64_t>(baseBaudrate*1000);
        }
    }
    else if(baudrateText.endsWith("M",Qt::CaseInsensitive))
    {
        QString numberString1=baudrateText.left(baudrateText.length()-1);
        long long baseBaudrate=numberString1.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<c_uint64_t>(baseBaudrate*1000000);
        }
    }
    auto ret{SDev_SetCanBaudrate(ui->comboBox_curCanPort_2->currentText().toUtf8().data(),baudrate)};
    sainfo<<"wbSetCanBaudrate:"<<ret;
    if(ret!=0)
    {
        QMessageBox::information(this,tr("Information！"),tr("Set CAN baudrate failed.Error code=%1").arg(ret));
    }
}

void EcuWidget::setCanfdBaudrate()
{
    bool ok=false;
    QString fdbaudrateText=ui->comboBox_canFdBaudrate->currentText();
    c_uint64_t baudrate=0;
    if(fdbaudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=fdbaudrateText.left(fdbaudrateText.length()-1);
        long long baseBaudrate=numberString.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<c_uint64_t>(baseBaudrate*1000);

        }
    }
    else if(fdbaudrateText.endsWith("M",Qt::CaseInsensitive))
    {

        QString numberString1=fdbaudrateText.left(fdbaudrateText.length()-1);
        // 检查是否存在小数点，并处理
        int dotIndex = numberString1.indexOf('.');
        if (dotIndex != -1) {
            double baseBaudrate1=numberString1.toDouble(&ok);
            if(ok)
            {
                baudrate=static_cast<c_uint64_t>(baseBaudrate1*1000000);
            }
        }
        else
        {
            long long baseBaudrate=numberString1.toULongLong(&ok);
            if(ok)
            {
                baudrate=static_cast<c_uint64_t>(baseBaudrate*1000000);
            }
        }
    }
    auto ret{SDev_SetCanDataBaudrate(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                  baudrate)};
    if(ret!=0)
    {
        QMessageBox::information(this,tr("canfd波特率设置提示"),tr("设置失败，请重试!"));
    }
}

void EcuWidget::setCalibrationCanfdBaudrate()
{
    bool ok=false;
    QString fdbaudrateText=ui->comboBox_calibrationCanFdBaudrate->currentText();
    c_uint64_t baudrate=0;
    if(fdbaudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=fdbaudrateText.left(fdbaudrateText.length()-1);
        long long baseBaudrate=numberString.toULongLong(&ok);
        if(ok)
        {
            baudrate=static_cast<c_uint64_t>(baseBaudrate*1000);

        }
    }
    else if(fdbaudrateText.endsWith("M",Qt::CaseInsensitive))
    {

        QString numberString1=fdbaudrateText.left(fdbaudrateText.length()-1);
        // 检查是否存在小数点，并处理
        int dotIndex = numberString1.indexOf('.');
        if (dotIndex != -1) {
            double baseBaudrate1=numberString1.toDouble(&ok);
            if(ok)
            {
                baudrate=static_cast<c_uint64_t>(baseBaudrate1*1000000);
            }
        }
        else
        {
            long long baseBaudrate=numberString1.toULongLong(&ok);
            if(ok)
            {
                baudrate=static_cast<c_uint64_t>(baseBaudrate*1000000);
            }
        }
    }
    auto ret{SDev_SetCanDataBaudrate(ui->comboBox_curCanPort_2->currentText().toUtf8().data(),baudrate)};
    if(ret!=0)
    {
        QMessageBox::information(this,tr("Information!"),tr("Set CAN FD baudrate failed.Error code=%1").arg(ret));
    }
}

void EcuWidget::setLinBaudrate()
{
    QString linbaudrateText=ui->lineEdit_linBaudrate->text();
    bool ok=false;
    c_uint16_t baudrate=0;
    if(linbaudrateText.endsWith("K",Qt::CaseInsensitive))
    {
        QString numberString=linbaudrateText.left(linbaudrateText.length()-1);
        int dotIndex = numberString.indexOf('.');
        if (dotIndex != -1) {
            double baseBaudrate=numberString.toDouble(&ok);
            if(ok&&baseBaudrate>=1&&baseBaudrate<=20)
            {
                baudrate=static_cast<c_uint16_t>(baseBaudrate*1000);
            }
            else
            {
                QMessageBox::information(this,tr("lin波特率范围提示"),tr("请输入有效的波特率!"));
            }
        }
        else
        {
            uint16_t baseBaudrate1=numberString.toUShort(&ok,10);
            if(ok&&baseBaudrate1>=1&&baseBaudrate1<=20)
            {
                baudrate=static_cast<c_uint16_t>(baseBaudrate1*1000);
            }
            else
            {
                QMessageBox::information(this,tr("lin波特率范围提示"),tr("请输入有效的波特率!"));
            }
        }
    }
    else
    {
        baudrate=ui->lineEdit_linBaudrate->text().toUShort(&ok);

        if (!ok || baudrate < 1000 || baudrate > 20000) {
            QMessageBox::information(this,tr("lin波特率范围提示"),tr("请输入有效的波特率!"));
        }
    }
    auto ret{SDev_SetLinBaudrate(ui->comboBox_curLinPort->currentText().toUtf8().data(),
                              baudrate)};
    if(ret!=0)
    {
        QMessageBox::information(this,tr("lin波特率设置提示"),tr("设置失败，请重试!"));
    }
}

void EcuWidget::on_lineEdit_canFlowPadding_textChange(const QString &arg)
{
    auto arg1{arg};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoCanFlowControlPadding(ui->comboBox_curCanPort->currentText().toUtf8().data(),
                                                  data,
                                                  ui->checkBox_canFlowPadding->isChecked())};
        sainfo<<"wbSetDoCanFlowControlPaddingData:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("流控填充值提示！"),tr("请输入有效十六进制数字！"));
    }
}

void EcuWidget::on_checkBox_canFlowPadding_clicke()
{
    on_lineEdit_canFlowPadding_textChange(ui->lineEdit_canFlowPadding->text());
}

void EcuWidget::on_comboBox_canFdDataLen_currentIndexChange(const QString &arg1)
{
    if(arg1.isEmpty())
        return;
    bool ok{false};
    auto data{arg1.toUShort(&ok,10)};
    if(ok)
    {
        auto ret{SDev_EnableDoCanCanfd(ui->comboBox_curCanPort->currentText().toUtf8().data(),true,data)};
        sainfo<<"wbEnableDoCanCanfd:"<<ret;
    }
}

void EcuWidget::setDoLinPadding(const char *chnName)
{
    auto arg1{ui->lineEdit_linPadding->text()};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret1{SDev_SetDoLinPadding(chnName,ui->checkBox_linPadding->isChecked(),data)};
        sainfo<<"wbSetDoLinPadding:"<<ret1;
    }
    else
    {
        QMessageBox::information(this,tr("流控填充值提示！"),tr("请输入有效十六进制数！"));
    }
}

void EcuWidget::setDoLinStMin(const char *chnName)
{
    auto arg1{ui->lineEdit_linSTmin->text()};
    if(arg1.isEmpty())
        arg1="0";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoLinStMin(chnName,data)};
        sainfo<<"wbSetDoLinStMin:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("STmin值提示！"),tr("请输入有效十六进制数！"));
    }
}

void EcuWidget::setSlaveNad(const char *chnName)
{
    auto arg1{ui->lineEdit_slaveNad->text()};
    if(arg1.isEmpty())
        arg1="00";
    bool ok{false};
    auto data{arg1.toUShort(&ok,16)};
    if(ok)
    {
        auto ret{SDev_SetDoLinSlaveNad(chnName,data)};
        sainfo<<"wbSetDoLinSlaveNad:"<<ret;
    }
    else
    {
        QMessageBox::information(this,tr("SlaveNad值提示！"),tr("请输入有效十六进制数！"));
    }
}

void EcuWidget::showLogOnUi(const QString &content, const bool &isReceived)
{
    if(isReceived)
        ui->textBrowser_canData_4->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+content.toUtf8());
    else
        ui->textBrowser_canData_4->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+content.toUtf8());
    ui->textBrowser_canData_4->update();
}

void EcuWidget::removeTableWidgetCanDataSelectedRows()
{
    auto &&selectedItems{ui->tableWidget_canData->selectedItems()};
    QSet<int> selectedRows;
    for(auto selectedItem:selectedItems)
    {
        selectedRows.insert(selectedItem->row());
    }

    auto  &&selectedList{selectedRows.values()};
    std::sort(selectedList.begin(),selectedList.end(),[](int a, int b) {return a > b; });
    for(auto selectedRow:selectedList)
    {
        ResponseDataList.removeAt(selectedRow);
        ui->tableWidget_canData->removeRow(selectedRow);
    }
}

QStringList EcuWidget::getAvailableIP()
{
    QStringList ipv4Andipv6;
    QHostInfo hostInfo = QHostInfo::fromName(QHostInfo::localHostName());
    if (hostInfo.addresses().isEmpty())
    {
        sawarn << "No addresses found";
    }
    else
    {
        foreach (QHostAddress addr, hostInfo.addresses())
        {
            if ((addr.protocol() == QAbstractSocket::IPv4Protocol)&&addr.isGlobal())
            {
                ipv4Andipv6.append(addr.toString());
            }
        }
        foreach (QHostAddress addr, hostInfo.addresses())
        {
            if ((addr.protocol() == QAbstractSocket::IPv6Protocol))
            {
                ipv4Andipv6.append(addr.toString());
            }
        }
    }
    return ipv4Andipv6;
}

bool EcuWidget::isValidHeader(const QByteArray &wholeFrame,QPointer<QTcpSocket> &tcpSocket)
{
    if(wholeFrame.length()<8)
    {
        headerNegativeResponse(tcpSocket,"02");
        return false;
    }
    if(!isValidDoipProtocolVersion(wholeFrame,tcpSocket))
    {
        return false;
    }
    auto &&frameTypeUint{QString{wholeFrame.mid(2,2).toHex()}.toUShort(nullptr,16)};
    if(!isAvailableFrameType(frameTypeUint))
    {
        headerNegativeResponse(tcpSocket,"01");
        return false;
    }
    //to do:check  payload length exceeds the maximum DoIP message size supported by the DoIP entity
    //to do:check payload length exceeds the currently available DoIP protocol handler memory of the DoIP entity
    auto &&payloadLenth{QString{wholeFrame.mid(4,4).toHex()}.toUInt(nullptr,16)};
    if(!isPayloadLengthRight(payloadLenth,wholeFrame.mid(8)))
    {
        headerNegativeResponse(tcpSocket,"04");
        return false;
    }
    return true;
}

void EcuWidget::on_pushButton_clearLinRecv_clicked()
{
    ui->textBrowser_canData->clear();
}

void EcuWidget::on_pushButton_linApply_clicked()
{
    const auto chnName{ui->comboBox_curLinPort->currentText().toUtf8()};
    if(m_doLinRunning)
    {
        SDev_ClearRecvDoLinDataCallBack(chnName.data());
        SDev_EnableDoLin(chnName.data(),false);
        SDev_CloseLinChn(chnName.data());
        m_doLinRunning=false;
        ui->comboBox_curLinPort->setEnabled(true);
    }
    else
    {
        int ret{SDev_OpenLinChn(chnName,1000)};
        if(ret==SUCCESS)
        {
            auto ret0{SDev_EnableRecvByChn(chnName.data(),1)};
            sainfo<<"wbEnableRecvByChn:"<<ret0;
            auto ret1{SDev_EnableDoLin(chnName.data(),true)};
            sainfo<<"wbEnableDoLin:"<<ret1;
            for(int i{0};i!=ui->comboBox_curLinPort->count();++i)
            {
                auto ret{SDev_ClearRecvDoLinDataCallBack(ui->comboBox_curLinPort->itemText(i).toUtf8().data())};
                sainfo<<"wbClearRecvDoLinDataCallBack:"<<ret;
            }
            auto ret2{SDev_SetDoLinRecvDataCallBackObj(chnName.data(),[&](const c_uint8_t* data,c_uint16_t dataLen,int err){
                    recvDoLinDataCallBack(data,dataLen,err);
                })};

            setLinBaudrate();
            auto openRet{SDev_OpenLinChn(chnName.data(),1000)};
            sainfo<<"wbOpenLinChn:"<<openRet;
            auto ret{SDev_EnableDoLin(chnName.data(),true)};
            sainfo<<"wbEnableDoLin:"<<ret;
            SDev_SetDoLinMode(chnName.data(),ui->radioButton_slave->isChecked());//slave mode
            setDoLinPadding(chnName.data());
            setDoLinStMin(chnName.data());
            setSlaveNad(chnName.data());

            m_doLinRunning=true;
            ui->comboBox_curLinPort->setEnabled(false);
        }
        else
        {
            QMessageBox::warning(this,tr("警告！"),tr("端口%1打开失败:%2").arg(ui->comboBox_curLinPort->currentText()).arg(ret));
        }
    }
}

void EcuWidget::on_CanfdcheckboxClicked()
{
    if(ui->checkBox_enableCanFD->isChecked()==true)
    {
        ui->checkBox_enableBrs->setEnabled(true);
        ui->comboBox_canFdBaudrate->setEnabled(true);
        ui->comboBox_canFdDataLen->setEnabled(true);
        ui->label_19->setEnabled(true);
        ui->label->setEnabled(true);
        ui->labelEnableBrs->setEnabled(true);
    }
    else
    {
        ui->checkBox_enableBrs->setEnabled(false);
        ui->comboBox_canFdBaudrate->setEnabled(false);
        ui->comboBox_canFdDataLen->setEnabled(false);
        ui->label_19->setEnabled(false);
        ui->label->setEnabled(false);
        ui->labelEnableBrs->setEnabled(false);
    }
}

void EcuWidget::onUdpReadyRead()
{
    auto datagram{m_udpSocket.receiveDatagram(10*1024)};
    auto data{datagram.data()};
    ++m_canMessageCount;
    if(m_canMessageCount>MAX_LOG_COUNT)
    {
        m_canMessageCount=0;
        ui->textBrowser_canData->clear();
    }
    ui->textBrowser_canData->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+data.toHex(' '));
    auto&& senderIP{datagram.senderAddress()};
    auto&& senderPort{datagram.senderPort()};
    if(data.length()<8)
    {
        QString formatErrorStr{"02FD000000000100"};
        auto formatErrorArray{QByteArray::fromHex(formatErrorStr.toUtf8())};
        auto sendNum{m_udpSocket.writeDatagram(formatErrorArray,senderIP,senderPort)};
        if(sendNum==formatErrorArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+formatErrorArray.toHex(' ')+'\n');
        }
        sawarn<<"Frame length wrong.";
        return;
    }
    if(data[1]!=(char)(~data[0]))
    {
        QString formatErrorStr{"02FD000000000100"};
        auto formatErrorArray{QByteArray::fromHex(formatErrorStr.toUtf8())};
        auto sendNum{m_udpSocket.writeDatagram(formatErrorArray,senderIP,senderPort)};
        if(sendNum==formatErrorArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+formatErrorArray.toHex(' ')+'\n');
        }
        sawarn<<"Wrong protocol header.";
        return;
    }
    auto &&frameType{data.mid(2,2)};
    QDataStream in{frameType};
    quint16 frameTypeUint{256};
    in>>frameTypeUint;
    if(!isAvailableFrameType(frameTypeUint))
    {
        QString unknowFrameTypeStr{"02FD000000000101"};
        auto unknowFrameTypeArray{QByteArray::fromHex(unknowFrameTypeStr.toUtf8())};
        auto sendNum{m_udpSocket.writeDatagram(unknowFrameTypeArray,senderIP,senderPort)};
        if(sendNum==unknowFrameTypeArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+unknowFrameTypeArray.toHex(' ')+'\n');
        }
        sawarn<<"unknow frame type.";
        return ;
    }
    switch (frameTypeUint)
    {
    case (quint16)FrameType::EidType:
    {
        auto myEid{QByteArray::fromHex(ui->lineEdit_eid->text().toUtf8())};
        if(myEid!=data.right(6))
        {
            sainfo<<"Get unknow EID.";
            return;
        }
        break;
    }
    case (quint16)FrameType::VinType:
    {
        auto myVin{QByteArray::fromHex(ui->textEdit_vin->toPlainText().toUtf8())};
        if(myVin!=data.right(17))
        {
            sainfo<<"Get unknow VIN.";
            return;
        }
        break;
    }
    case (quint16)FrameType::NodeType:
    {
        QString response{"02FD400200000003010101"};
        auto respArray{QByteArray::fromHex(response.toUtf8())};
        auto sendNum{m_udpSocket.writeDatagram(respArray,datagram.senderAddress(),datagram.senderPort())};
        if(sendNum==respArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+respArray.toHex(' ')+'\n');
        }
        break;
    }
    case (quint16)FrameType::DiagnosticPowerMode:
    {
        QString response{"02FD40040000000101"};
        auto respArray{QByteArray::fromHex(response.toUtf8())};
        auto sendNum{m_udpSocket.writeDatagram(respArray,datagram.senderAddress(),datagram.senderPort())};
        if(sendNum==respArray.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+respArray.toHex(' ')+'\n');
        }
        break;
    }
    case (quint16)FrameType::VResponseType:
    {
        return;
        break;
    }
    default:
    {
    }
    }
    announceVin(datagram.senderAddress(),datagram.senderPort());
}

void EcuWidget::onTcpReadyRead()
{
    auto data{m_tcpSocket->readAll()};
    ++m_canMessageCount;
    if(m_canMessageCount>MAX_LOG_COUNT)
    {
        m_canMessageCount=0;
        ui->textBrowser_canData->clear();
    }
    ui->textBrowser_canData->append('['+QTime::currentTime().toString("HH:mm:ss zzz")+"]-->"+data.toHex(' '));
    if(!isValidHeader(data,m_tcpSocket))
    {
        return;
    }
    quint16 frameTypeUint{QString{data.mid(2,2).toHex()}.toUShort(nullptr,16)};
    switch (frameTypeUint)
    {
    case (quint16)FrameType::ActivityType:
    {
        //对已保存的其他tester进行在线检测，如无在线检测响应，则关闭销毁响应tcpsocket
        activateResponse(data);
        break;
    }
    case (quint16)FrameType::ActivityResponse:
    {
        break;
    }
    case (quint16)FrameType::OnlineType:
    {
        onlineResponse(data);
        break;
    }
    case (quint16)FrameType::OnlineResponseType:
    {
        break;
    }
    case (quint16)FrameType::DiagnosticSessionControl:
    {
        diagnosticResponse(data);
        break;
    }
    default:
    {
    }
    }
}

void EcuWidget::onTcpSocketStatusChanged(QAbstractSocket::SocketState socketState)
{
    if(socketState==QAbstractSocket::UnconnectedState)
    {
        ui->label_connectedIP->setText(tr("Listening..."));
    }
}

void EcuWidget::activateResponse(const QByteArray& frame)
{
    auto &&externalSA{frame.mid(8,2)};
    quint16 externalSaInt{0};
    QDataStream in{externalSA};
    in>>externalSaInt;

    auto response{QByteArray::fromHex("02fd000600000009")};
    response.append(externalSA);//external SA
    response.append(QByteArray::fromHex(ui->lineEdit_sourceAddress->text().toUtf8()));

    if(externalSaInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        response.append(QByteArray::fromHex(QString("00ffffffff").toUtf8()));
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
        m_tcpSocket->disconnectFromHost();
        activeSourceId.erase(activeSourceId.find(externalSA));
    }
    else if(externalSaInt==ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        response.append(QByteArray::fromHex(QString("10ffffffff").toUtf8()));
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
            activeSourceId.insert(externalSA);
        }
    }
}

bool EcuWidget::checkAddress(const QByteArray &frame)
{
    auto &&externalSA{frame.mid(8,2)};
    QDataStream in0{externalSA};
    quint16 externalSAInt{256};
    in0>>externalSAInt;

    auto &&externalTA{frame.mid(8,2)};
    QDataStream in1{externalTA};
    quint16 externalTAInt{256};
    in0>>externalTAInt;

    if(externalSAInt!=ui->lineEdit_sourceAddress->text().toUInt(nullptr,16))
    {
        return false;
    }
    if(externalTAInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        return false;
    }
    return true;
}

void EcuWidget::onlineResponse(const QByteArray& frame)
{
    auto &&externalSA{frame.mid(8,2)};
    QDataStream externalSaIn{externalSA};
    quint16 externalSaInt{256};
    externalSaIn>>externalSaInt;

    if(externalSaInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        auto response{QByteArray::fromHex("02fd00060000000900ffffffff")};
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
        m_tcpSocket->disconnectFromHost();
    }
    else if(externalSaInt==ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        QString respStr{"02FD000800000002"+ui->lineEdit_sourceAddress->text()};
        auto response{QByteArray::fromHex(respStr.toUtf8())};
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
    }
}

void EcuWidget::diagnosticResponse(const QByteArray &frame)
{
    //数据类型
    auto &&frameType{frame.mid(2,2)};
    QString diagnosticID{frame.mid(12).toHex()};
    QDataStream in{frameType};
    quint16 frameTypeUint{256};
    in>>frameTypeUint;

    //源逻辑地址
    auto &&externalSA{frame.mid(8,2)};
    activeSourceId.insert(externalSA);
    QDataStream in0{externalSA};
    quint16 externalSAInt{256};
    in0>>externalSAInt;
    //目标逻辑地址
    auto &&externalTA{frame.mid(10,2)};
    QDataStream in1{externalTA};
    quint16 externalTAInt{256};
    in1>>externalTAInt;
    QString ackCode;
    //doip层的回复，检查报头和数据长度
    if(externalSAInt!=ui->lineEdit_targetAddress->text().toUInt(nullptr,16))
    {
        ackCode="02";
    }
    else if(externalTAInt!=ui->lineEdit_sourceAddress->text().toUInt(nullptr,16))
    {
        ackCode="03";
    }
    else if(activeSourceId.contains(externalSA))
    {
        ackCode="00";//肯定响应
    }
    else
    {
        ackCode="06";
    }
    if(activeSourceId.contains(externalSA)&&ackCode=="00")
    {
        //对诊断报文进行响应
        QString userData=frame.right(frame.size()-12).toHex();
        if(userData.startsWith("34"))
        {
            m_nextBlockNumber=1;
            QString tmpRequestData=userData.mid(4);
            quint8 addressAndLengthIdentifier=tmpRequestData.left(2).toUInt(nullptr,16);
            quint8 memoryAddressSize=addressAndLengthIdentifier>>4;
            tmpRequestData=tmpRequestData.mid(2);
            QString memoryAddress=tmpRequestData.left(memoryAddressSize*2);
            memoryAddress=transformString(memoryAddress);
            QString dirPath=getTmpDir();
            QFile *downLoadFile=new QFile(QString("%1/%2.txt").arg(dirPath).arg(memoryAddress));
            if(!downLoadFile->open(QIODevice::WriteOnly))
            {
                sawarn<<"无法打开文件:"<<downLoadFile->errorString();
                delete downLoadFile;
                return;
            }
            m_downLoadFileMap.insert(memoryAddress,downLoadFile);
            m_lastDownLoadFile=memoryAddress;
        }
        if(userData.startsWith("37"))
        {
            if(m_downLoadFileMap.contains(m_lastDownLoadFile))
            {
                QFile *lastDownLoadFile=m_downLoadFileMap[m_lastDownLoadFile];
                if(!lastDownLoadFile)
                    return;
                lastDownLoadFile->close();
                delete lastDownLoadFile;
                m_downLoadFileMap.remove(m_lastDownLoadFile);
                m_lastDownLoadFile.clear();
            }
        }
        if(userData.startsWith("36"))
        {
            QString tmpRequestData=userData.mid(2);
            quint8 blockNumber=tmpRequestData.left(2).toUInt(nullptr,16);
            if(blockNumber!=m_nextBlockNumber)
            {
                auto response0{QByteArray::fromHex("02fd8001")};
                auto userDataStr0{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()};
                userDataStr0.append("7f");
                userDataStr0.append("73");
                auto userData0{QByteArray::fromHex(userDataStr0.toUtf8())};
                QDataStream out0{&response0,QIODevice::Append};//***
                out0<<userData0;
                auto sendNum0{m_tcpSocket->write(response0)};
                m_tcpSocket->flush();
                if(sendNum0==response0.length())
                {
                    ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response0.toHex(' ')+'\n');
                }
                return;
            }
            tmpRequestData=tmpRequestData.mid(2);
            auto tmpRequestArray=QByteArray::fromHex(tmpRequestData.toLatin1());
            QFile *lastDownLoadFile=m_downLoadFileMap[m_lastDownLoadFile];
            if(!lastDownLoadFile)
            {
                return;
            }
            QDataStream stream(lastDownLoadFile);
            stream.writeRawData((char*)tmpRequestArray.data(),tmpRequestArray.size());
            quint8 checkSum=calculateChecksum(tmpRequestArray,tmpRequestArray.size());
            auto response0{QByteArray::fromHex("02fd8001")};
            auto userDataStr0{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()};
            userDataStr0.append("76"); // 肯定应答
            userDataStr0.append(QString("%1").arg(blockNumber,2,16,QLatin1Char('0')));
            userDataStr0.append(QString("%1").arg(checkSum,2,16,QLatin1Char('0')));

            auto userData0{QByteArray::fromHex(userDataStr0.toUtf8())};
            QDataStream out0{&response0,QIODevice::Append};//***
            out0<<userData0;
            auto sendNum0{m_tcpSocket->write(response0)};
            m_tcpSocket->flush();
            if(sendNum0==response0.length())
            {
                ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response0.toHex(' ')+'\n');
            }
            m_nextBlockNumber++;
            return;
        }
        for(auto& data:ResponseDataList)
        {
            if(!data->isEnable)
                continue;
            if(data->request==diagnosticID)
            {
                //回复doip层的肯定响应
                if(data->ackDelay)
                {
                    auto response{QByteArray::fromHex("02fd8003")};
                    QString NRC("7F%1%78");
                    NRC=NRC.arg(data->request.left(2));
                    auto userDataStr{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+NRC};
                    auto userData{QByteArray::fromHex(userDataStr.toUtf8())};

                    QDataStream out{&response,QIODevice::Append};//***
                    out<<userData;
                    auto sendNum{m_tcpSocket->write(response)};
                    m_tcpSocket->flush();
                    if(sendNum==response.length())
                    {
                        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' '));
                    }
                }
                else
                {
                    auto response{QByteArray::fromHex("02fd8002")};
                    auto userDataStr{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+ackCode};
                    auto userData{QByteArray::fromHex(userDataStr.toUtf8())};
                    QDataStream out{&response,QIODevice::Append};//***
                    out<<userData;
                    auto sendNum{m_tcpSocket->write(response)};
                    m_tcpSocket->flush();
                    if(sendNum==response.length())
                    {
                        ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' '));
                    }
                }

                //发送诊断数据
                auto response0{QByteArray::fromHex("02fd8001")};
                auto userDataStr0{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+data->Resonse};
                auto userData0{QByteArray::fromHex(userDataStr0.toUtf8())};
                QDataStream out0{&response0,QIODevice::Append};//***
                out0<<userData0;
                auto sendNum0{m_tcpSocket->write(response0)};
                m_tcpSocket->flush();
                if(sendNum0==response0.length())
                {
                    ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response0.toHex(' ')+'\n');
                }
            }
        }
    }
    else
    {
        //发送诊断否定响应
        auto response{QByteArray::fromHex("02fd8003")};
        auto userDataStr{ui->lineEdit_sourceAddress->text()+ui->lineEdit_targetAddress->text()+ackCode};
        auto userData{QByteArray::fromHex(userDataStr.toUtf8())};
        QDataStream out{&response,QIODevice::Append};
        out<<userData;
        auto sendNum{m_tcpSocket->write(response)};
        if(sendNum==response.length())
        {
            ui->textBrowser_canData->append("["+QTime::currentTime().toString("HH:mm:ss zzz")+"]<--"+response.toHex(' ')+'\n');
        }
    }
}

void EcuWidget::onNewConnection()
{
    if(nullptr!=m_tcpSocket)
    {
        delete m_tcpSocket;
    }
    m_tcpSocket=m_tcpServer.nextPendingConnection();
    connect(m_tcpSocket,&QTcpSocket::readyRead,this,&EcuWidget::onTcpReadyRead);
    connect(m_tcpSocket,&QTcpSocket::stateChanged,this,&EcuWidget::onTcpSocketStatusChanged);
    ui->label_connectedIP->setText(tr("Connected IP:")+m_tcpSocket->peerAddress().toString());
}

bool EcuWidget::isAvailableFrameType(const quint16 &frameType)
{
    switch (frameType)
    {
    case (quint16)FrameType::DenyType:
    {
        return true;
    }
    case (quint16)FrameType::IdentifyType:
    {
        return true;
    }
    case (quint16)FrameType::EidType:
    {
        return true;
    }
    case (quint16)FrameType::VinType:
    {
        return true;
    }
    case (quint16)FrameType::VResponseType:
    {
        return true;
    }
    case (quint16)FrameType::ActivityType:
    {
        return true;
    }
    case (quint16)FrameType::ActivityResponse:
    {
        return true;
    }
    case (quint16)FrameType::OnlineType:
    {
        return true;
    }
    case (quint16)FrameType::OnlineResponseType:
    {
        return true;
    }
    case (quint16)FrameType::DiagnosticSessionControl:
    {
        return true;
    }
    default:
    {
        sawarn<<"Wrong frame type.";
        return false;
    }
    }
}

void EcuWidget::on_pushButton_clearIpRecv_clicked()
{
    ui->textBrowser_canData->clear();
}

void EcuWidget::on_pushButton_listen_clicked()
{
    if(m_doIpRunning)
    {
        m_udpSocket.disconnectFromHost();
        m_tcpServer.close();
        if(m_tcpSocket!=nullptr)
        {
            m_tcpSocket->disconnectFromHost();
            delete m_tcpSocket;
        }
        ui->label_connectedIP->setText(tr("Stoped."));
        ui->comboBox_curIP->setEnabled(true);
        ui->lineEdit_port->setEnabled(true);
        m_doIpRunning=false;
    }
    else
    {
        if (!m_udpSocket.bind(QHostAddress{ui->comboBox_curIP->currentText()}, ui->lineEdit_port->text().toUInt()))
        {
            QMessageBox::information(this,tr("Listen Information"),tr("Bind UDP port 13400 failed.\n")+m_udpSocket.errorString());
            return;
        }
        if (!m_tcpServer.listen(QHostAddress{ui->comboBox_curIP->currentText()}, ui->lineEdit_port->text().toUInt()))
        {
            QMessageBox::information(this,tr("Listen Information"),tr("Listen TCP port 13400 failed.\n")+m_tcpServer.errorString());
            return;
        }
        ui->label_connectedIP->setText(tr("Listening..."));
        ui->comboBox_curIP->setEnabled(false);
        ui->lineEdit_port->setEnabled(false);
        m_doIpRunning=true;
    }
}

void EcuWidget::on_lineEdit_sourceAddress_editingFinished()
{
    QString tmp=ui->lineEdit_sourceAddress->text();
    while(tmp.length()<4)
    {
        tmp.prepend('0');
    }
    ui->lineEdit_sourceAddress->setText(tmp);
}

void EcuWidget::on_lineEdit_targetAddress_editingFinished()
{
    QString tmp=ui->lineEdit_targetAddress->text();
    while(tmp.length()<4)
    {
        tmp.prepend('0');
    }
    ui->lineEdit_targetAddress->setText(tmp);
}

void EcuWidget::on_lineEdit_furtherAction_editingFinished()
{
    QString tmp=ui->lineEdit_furtherAction->text();
    while(tmp.length()<2)
    {
        tmp.prepend('0');
    }
    ui->lineEdit_furtherAction->setText(tmp);
}

void EcuWidget::on_lineEdit_eid_editingFinished()
{
    if(ui->lineEdit_eid->text().length()<12)
    {
        QMessageBox::information(this,tr("EID information"),tr("EID too Short!!!"));
    }
}

void EcuWidget::on_lineEdit_gid_editingFinished()
{
    if(ui->lineEdit_gid->text().length()<12)
    {
        QMessageBox::information(this,tr("GID information"),tr("GID too Short!!!"));
    }
}

void EcuWidget::on_pushButton_clearLinRecv_4_clicked()
{
    ui->textBrowser_canData_4->clear();
}

void EcuWidget::on_tableWidget_CalibrationcanData_cellChanged(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);

    auto item=ui->tableWidget_CalibrationcanData->item(row,column);
    if(!item)
        return;
    switch (column) {
    case 0:
        CtodataList.at(row)->request=item->text();
        break;
    case 1:
        CtodataList.at(row)->Resonse=item->text();

        break;
    case 3:
    {
        QWidget *cellWidget = ui->tableWidget_CalibrationcanData->cellWidget(row, 2); // 获取第3列的控件
        QCheckBox* box=cellWidget->findChild<QCheckBox*>();
        if(box)
            CtodataList.at(row)->isEnable=box->checkState();
    }
        break;
    default:
        break;
    }
}

void EcuWidget::on_radioButton_master_toggled(bool checked)
{
    if(checked)//master mode
    {
        auto ret{SDev_SetDoLinMode(ui->comboBox_curLinPort->currentText().toUtf8(),0)};
    }
    else
    {
        auto ret{SDev_SetDoLinMode(ui->comboBox_curLinPort->currentText().toUtf8(),1)};
    }
}

void EcuWidget::on_lineEdit_canRequestID_2_textChanged(const QString &arg1)
{
    m_txId=arg1.toUInt(nullptr,16);
}

void EcuWidget::on_lineEdit_canResponseID_2_textChanged(const QString &arg1)
{
    m_rxId=arg1.toUInt(nullptr,16);
}

void EcuWidget::on_pushButtonLoadA2l_clicked()
{
    auto file =QFileDialog::getOpenFileName(this,
                                            tr("select an Asap file (A2L)"), m_a2lFileFullName,
                                            tr("ASAP files (*.a2l);;all files (*.*)"));
    if(file.isEmpty())
    {
        return;
    }
    m_a2lFileFullName=file;

    //填充 A2L file信息
    ui->labelA2lFilePath->setText(m_a2lFileFullName);
    int ret=openA2LFile(m_a2lFileFullName.toUtf8().data());
    if(0!=ret)
        showLogOnUi(tr("Parse a2l file failed."),false);
    ui->comboBoxCurEcu->clear();
    char ecus[2048]{0};
    ret=getECUListInA2L(ecus,sizeof(ecus));
    QStringList list=QString(ecus).split(";",Qt::SkipEmptyParts);
    ui->comboBoxCurEcu->blockSignals(true);
    ui->comboBoxCurEcu->addItems(list);
    ui->comboBoxCurEcu->blockSignals(false);
    if((list.length()>1)&&(!ui->comboBoxCurEcu->currentText().isEmpty()))
    {
        setA2LUsedEcuName(ui->comboBoxCurEcu->currentText().toUtf8().data());
    }
    else if(list.length()<1)
    {
        QMessageBox::information(this,tr("Information"),tr("Invalid A2l file."));
    }
    CanParameters para;
    ret=getECUInfoOfCAN(&para);
    bool ok{false};
    quint32 masterId{para.m_masterCanId.toUInt(&ok,16)&0x1fffffff};
    quint32 slaveId{para.m_slaveCanId.toUInt(&ok,16)&0x1fffffff};

    if(ok)
    {
        ui->lineEdit_canResponseID_2->setText(QString::number(masterId,16).prepend("0x"));
        ui->lineEdit_canRequestID_2->setText(QString::number(slaveId,16).prepend("0x"));
    }
    else
    {
        ui->lineEdit_canResponseID_2->setText(para.m_masterCanId);
        ui->lineEdit_canRequestID_2->setText(para.m_slaveCanId);
    }
    QTimer::singleShot(100,this,[&]()
    {
        constexpr int bufferSize{1000*1024};
        QScopedPointer<char> buffer{new char[bufferSize]};
        getMeasurementList(buffer.data(),bufferSize);
        QString measurementNames{buffer.data()};
        QStringList list;
        auto  measurementNameList{measurementNames.split(';',Qt::SkipEmptyParts)};
        MeasuredInfo info;
        m_measurementAddrInfoMapping.clear();
        m_historyValue.clear();
        foreach(auto name,measurementNameList)
        {
            viewMeasureOptionExt(name.toUtf8().data(),&info);
            m_measurementAddrInfoMapping.insert(info.address,info);
        }
    });
}

void EcuWidget::on_comboBoxCurEcu_currentIndexChanged(const QString &arg1)
{
    setA2LUsedEcuName(arg1.toUtf8().data());
}
bool compare(int a, int b)
{
    return a > b; // 降序：如果 a > b，则 a 排在前面
}
void EcuWidget::on_pushButtonDeleteSelectedCtoRow_clicked()
{
    auto selectedItemList{ui->tableWidget_CalibrationcanData->selectedItems()};
    QSet<int> selectedRowSet;
    for(auto item:selectedItemList)
    {
        if(nullptr==item)
            continue;
        selectedRowSet.insert(item->row());
    }
    auto list{selectedRowSet.values()};
    std::sort(list.begin(),list.end(),compare);
    for(const auto &row:selectedRowSet)
    {
        CtodataList.removeAt(row);
        ui->tableWidget_CalibrationcanData->removeRow(row);
    }
}

void EcuWidget::on_pushButtonDeleteSelectedUdsRow_clicked()
{
    removeTableWidgetCanDataSelectedRows();
}

void EcuWidget::on_tabWidget_0_currentChanged(int index)
{
    if(0==index)
    {
        adjusttableWidget_canDataColumnWidth();
    }
}

void EcuWidget::on_checkBox_extdID_stateChanged(int arg1)
{
    ui->labelRequestExtendedId->setEnabled(arg1);
    ui->lineEdit_extdID->setEnabled(arg1);
}

void EcuWidget::on_checkBox_respExtdID_stateChanged(int arg1)
{
    ui->labelResponseExtendedId->setEnabled(arg1);
    ui->lineEdit_respExtdID->setEnabled(arg1);
}

void EcuWidget::on_checkBox_canPadding_stateChanged(int arg1)
{
    ui->labelPadding->setEnabled(arg1);
    ui->lineEdit_canPadding->setEnabled(arg1);
}

void EcuWidget::on_checkBox_canFlowPadding_stateChanged(int arg1)
{
    ui->labelFlowControlPadding->setEnabled(arg1);
    ui->lineEdit_canFlowPadding->setEnabled(arg1);

}

void EcuWidget::on_checkBox_linPadding_stateChanged(int arg1)
{
    ui->labelDoLinPadding->setEnabled(arg1);
    ui->lineEdit_linPadding->setEnabled(arg1);
}

void EcuWidget::on_toolButton_file_clicked()
{
    on_toolButton_hideToolBar_toggled(false);
    ui->stackedWidget_toolBar->setCurrentIndex(0);
}

void EcuWidget::on_toolButton_configuration_clicked()
{
    on_toolButton_hideToolBar_toggled(false);
    ui->stackedWidget_toolBar->setCurrentIndex(1);
}

void EcuWidget::on_toolButton_help_clicked()
{
    on_toolButton_hideToolBar_toggled(false);
    ui->stackedWidget_toolBar->setCurrentIndex(2);
}

void EcuWidget::on_toolButton_hideToolBar_toggled(bool checked)
{
    if(checked)
    {
        ui->toolButton_hideToolBar->setIcon(QIcon{":/icons/inverted triangle.svg"});
        ui->stackedWidget_toolBar->hide();
        ui->toolButton_hideToolBar->setToolTip(tr("Show Tool Bar"));
    }
    else
    {
        ui->toolButton_hideToolBar->setIcon(QIcon{":/icons/triangle.svg"});
        ui->stackedWidget_toolBar->show();
        ui->toolButton_hideToolBar->setToolTip(tr("Hide Tool Bar"));
    }
}

void EcuWidget::on_toolButton_saveAsProject_clicked()
{
    saveSetting();
    auto projectPath{QApplication::applicationDirPath()+"/EcuSimulationInit.ini"};
    QString fileName = QFileDialog::getSaveFileName(this,"Project Save As",m_projectFilePath,"(*.ini)");
    if(fileName.isEmpty())
    {
        return;
    }
    auto &&ret{QFile::copy(m_projectFilePath,fileName)};
    sabug<<"ret:"<<ret;
}

void EcuWidget::on_toolButton_openProject_clicked()
{
    saveSetting();
    QString fileName = QFileDialog::getOpenFileName(this,tr("Open Project"),m_projectFilePath,"(*.ini)");
    if(fileName.isEmpty())
        return;
    m_settings.setValue("m_projectFilePath",fileName);
    qApp->quit();
    QProcess::startDetached(qApp->arguments()[0], qApp->arguments());
}

void EcuWidget::on_toolButton_saveProject_clicked()
{
    saveSetting();
}

void EcuWidget::on_toolButtonDiagnostics_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget->setCurrentIndex(0);
        ui->toolButtonDiagnostics->setIcon(QIcon{":/icons/diagnostics.svg"});
        ui->toolButtonCalibration->setIcon(QIcon{":/icons/calibration blue.svg"});
    }
}

void EcuWidget::on_toolButtonCalibration_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget->setCurrentIndex(1);
        ui->toolButtonDiagnostics->setIcon(QIcon{":/icons/diagnostics blue.svg"});
        ui->toolButtonCalibration->setIcon(QIcon{":/icons/calibration.svg"});
    }
}

void EcuWidget::on_comboBoxProtocolSettings_currentIndexChanged(int index)
{
    ui->stackedWidgetProtocolSettings->setCurrentIndex(index);
}

void EcuWidget::on_toolButton_start_clicked()
{
    if(ui->toolButtonDiagnostics->isEnabled())//启动
    {
        if(ui->stackedWidget->currentIndex()==0)//diagnostics
        {
            switch (ui->stackedWidgetProtocolSettings->currentIndex())
            {
            case 0:
            {
                on_pushButton_apply_clicked();
                break;
            }
            case 1:
            {
                on_pushButton_linApply_clicked();
                break;
            }
            case 2:
            {
                on_pushButton_listen_clicked();
                break;
            }
            default:
            {
                sawarn<<"Wrong index.";
            }
            }
            ui->comboBoxProtocolSettings->setEnabled(false);
        }
        else
        {
            on_pushButton_apply_2_clicked();
        }
        ui->toolButtonDiagnostics->setEnabled(false);
        ui->toolButtonCalibration->setEnabled(false);
        ui->toolButton_start->setIcon(QIcon{":/icons/stop.svg"});
        ui->toolButton_start->setToolTip(tr("Stop"));

    }
    else
    {
        if(ui->stackedWidget->currentIndex()==0)//diagnostics
        {
            switch (ui->stackedWidgetProtocolSettings->currentIndex())
            {
            case 0:
            {
                on_pushButton_apply_clicked();
                break;
            }
            case 1:
            {
                on_pushButton_linApply_clicked();
                break;
            }
            case 2:
            {
                on_pushButton_listen_clicked();
                break;
            }
            default:
            {
                sawarn<<"Wrong index.";
            }
            }
            ui->comboBoxProtocolSettings->setEnabled(true);
        }
        else
        {
            on_pushButton_apply_2_clicked();
        }
        ui->toolButtonDiagnostics->setEnabled(true);
        ui->toolButtonCalibration->setEnabled(true);
        ui->toolButton_start->setIcon(QIcon{":/icons/start .svg"});
        ui->toolButton_start->setToolTip(tr("Start"));
    }
}

void EcuWidget::on_toolButton_aboutUdsEcuSimulatoin_clicked()
{
    AboutDialog dialog(this);
    dialog.exec();
}

void EcuWidget::on_checkBox_calibrationEnableCanFD_clicked(bool checked)
{
    if(checked)
    {
        ui->checkBox_calibrationEnableBrs->setEnabled(true);
        ui->comboBox_calibrationCanFdBaudrate->setEnabled(true);
        ui->comboBox_calibrationCanFdDataLen->setEnabled(true);
        ui->label_23->setEnabled(true);
        ui->label_2->setEnabled(true);
        ui->labelEnableBrs_2->setEnabled(true);
    }
    else
    {
        ui->checkBox_calibrationEnableBrs->setEnabled(false);
        ui->comboBox_calibrationCanFdBaudrate->setEnabled(false);
        ui->comboBox_calibrationCanFdDataLen->setEnabled(false);
        ui->label_23->setEnabled(false);
        ui->label_2->setEnabled(false);
        ui->labelEnableBrs_2->setEnabled(false);
    }
}

void EcuWidget::on_lineEditDiagnosticResponseFilter_textChanged(const QString &arg1)
{
    findTableWidget(ui->tableWidget_canData,arg1);
}

void EcuWidget::on_lineEditCalibrationFilter_textChanged(const QString &arg1)
{
    findTableWidget(ui->tableWidget_CalibrationcanData,arg1);
}
