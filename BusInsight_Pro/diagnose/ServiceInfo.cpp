#include "ServiceInfo.h"
#include "QThread"
#include <QDebug>
#include <windows.h>
#include "diagnosewindow.h"
#include "wizbus_docan.h"
#include "wizbus_dolin.h"
#include <qdatetime.h>
#include <QFileInfo>
#include "srecfile.h"
#include "utils.h"
#include "appmessagebox.h"
#include "qprocess.h"
#include "lasaLog.h"
#include "checkdiagnosisnamecollision.h"
#include "wizbus_basic.h"
const int maxRecvTime =2000;

typedef Function<VKeyGenResultEx,const unsigned char*,unsigned int,const unsigned int,
const char*,unsigned char*,unsigned int,unsigned int&> dllFunc;


ModelItem:: ModelItem(DiagnoseWindow *window):m_window(window)
{
    qRegisterMetaType<QVariant*>("QVariant*");
}

ModelItem::ModelItem(const QString &nm, ItemKind kd, ModelItem* parent, DiagnoseWindow *window, bool creatFromConfig)
    :m_window(window),Name(nm),kind(kd),isEnable(false),m_parent(parent)
{
    qRegisterMetaType<QVariant*>("QVariant*");
    isExpand=false;
    if(creatFromConfig)
        return;
    switch(kd) {
    case RootItem:
    {
        auto chd=new ModelItem("Diagnostic Task 1",ModelItem::ServiceGroup,this,m_window);
        CheckDiagnosisNameCollision::addServiceGroup("Diagnostic Task 1");
        chd->userDefineData="0";
        chd->isExpand=true;
        this->child<<chd;
        chd=new ModelItem("New Diagnostic Task",ModelItem::NewGroup,this,m_window);
        chd->isExpand=false;
        this->child<<chd;
    }
        break;
    case ServiceGroup:
    {
        auto chd=new ModelItem("New Diagnostic Service",ModelItem::NewService,this,m_window);
        chd->userDefineData="0";
        chd->isExpand=false;
        this->child<<chd;
    }
        break;
    case ServiceItem:
    case NewGroup:
    case NewService:
        break;
    }
}

ModelItem::ModelItem(const QString &nm, int id, const QByteArray &initdata, const QByteArray &userData, DiagnoseWindow *window):
    m_window(window),Name(nm),kind(ServiceItem),isExpand(false),
    serviceId(id),isFunctionalRequest(false),
    userDefineData(userData),isEnable(true),state(STOPPED)
{
    qRegisterMetaType<QVariant*>("QVariant*");
    if(initdata.isEmpty()){
        switch(id)
        {
        case 0x10:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x11:
        case 0x2a:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x27:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x28:
            serviceData=QByteArrayLiteral("\x00");
            userDefineData=QByteArrayLiteral("\x00");
            break;
        case 0x2e:
        case 0x2f:
            serviceData=QByteArrayLiteral("\x00\x00");
            break;
        case 0x34:
        case 0x24:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x83:
        case 0x84:
        case 0x86:
        case 0x87:
            userDefineData=QByteArrayLiteral("\x00\x00");
            break;
        case 0x3e:
        case 0x85:
        case 0x19:
            serviceData=QByteArrayLiteral("\x00");
            break;
        case 0x14:
            serviceData=QByteArrayLiteral("\x00\x00\x00");
            useDataKind=2;
            break;
        case 0x22:
        case 0x3d:
            serviceData=QByteArrayLiteral("");
            break;
        case 0xFF: //此4个可能不需要发id，只发用户数据
            serviceData=QByteArrayLiteral("");
            useServiceId=false;
            break;
        case 0xFB:
        case 0xFC:
            useServiceId=false;
            userDefineData2.clear();
            userDefineData2.append("1;1;;;;0;");
        case 0xFD://此4个可能不需要发id，只发用户数据
            serviceData=QByteArrayLiteral("");
            useServiceId=false;
            break;
        case 0x23:
            serviceData=QByteArrayLiteral("\x11\x00\x00");
            break;
        case 0x2c:
            serviceData=QByteArrayLiteral("\x01\xF2\x00");
            break;
        case 0x31:
            serviceData=QByteArrayLiteral("\x00\x00\x00");
            break;
        case 0xfe: //delay ,serviceData 转化成整形量
            serviceData="100";
            break;
        }
    }else
        serviceData= initdata;
}

ModelItem::~ModelItem()
{
    qDeleteAll(child);
}

int ModelItem::parseFileToDownloadInfo(const QString &fileName,QList<PDownloadContent>& ret)
{
    if (fileName.endsWith("bin", Qt::CaseInsensitive)) {
        PDownloadContent dt(new DownloadContent);
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            return -1;
        }
        QDataStream stream(&file);
        dt->data.resize(file.size());
        stream.readRawData(dt->data.data(), file.size());
        ret.append(dt);
    } else if (fileName.endsWith("hex", Qt::CaseInsensitive)) {

        QString program = "srec_cat.exe";
        QFileInfo fileInfo(fileName);
        QFileInfo programInfo(program);
        if (!programInfo.exists()) {
            //            AppMessageBox::information(nullptr,tr("Tip"),tr("There are added signals that have been ignored."));
            return -1;
        }
        QString outputfileName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + ".s19";
        QStringList args;
        QSharedPointer<QProcess> m_process(new QProcess());
        args.append(fileName);
        args.append("-intel");
        args.append("-output");
        args.append(outputfileName);
        args.append("-Motorola");
        args.append("-address-length=3");
        m_process->start(program, args);
        parseFileToDownloadInfo(outputfileName,ret);
    } else if (fileName.endsWith("s19", Qt::CaseInsensitive)){
        QSharedPointer<SrecFile> m_pFullSrecordFile(new SrecFile());
        if (m_pFullSrecordFile->load(DllPath) == -1) {
            return -1;
        }

        QByteArray block;
        quint32 startAddr = 0;
        int index = 0;
        while (m_pFullSrecordFile->getNextContinuousBlock(&startAddr, &block) != -1) {
            PDownloadContent tmpDownloadContent(new DownloadContent);
            if(index==0)
            {
                tmpDownloadContent->dataFormatIdentifier = m_addressAndLengthFormatIdentifier;
                tmpDownloadContent->addressIdentifier = m_dataFormatIdentifier;
                tmpDownloadContent->memAddress = Utils::Base::hexString2ByteArray(QString::number(startAddr, 16));
                tmpDownloadContent->memSize = Utils::Base::hexString2ByteArray(QString::number(block.size(), 16));
                tmpDownloadContent->data.append(block);

                quint8 memAddressLength = m_addressAndLengthFormatIdentifier & 0x0F;
                tmpDownloadContent->memAddress = tmpDownloadContent->memAddress.rightJustified(memAddressLength, 0, true);

                quint8 memAddrSizeLength = (m_addressAndLengthFormatIdentifier >> 4) & 0x0F;
                tmpDownloadContent->memSize = tmpDownloadContent->memSize.rightJustified(memAddrSizeLength, 0, true);
            }
            else
            {
                tmpDownloadContent->dataFormatIdentifier = m_addressAndLengthFormatIdentifier;
                tmpDownloadContent->addressIdentifier = m_dataFormatIdentifier;
                tmpDownloadContent->memAddress = Utils::Base::hexString2ByteArray(QString::number(startAddr, 16));
                tmpDownloadContent->memSize = Utils::Base::hexString2ByteArray(QString::number(block.size(), 16));
                tmpDownloadContent->data.append(block);
            }
            ret.push_back(tmpDownloadContent);
            startAddr = startAddr + block.size();

            index++;
        }
    }
    return 0;
}


VKeyGenResultEx ModelItem::getKeyByDLL(const QByteArray& seed,QByteArray& retKey)
{
    QByteArrayList infoList=userDefineData2.split(';');
    uint accType=infoList[0].toUInt();
    QString funName("GenerateKeyEx");
    dllFunc func(infoList[4].data(),funName.toLatin1().data());
    func.resolveFunction();

    QByteArray variant=QByteArray::fromHex(infoList[6]);
    if(variant.isEmpty())
    {
        variant=QByteArray::fromHex("3C8FECA1B9C69ABB2D6D778FCBF1F679");
    }
    if(!func.adress())
    {
        tagCalSeedInfo info;

        memset(&info,0,sizeof(tagCalSeedInfo));
        info.iSeedArrSize=seed.size();
        memcpy(info.seed,seed.data(),seed.size());
        memcpy(info.ipVariant,variant.data(),variant.size());
        info.iSecurityLevel=accType;
        strcpy(info.dllPath,infoList[4].data());

        tagCalKeyResult key;
        if(m_window->sendSeedCakKey32(info,key))
        {
            if(key.calRet==KGRE_Ok)
            {
                retKey.clear();
                retKey.append((char*)key.key,key.realkeySize);
                return KGRE_Ok;
            }
            else
                return KGRE_CalKeyByteExe32Fail;
        }
        return KGRE_OPEN_32EXEFAIL;
    }

    QByteArray keyData(64, 0); //assume the size of the key equals size of seed
    unsigned int oActualKeyArraySize = 0;
    VKeyGenResultEx ret = func(reinterpret_cast<const unsigned char*>(seed.data()),seed.size(),accType,variant.data(), (unsigned char*)keyData.data(), keyData.size(), oActualKeyArraySize);
    keyData=keyData.left(oActualKeyArraySize);
    retKey.clear();
    retKey.append(keyData);
    return ret;
}

void ModelItem::startDiagnose(int protocol,const QString &namestr,int option,DiagnoseScriptPara &scriptPara)
{
    QString path;
    auto ret{scriptPara.result};
    QByteArray serviceDataFromScript;
    if(ret.canConvert<QVariantList>())
    {
        QSequentialIterable iterable = ret.value<QSequentialIterable>();
        serviceDataFromScript=QByteArray::fromHex(iterable.at(1).toString().toUtf8());
        sabug<<"serviceDataFromScript:"<<serviceDataFromScript.toHex();
    }

    scriptPara.result.clear();
    getDiagnosticServicePath(path);
    if(kind!=ModelItem::ServiceItem)
        return;
    if(serviceId==0xfe)
    {
        QThread::msleep(serviceData.toInt());
        return;
    }
    QByteArray name=namestr.toLatin1();
    CodeString resultCode;
    QString retString;
    if(serviceId==0xfd)
    {
        setServiceState(RUNNING);
        QList<PDownloadContent> dataTotx;
        if(parseFileToDownloadInfo(DllPath,dataTotx)!=0)//解析失败
        {
            if(m_window->getIsDignosing())
            {
                m_window->stopGrpService();
            }
            return;
        }
        for(auto& data:dataTotx)
        {
            //发送"$34 - Request Download"服务
            ModelItem item(this->m_window);
            item.serviceId=0x34;
            item.useDataKind=0;
            item.serviceData.append(data->dataFormatIdentifier);
            item.serviceData.append(data->addressIdentifier);
            item.serviceData.append(data->memAddress);
            item.serviceData.append(data->memSize);

            QByteArray arr=item.getTxData(serviceDataFromScript);
            sabug<<"arr:"<<arr;

            switch(protocol){
            case 0: //CAN
            {
                wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
                int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                QString serviceName;
                getDiagnosticServicePath(serviceName);
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),
                                          Q_ARG(const QString&,retString)
                                          );
                assertRet(ret);
                QThread::msleep(100);
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),
                                          Q_ARG(const QString&,retString)
                                          );
                //判断是否正反馈
                assertRet(ret);
                QByteArray m_data;
                QByteArray byteArray(reinterpret_cast<char*>(response), sz);
                if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                    // e.g. 71(0x31+0x40) 01 02 03
                    if (byteArray.size() > 1) {
                        m_data = byteArray.mid(1);
                    }
                } else {
                    if (byteArray.size() < 3) {  //负响应
                        if(m_window->getIsDignosing())
                        {
                            m_window->stopGrpService();
                        }
                        return;
                    }
                }

                if (m_data.size() <= 2) {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }

                QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
                quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
                if (maxNumberOfBlockLength == 0) {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }

                //发送"$36 - Transfer Data"服务
                item.serviceId = 0x36;
                item.useDataKind=0;
                item.serviceData.clear();
                int pos = 0;
                quint8 blockSequence = 1;
                while (pos < data->data.size()) {
                    QByteArray rawData = data->data.mid(pos, maxNumberOfBlockLength - 2);
                    pos += (maxNumberOfBlockLength - 2);

                    item.serviceData.append(blockSequence);
                    item.serviceData.append(rawData);
                    QByteArray arr=item.getTxData(serviceDataFromScript);

                    wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
                    int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
                    QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);
                    retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,name),
                                              Q_ARG(bool,false),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    assertRet(ret);
                    QThread::msleep(100);
                    wb_uint8_t response[4096];
                    wb_uint16_t sz=sizeof(response);
                    ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                              Q_ARG(bool,true),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));

                    //判断是否超时
                    assertRet(ret);
                    blockSequence++;
                    if (blockSequence % 0xFF == 0) {
                        QCoreApplication::processEvents();
                    }
                }

                //发送$37 - Request Transfer Exit服务
                item.serviceId = 0x37;
                item.useDataKind=0;
                item.serviceData.clear();
                QByteArray arr=item.getTxData(serviceDataFromScript);
                {
                    wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
                    ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,name),
                                              Q_ARG(bool,false),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    assertRet(ret);
                    QThread::msleep(100);
                    wb_uint8_t response[4096];
                    wb_uint16_t sz=sizeof(response);
                    ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                              Q_ARG(bool,true),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));

                    //判断是否是正反馈
                    assertRet(ret);
                }

            }
                break;
            case 1: //lin
            {
                int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QString serviceName;
                getDiagnosticServicePath(serviceName);
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QThread::msleep(option);
                wb_uint8_t id ,nad;
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));


                //判断是否正反馈
                assertRet(ret);
                QByteArray m_data;
                QByteArray byteArray(reinterpret_cast<char*>(response), sz);
                if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                    // e.g. 71(0x31+0x40) 01 02 03
                    if (byteArray.size() > 1) {
                        m_data = byteArray.mid(1);
                    }
                } else {
                    if (byteArray.size() < 3) {  //负响应
                        if(m_window->getIsDignosing())
                        {
                            m_window->stopGrpService();
                        }
                        return;
                    }
                }

                if (m_data.size() <= 2) {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }

                QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
                quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
                if (maxNumberOfBlockLength == 0) {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }

                //发送"$36 - Transfer Data"服务
                item.serviceId = 0x36;
                item.useDataKind=0;
                item.serviceData.clear();
                int pos = 0;
                quint8 blockSequence = 1;
                while (pos < data->data.size()) {
                    QByteArray rawData = data->data.mid(pos, maxNumberOfBlockLength - 2);
                    pos += (maxNumberOfBlockLength - 2);

                    item.serviceData.append(blockSequence);
                    item.serviceData.append(rawData);
                    QByteArray arr=item.getTxData(serviceDataFromScript);

                    int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                    QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,name),
                                              Q_ARG(bool,false),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    assertRet(ret);
                    QThread::msleep(option);
                    wb_uint8_t id ,nad;
                    wb_uint8_t response[4096];
                    wb_uint16_t sz=sizeof(response);
                    ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                              Q_ARG(bool,true),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));

                    //判断是否超时
                    assertRet(ret);
                    blockSequence++;
                    if (blockSequence % 0xFF == 0) {
                        QCoreApplication::processEvents();
                    }
                }

                //发送$37 - Request Transfer Exit服务
                item.serviceId = 0x37;
                item.useDataKind=0;
                item.serviceData.clear();
                QByteArray arr=item.getTxData(serviceDataFromScript);
                {
                    int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,name),
                                              Q_ARG(bool,false),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    assertRet(ret);
                    QThread::msleep(option);
                    wb_uint8_t id ,nad;
                    wb_uint8_t response[4096];
                    wb_uint16_t sz=sizeof(response);
                    ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                              Q_ARG(bool,true),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));

                    //判断是否是正反馈
                    assertRet(ret);
                }
            }
                break;

            case 2:
            {
                int ackType=-1,nackCode=-1;
                char response[4096];
                int respSz=sizeof(response);
                int realRetSize{0};

                int ret=sendRequestWaitResponse(m_window->getInstance(),
                                                serviceId,
                                                arr.data()+1,
                                                arr.size()-1
                                                ,&ackType,
                                                &nackCode,
                                                response,
                                                respSz,
                                                &realRetSize);
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QString serviceName;
                getDiagnosticServicePath(serviceName);
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                QByteArray m_data;
                QByteArray byteArray(reinterpret_cast<char*>(response), realRetSize);
                if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                    // e.g. 71(0x31+0x40) 01 02 03
                    if (byteArray.size() > 1) {
                        m_data = byteArray.mid(1);
                    }
                } else {
                    if (byteArray.size() < 3) {  //负响应
                        if(m_window->getIsDignosing())
                        {
                            m_window->stopGrpService();
                        }
                        return;
                    }
                }

                if (m_data.size() <= 2) {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }

                QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
                quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
                if (maxNumberOfBlockLength == 0) {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }

                //发送"$36 - Transfer Data"服务
                item.serviceId = 0x36;
                item.useDataKind=0;
                item.serviceData.clear();
                int pos = 0;
                quint8 blockSequence = 1;
                while (pos < data->data.size()) {
                    QByteArray rawData = data->data.mid(pos, maxNumberOfBlockLength - 2);
                    pos += (maxNumberOfBlockLength - 2);

                    item.serviceData.append(blockSequence);
                    item.serviceData.append(rawData);
                    QByteArray arr=item.getTxData(serviceDataFromScript);
                    nackCode=-1,ackType=-1;

                    int ret=sendRequestWaitResponse(m_window->getInstance(),serviceId,arr.data()+1,arr.size()-1
                                                    ,&ackType,&nackCode,response,respSz,&realRetSize);
                    QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,name),
                                              Q_ARG(bool,false),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    assertRet(ret);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                              Q_ARG(bool,true),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    blockSequence++;
                    if (blockSequence % 0xFF == 0) {
                        QCoreApplication::processEvents();
                    }
                }

                //发送$37 - Request Transfer Exit服务
                item.serviceId = 0x37;
                item.useDataKind=0;
                item.serviceData.clear();
                QByteArray arr=item.getTxData(serviceDataFromScript);
                {
                    ackType=-1,nackCode=-1;
                    int ret=sendRequestWaitResponse(m_window->getInstance(),serviceId,arr.data()+1,arr.size()-1
                                                    ,&ackType,&nackCode,response,respSz,&realRetSize);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,name),
                                              Q_ARG(bool,false),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));
                    assertRet(ret);
                    QThread::msleep(option);
                    time=QTime::currentTime().toString("hh:mm:ss.zzz");
                    QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                              Q_ARG(const QString&,time),
                                              Q_ARG(const QString&,serviceName),
                                              Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                              Q_ARG(bool,true),
                                              Q_ARG(int,ret),Q_ARG(const QString&,retString));

                    //判断是否是正反馈
                    assertRet(ret);

                }
            }
                return;
            }

            if(serviceId==0xfb)
            {
                setServiceState(RUNNING);
                for(auto& data : m_didList)
                {
                    //"$2E - Write Data By Identifier"
                    ModelItem item(this->m_window);
                    item.serviceId=0x2e;
                    item.useDataKind=0;

                    quint16 dataLen = data.data.size();
                    item.serviceData.append((data.id >> 8) & 0xFF);
                    item.serviceData.append((data.id) & 0xFF);
                    item.serviceData.append((dataLen >> 8) & 0xFF);
                    item.serviceData.append((dataLen) & 0xFF);
                    item.serviceData.append(data.data);
                    QByteArray arr=item.getTxData(serviceDataFromScript);

                    switch(protocol){
                    case 0:
                    {
                        wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
                        int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
                        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                        QString serviceName;
                        getDiagnosticServicePath(serviceName);
                        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                                  Q_ARG(const QString&,time),
                                                  Q_ARG(const QString&,serviceName),
                                                  Q_ARG(const QByteArray&,name),
                                                  Q_ARG(bool,false),
                                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
                        assertRet(ret);
                        QThread::msleep(100);
                        wb_uint8_t response[4096];
                        wb_uint16_t sz=sizeof(response);
                        ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
                        time=QTime::currentTime().toString("hh:mm:ss.zzz");
                        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                                  Q_ARG(const QString&,time),
                                                  Q_ARG(const QString&,serviceName),
                                                  Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                                  Q_ARG(bool,true),
                                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
                        assertRet(ret);
                        return;
                    }
                        break;
                    case 1:
                    {
                        int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                        QString serviceName;
                        getDiagnosticServicePath(serviceName);
                        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                                  Q_ARG(const QString&,time),
                                                  Q_ARG(const QString&,serviceName),
                                                  Q_ARG(const QByteArray&,name),
                                                  Q_ARG(bool,false),
                                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
                        assertRet(ret);
                        if(noResponse)
                            return;
                        QThread::msleep(option);
                        wbSendDoLinData(name.data(),nullptr,0);
                        wb_uint8_t id ,nad;
                        wb_uint8_t response[4096];
                        wb_uint16_t respSz=sizeof(response);
                        ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,maxRecvTime);
                        time=QTime::currentTime().toString("hh:mm:ss.zzz");
                        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                                  Q_ARG(const QString&,time),
                                                  Q_ARG(const QString&,serviceName),
                                                  Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                                  Q_ARG(bool,true),
                                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
                        assertRet(ret);
                        return ;
                    }
                        break;
                    case 2:
                    {
                        int ackType=-1,nackCode=-1;
                        char response[4096];
                        int respSz=sizeof(response);
                        int realRetSize;
                        int ret=sendRequestWaitResponse(m_window->getInstance(),serviceId,arr.data()+1,arr.size()-1
                                                        ,&ackType,&nackCode,response,respSz,&realRetSize);
                        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                        parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                        QString serviceName;
                        getDiagnosticServicePath(serviceName);
                        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                                  Q_ARG(const QString&,time),
                                                  Q_ARG(const QString&,serviceName),
                                                  Q_ARG(const QByteArray&,arr),
                                                  Q_ARG(bool,false),
                                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
                        if(nackCode==-1)
                        {
                            if(m_window->getIsDignosing())
                            {
                                m_window->stopGrpService();
                            }
                            return;
                        }

                        time=QTime::currentTime().toString("hh:mm:ss.zzz");

                        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                                  Q_ARG(const QString&,time),
                                                  Q_ARG(const QString&,serviceName),
                                                  Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                                  Q_ARG(bool,true),
                                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));

                        return ;
                    }

                    }
                }
            }
            return;
        }
    }

    if(serviceId==0xfc)
    {
        updateUserData(true);
        QByteArrayList infoList=userDefineData2.split(';');
        QByteArray data=getTxData(serviceDataFromScript);;
        sabug<<"data:"<<data;
        switch(protocol)
        {
        case 0:
        {
            wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
            int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)data.data(),data.size(),option);
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QString serviceName;
            getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QThread::msleep(100);
            wb_uint8_t response[4096];
            wb_uint16_t sz=sizeof(response);
            ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QByteArray seed=QByteArray::fromRawData(reinterpret_cast<char*>(response),sz);
            seed=seed.right(seed.size() - 2);
            QByteArray key=infoList[3];
            if(infoList[1].isEmpty())
            {
                QMetaObject::invokeMethod(m_window,"showKeyOrDllLoadErrorDialog");
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            if(!infoList[1].toInt())
            {
                ret = getKeyByDLL(seed,key);
                // 通过种子计算key值错误弹窗提醒，如果这个服务是通过组的形式运行就停止该组诊断服务
                if(ret)
                {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    QMetaObject::invokeMethod(m_window,"showKeyValueCalculationFailurePromptBox",
                                              Q_ARG(int,ret));
                    return;
                }
            }
            if(key.isEmpty())
            {
                QMetaObject::invokeMethod(m_window,"showKeyOrDllErrorDialog");
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }
            updateUserData(false,key);
            data=getTxData(serviceDataFromScript);
            ret=wbSendDoCanData(name.data(),(wb_uint8_t*)data.data(),data.size(),option);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QThread::msleep(100);
            ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
            if(sz==0)
                return;
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            return ;
        }

        case 1:
        {
            int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QString serviceName;
            getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QThread::msleep(option);
            wbSendDoLinData(name.data(),nullptr,0);
            wb_uint8_t id ,nad;
            wb_uint8_t response[4096];
            wb_uint16_t respSz=sizeof(response);
            ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,maxRecvTime);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QByteArray seed=QByteArray::fromRawData(reinterpret_cast<const char*>(response),respSz);
            seed=seed.right(seed.size() - 2);
            QByteArray key=infoList[3];
            if(infoList[1].isEmpty())
            {
                QMetaObject::invokeMethod(m_window,"showKeyOrDllLoadErrorDialog");
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }
            if(!infoList[1].toInt())
            {
                ret = getKeyByDLL(seed,key);
                if(ret)
                {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    QMetaObject::invokeMethod(m_window,"showKeyValueCalculationFailurePromptBox",
                                              Q_ARG(int,ret));
                    return;
                }
            }
            if(key.isEmpty())
            {
                QMetaObject::invokeMethod(m_window,"showKeyOrDllErrorDialog");
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }
            updateUserData(false,key);
            data=getTxData(serviceDataFromScript);
            ret=wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QThread::msleep(option);
            wbSendDoLinData(name.data(),nullptr,0);
            memset(response,0,sizeof (response));
            respSz=sizeof(response);
            ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,maxRecvTime);
            if(respSz==0)
                return;
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            return ;
        }
            break;
        case 2: //DOIP
        {
            int ackType=-1,nackCode=-1;
            char response[4096];
            int respSz=sizeof(response);
            int realRetSize;
            //发送seed request
            int ret=sendRequestWaitResponse(m_window->getInstance(),0x27,data.data()+1,data.size()-1
                                            ,&ackType,&nackCode,response,respSz,&realRetSize);
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QString serviceName;
            getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            //ret不为0，没有成功接收到种子
            assertRet(ret);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            QByteArray seed=QByteArray::fromRawData(reinterpret_cast<char*>(response),realRetSize);
            seed=seed.right(seed.size() - 2);
            QByteArray key=infoList[3];
            if(infoList[1].isEmpty())
            {
                QMetaObject::invokeMethod(m_window,"showKeyOrDllLoadErrorDialog");
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }
            if(!infoList[1].toInt())
            {
                ret = getKeyByDLL(seed,key);
                if(ret)
                {
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    QMetaObject::invokeMethod(m_window,"showKeyValueCalculationFailurePromptBox",
                                              Q_ARG(int,ret));
                    return;
                }
            }
            if(key.isEmpty())
            {
                QMetaObject::invokeMethod(m_window,"showKeyOrDllErrorDialog");
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }
            updateUserData(false,key);
            data=getTxData(serviceDataFromScript);
            ret=sendRequestWaitResponse(m_window->getInstance(),0x27,data.data()+1,data.size()-1
                                        ,&ackType,&nackCode,response,respSz,&realRetSize);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            //ret不为0，没有成功接收到种子
            assertRet(ret);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));


            return ;
        }
        }
        return;
    }
    switch(protocol)
    {
    case 0:
    {
        wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
        QByteArray data=getTxData(serviceDataFromScript);
        int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)data.data(),data.size(),option);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QString serviceName;
        getDiagnosticServicePath(serviceName);
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        assertRet(ret);
        if(noResponse)
            return ;
        QThread::msleep(100);
        wb_uint8_t response[4096];
        wb_uint16_t sz=sizeof(response);
        ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        if(response[0]==0x7f&&response[2]==0x78) //对方发否定响应的等待，继续接收消息
        {
            wb_uint16_t sz=sizeof(response);
            ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime*4);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
        }
        QString servicePath;
        if(!getDiagnosticServicePath(servicePath))
            return;
        if(scriptPara.isTask)
        {
            QMetaObject::invokeMethod(m_window,"callPythonScript",
                                      Qt::BlockingQueuedConnection,
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(QString,servicePath),
                                      Q_ARG(QVariant*,&scriptPara.result));
        }
        else
        {
            QMetaObject::invokeMethod(m_window,"callPythonScript",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(QString,servicePath),
                                      Q_ARG(QVariant*,&scriptPara.result));
        }
        scriptPara.response=ret;
        assertRet(ret);

        return ;

    }
        break;
    case 1:
    {
        QByteArray data=getTxData(serviceDataFromScript);
        int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QString serviceName;
        getDiagnosticServicePath(serviceName);
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        assertRet(ret);
        if(noResponse)
            return;
        QThread::msleep(option);
        wbSendDoLinData(name.data(),nullptr,0);
        wb_uint8_t id ,nad;
        wb_uint8_t response[4096];
        wb_uint16_t respSz=sizeof(response);
        ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,maxRecvTime);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        if(response[0]==0x7f&&response[2]==0x78){ //下位机上报等待
            wbSendDoLinData(name.data(),nullptr,0);
            respSz=sizeof(response);
            ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,maxRecvTime*4);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
        }
        QString servicePath;
        if(!getDiagnosticServicePath(servicePath))
            return;
        if(scriptPara.isTask)
        {
            QMetaObject::invokeMethod(m_window,"callPythonScript",
                                      Qt::BlockingQueuedConnection,
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(QString,servicePath),
                                      Q_ARG(QVariant*,&scriptPara.result));
        }
        else
        {
            QMetaObject::invokeMethod(m_window,"callPythonScript",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(QString,servicePath),
                                      Q_ARG(QVariant*,&scriptPara.result));
        }
        scriptPara.response=ret;
        assertRet(ret);
        return ;
    }
        break;
    case 2: //DOIP
    {
        QByteArray data=getTxData(serviceDataFromScript);
        int ackType=-1,nackCode=-1;
        char response[4096];
        int respSz=sizeof(response);
        int realRetSize{0};
        int ret=sendRequestWaitResponse(m_window->getInstance(),serviceId,data.data()+1,data.size()-1
                                        ,&ackType,&nackCode,response,respSz,&realRetSize);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QString serviceName;
        getDiagnosticServicePath(serviceName);
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        QString servicePath;
        if(!getDiagnosticServicePath(servicePath))
            return;

        if(scriptPara.isTask)
        {
            QMetaObject::invokeMethod(m_window,"callPythonScript",
                                      Qt::BlockingQueuedConnection,
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(QString,servicePath),
                                      Q_ARG(QVariant*,&scriptPara.result));
        }
        else
        {
            QMetaObject::invokeMethod(m_window,"callPythonScript",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(QString,servicePath),
                                      Q_ARG(QVariant*,&scriptPara.result));
        }
        scriptPara.response=ret;
        assertRet(ret);
        if(noResponse)
            return ;
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        return ;
    }
    }
    return;
}

void ModelItem::setServiceState(ServiceState s)
{
    state=s;
}

QByteArray ModelItem::getTxData(const QByteArray &scriptServiceData) const
{
    auto tmp{userDefineData};
    QByteArray userDefineData{tmp};
    auto tmp2{userDefineData2};
    QByteArray userDefineData2{tmp2};
    if(!scriptServiceData.isEmpty())
    {
        userDefineData=userDefineData2=scriptServiceData;
    }
    QByteArray ret;
    if(serviceId==0xfc)
        ret.append(0x27);
    if(useServiceId)
        ret.append(serviceId);
    switch(serviceId)
    {
    case 0x2f:
        ret.append(serviceData);
        if(otherBool1)
        {
            ret.append(comboxIndex);
            if(comboxIndex==3)
                ret.append(userDefineData2);
            if(otherBool2)
                ret.append(userDefineData);
        }

        break;
    default:
        switch (useDataKind) {
        case 0:
            ret.append(serviceData).append(userDefineData);
            break;
        case 1:
            ret.append(userDefineData);

            break;
        case 2:
            ret.append(serviceData);
            break;
        default:
            break;
        }

        break;
    }
    return ret;
}
void ModelItem::updateUserData(bool isRequestSeed,QByteArray key)
{
    QByteArrayList infoList=userDefineData2.split(';');
    if(infoList[5].isEmpty())
        return;
    bool isSupressed=infoList[5].toInt()==0?false:true;
    serviceData.clear();
    if(infoList[0].isEmpty())
        return;
    quint8 accessType=infoList[0].toUInt();
    if(!isRequestSeed)
    {
        accessType++;
        accessType=isSupressed==true ? (accessType | (1 << 7)) : (accessType & ~(1 << 7));
    }
    serviceData.append(accessType);
    userDefineData.clear();
    if ((accessType % 2) == 0) {
        userDefineData.append(key);
    } else {
        if(infoList[2].isEmpty())
            return;
        userDefineData.append(infoList[2]);
    }
}

void ModelItem::assertRet(int retVal)
{
    if(retVal)
    {
        if(m_window->getIsDignosing())
        {
            m_window->stopGrpService();
        }
        return;
    }
}

void ModelItem::setRecvDiagData(const QByteArray &data)
{
    receivedDiagData=data;
    if(recvDataCallBack)
        recvDataCallBack(data);
}

QList<ModelItem*> ModelItem::getServiceInGroup()
{
    if(kind!=ServiceGroup)
        return QList<ModelItem *>();
    return child;
}

QList<ModelItem *> ModelItem::getAllServiceGroup()
{
    if(kind!=RootItem)
        return QList<ModelItem *>();
    return child;
}

bool ModelItem::getDiagnosticServicePath(QString &servicePath)
{
    if(kind==ServiceGroup)
    {
        QStringList pathList;
        if(!this->m_window)
        {
            return false;
        }
        QString dagWnName=this->m_window->windowName;
        pathList.append(dagWnName);
        QString taskName=this->Name;
        pathList.append(taskName);
        servicePath=pathList.join(".");
    }
    else if(kind==ServiceItem)
    {
        QStringList pathList;
        if(!this->m_window)
            return false;
        QString dagWnName=this->m_window->windowName;
        pathList.append(dagWnName);
        if(!this->m_parent)
            return false;
        QString taskName=this->m_parent->Name;
        pathList.append(taskName);
        QString serviceName=QString::number(serviceId,16).toUpper()+"_"+this->Name;
        pathList.append(serviceName);
        servicePath=pathList.join(".");
    }
    else
        return false;
    return true;
}


