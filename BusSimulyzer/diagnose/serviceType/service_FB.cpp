#include "service_FB.h"
#include "ui_service_FB.h"
#include "SDev_Common.h"
#include "SDev_CAN.h"
#include "SDev_LIN.h"
#include "SDeviceDoip.h"
#include "diagnosewindow.h"
#include "ServiceInfo.h"
#include <QStandardItem>
#include <QFileDialog>
#include <QTime>
#include <QThread>
#include <QDataStream>

const int maxRecvTime=2000;

void preCallPythonScript(const ModelItem* tmpitem,const QString &time,const QByteArray &arr,bool flag,const QString &serviceName,DiagnoseScriptPara &scriptPara,int ret)
{
    if(scriptPara.isTask)
    {
        QMetaObject::invokeMethod(tmpitem->m_window,"callPythonScript",
                                  Qt::BlockingQueuedConnection,
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QByteArray&,arr),
                                  Q_ARG(bool,flag),
                                  Q_ARG(int,ret),
                                  Q_ARG(QString,serviceName),
                                  Q_ARG(QVariant*,&scriptPara.result));
    }
    else
    {
        QMetaObject::invokeMethod(tmpitem->m_window,"callPythonScript",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QByteArray&,arr),
                                  Q_ARG(bool,flag),
                                  Q_ARG(int,ret),
                                  Q_ARG(QString,serviceName),
                                  Q_ARG(QVariant*,&scriptPara.result));
    }
    scriptPara.response=ret;
}

void Service_FB::preparedLoadService(ModelItem *item)
{
    int start=0;
    QStringList idDataList,valueDataList;
    while(start<item->userDefineData.size())
    {
        idDataList<<QString("0x%1").arg(QString(item->userDefineData.mid(start,2).toHex()));
        start+=2;
    }
    QDataStream stream(&item->userDefineData2,QIODevice::ReadOnly);
    QList<QPair<QString,QByteArray>> loadResult;
    int i=0;
    while(!stream.atEnd())
    {
        QByteArray tempData;
        stream >> tempData;
        if(i>=idDataList.size())
            break;
        QPair<QString,QByteArray> result={idDataList[i++],tempData};
        loadResult.append(result);
    }
    item->m_didList.clear();
    for(auto &did:loadResult)
    {
        quint16 identifier=did.first.toUInt(nullptr,16);
        DIDData data;
        data.id=identifier;
        data.data=did.second;
        item->m_didList.append(data);
    }
}

Service_FB::Service_FB(ModelItem* item,QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_FB),m_readDIDModel(new  QStandardItemModel(0,3,this))
{
    ui->setupUi(this);

    initReadDIDService();

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
}

Service_FB::~Service_FB()
{
    delete ui;
}

void Service_FB::startDiagnose(int protocol,const QByteArray &name,int option,DiagnoseScriptPara &scriptPara,const ModelItem *tmpitem)
{
    CodeString resultCode;
    QString retString;
    for(auto& data : tmpitem->m_didList)
    {
        //"$2E - Write Data By Identifier"
        ModelItem item(tmpitem->m_window);
        item.serviceId=0x2e;
        item.useDataKind=0;

        quint16 dataLen = data.data.size();
        item.serviceData.append((data.id >> 8) & 0xFF);
        item.serviceData.append((data.id) & 0xFF);
        item.serviceData.append((dataLen >> 8) & 0xFF);
        item.serviceData.append((dataLen) & 0xFF);
        item.serviceData.append(data.data);
        QByteArray arr=item.getTxData();

        switch(protocol){
        case 0:
        {
            SDev_SetDoCanIds(name.data(),tmpitem->internalRequestId,tmpitem->intermalResponseId);
            uint8_t recvNRC78=0;
            uint8_t respData[4096];
            uint16_t respLen=4096;
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            SDev_SetDoCanIds(name.data(),tmpitem->internalRequestId,tmpitem->intermalResponseId);
            int ret=SDev_SendDoCanDataWaitResp(name.data(),(c_uint8_t*)arr.data(),arr.size(),option,
                                            1000,true,1000,10000,&recvNRC78,respData,&respLen);

            parseReturnCodeToString(ret,resultCode);
            retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QString serviceName;
            tmpitem->getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,arr),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(tmpitem->m_window,ret);
            QThread::msleep(100);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);
            retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)respData,respLen)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            preCallPythonScript(tmpitem,time,QByteArray((char*)respData,respLen),true,serviceName,scriptPara,ret);
            if(ret)
            {
                if(item.m_window->getIsDignosing())
                {
                    item.m_window->stopGrpService();
                }
                return;
            }
        }
        break;
        case 1:
        {
            c_uint8_t nrcTimes=0;
            c_uint8_t nad;
            c_uint8_t response[4096];
            c_uint16_t respSz=sizeof(response);
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            int ret=SDev_SendDoLinDataWaitResp(name.data(),
                                              (c_uint8_t*)arr.data(),
                                              arr.size(),false,1000*30,!tmpitem->noResponse,option,
                                              maxRecvTime,maxRecvTime*5,&nrcTimes,&nad,response,&respSz);
            parseReturnCodeToString(ret,resultCode);
            retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QString serviceName;
            tmpitem->getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,arr),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            if(tmpitem->noResponse)
                return;
            QThread::msleep(option);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,respSz),true,serviceName,scriptPara,ret);
            if(ret)
            {
                if(item.m_window->getIsDignosing())
                {
                    item.m_window->stopGrpService();
                }
                return;
            }
        }
        break;
        case 2:
        {
            int ackType,nackCode;
            char response[4096];
            int respSize=sizeof(response);
            int realRetSize=0;

            int ret=sendRequestWaitResponse(item.m_window->getInstance(),item.serviceId,
                                            arr.data()+1,arr.size()-1,&ackType,&nackCode,
                                            response,respSize,&realRetSize);
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseDoIpReturnCodeToString(ret,resultCode);
            retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QString serviceName;
            tmpitem->getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,arr),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            // 显示诊断结果
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,realRetSize),true,serviceName,scriptPara,ret);
            if(ret)
            {
                if(item.m_window->getIsDignosing())
                {
                    item.m_window->stopGrpService();
                }
                return;
            }
        }

        }
    }
}

QString Service_FB::formatByteArray(const QByteArray *pba)
{

    QString tempStr;

    for (int i = 0; i < pba->count(); i++)
    {
        tempStr.append(formatHexNumber(pba->at(i)&0xFF));
        if (i < pba->count()-1)
            tempStr.append(" ");
    }
    return tempStr;

}

QString Service_FB::formatHexNumber(uint64_t input)
{

    if (input < 256)
        return QString::number(input, 16).toUpper().rightJustified(2,'0');
    if (input < 65536)
        return QString::number(input, 16).toUpper().rightJustified(4,'0');
    if (input < 4294967296)
        return QString::number(input, 16).toUpper().rightJustified(8,'0');
    return QString::number(input, 16).toUpper().rightJustified(16,'0');
}

void Service_FB::initReadDIDService()
{
    QStringList header;
    header<<"index"<<"DID"<<"value";
    m_readDIDModel->setHorizontalHeaderLabels(header);
    ui->tblViewDataIdentifierList0xFB->setModel(m_readDIDModel);

    //添加配置显示
    int start=0;
    QStringList list,list2;
    while(start<item->userDefineData.size())
    {
        list<<QString("0x%1").arg(QString(item->userDefineData.mid(start,2).toHex()));
        start+=2;
    }
    QList<QByteArray> restoredDataList; // 用于存储解析出的所有 QByteArray
    QByteArray tempData;
    QDataStream stream(&item->userDefineData2,QIODevice::ReadOnly);
    QList<QPair<QString,QByteArray>> loadResult;
    // 循环读取所有数据，直到流结束
    int i=0;
    while (!stream.atEnd()) {
        stream >> tempData; // 读取一个 QByteArray
        if(i>=list.size())
            break;
        QPair<QString,QByteArray> result={list[i++],tempData};
        loadResult.append(result);
    }
    configDidPairItem(loadResult);
    itemDataChanged();
    connect(m_readDIDModel,&QStandardItemModel::itemChanged,this,&Service_FB::itemDataChanged);
}

void Service_FB::updateReadDIDTableblViewIndex()
{
    int rowCount = m_readDIDModel->rowCount();
    int index = 0;
    while (index < rowCount) {
        QStandardItem *item = m_readDIDModel->item(index, 0);
        item->setText(QString::number(index));
        item->setTextAlignment(Qt::AlignCenter);
        index++;
    }
}

void Service_FB::addItemsList(const QStringList &list)
{
    item->userDefineData.clear();
    item->userDefineData2.clear();
    for(auto& str:list)
    {
        QList<QStandardItem *> standardItem;
        QStandardItem *index = new QStandardItem("");
        QStandardItem *id = new QStandardItem(str);
        QStandardItem *value = new QStandardItem("0x0000");

        index->setEditable(false);
        index->setTextAlignment(Qt::AlignCenter);
        id->setTextAlignment(Qt::AlignCenter);
        value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        standardItem.append(index);
        standardItem.append(id);
        standardItem.append(value);

        //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
        m_readDIDModel->insertRow(m_readDIDModel->rowCount(), standardItem);
    }
    updateReadDIDTableblViewIndex();
}

void Service_FB::configDidPairItem(const QList<QPair<QString, QByteArray>>& didlist)
{
    for(auto &did:didlist)
    {
        auto didId=did.first;
        auto didValue=did.second;
        QList<QStandardItem *> standardItem;
        QStandardItem *index = new QStandardItem("");
        QStandardItem *id = new QStandardItem(didId);
        QStandardItem *value = new QStandardItem(didValue.toHex().data());

        index->setEditable(false);
        index->setTextAlignment(Qt::AlignCenter);
        id->setTextAlignment(Qt::AlignCenter);
//        value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        standardItem.append(index);
        standardItem.append(id);
        standardItem.append(value);
        QByteArray didvalue=didValue;
        //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
        m_readDIDModel->insertRow(m_readDIDModel->rowCount(), standardItem);
    }
    updateReadDIDTableblViewIndex();
}

void Service_FB::itemDataChanged()
{
    //get data from model

    QList<DIDData> list;
    for (int i = 0; i < m_readDIDModel->rowCount(); i++) {
        QStandardItem *itemId = m_readDIDModel->item(i, 1);
        if (nullptr == itemId) {
            continue;
        }
        itemId->setTextAlignment(Qt::AlignCenter);
        QString str = "0x" + QString("%1").arg(itemId->text().toUShort(nullptr, 16), 4, 16, QLatin1Char('0')).toUpper();
        itemId->setText(str);
        QStandardItem *itemData = m_readDIDModel->item(i, 2);
        if (nullptr == itemData) {
            continue;
        }
        if(itemData->text().isEmpty())
        {
            itemData->setText("0000");
        }
        QString strData = itemData->text();
        QByteArray ba = hexString2ByteArray(strData);
        itemData->setText(formatByteArray(&ba));
        itemData->setTextAlignment(Qt::AlignCenter);
        DIDData didData;
        bool ok = false;
        didData.id = itemId->text().toUShort(&ok, 16);
        if (!ok) {
            continue;
        }
        didData.data = hexString2ByteArray(itemData->text());
        list.append(didData);
    }

    item->m_didList = list;

    QByteArray data,data2;;
    QDataStream stream(&data,QIODevice::WriteOnly);
    QDataStream stream2(&data2,QIODevice::WriteOnly);
    for (auto did : list) {
        stream<<did.id;
        stream2<<did.data;
    }
    setUserDefineDataArray(data);
    item->userDefineData2=data2;

}

void Service_FB::collectDataToStrData(QtCSV::StringData &data)
{
    QString id;
    QString value;
    QStringList row;
    for (int i = 0; i < m_readDIDModel->rowCount(); i++) {
        row.clear();
        id = m_readDIDModel->item(i, 1)->text();
        value = m_readDIDModel->item(i, 2)->text();
        row << id << value;
        data.addRow(row);
    }
}

void Service_FB::updateDidList(const QList<QPair<QString, QByteArray> > &didlist)
{
    item->m_didList.clear();
    for(auto &did:didlist)
    {
        quint16 identifier=did.first.toUInt(nullptr,16);
        DIDData data;
        data.id=identifier;
        data.data=did.second;
        item->m_didList.append(data);
    }
}

void Service_FB::on_pbAddDataIdentifier0xFB_clicked()
{
    QList<QStandardItem*> list;
    QStandardItem *index = new QStandardItem();
    QStandardItem *did = new QStandardItem();
    QStandardItem *data = new QStandardItem();

    list.append(index);
    list.append(did);
    list.append(data);

    m_readDIDModel->insertRow(m_readDIDModel->rowCount(), list);
    updateReadDIDTableblViewIndex();
}

void Service_FB::on_pbDeleteIdentifier0xFB_clicked()
{
    int curRow = ui->tblViewDataIdentifierList0xFB->currentIndex().row();
    if (curRow != -1) {
        //this function will not call dataChanged, so call the m_readDIDModel dataChanged slot
        m_readDIDModel->removeRow(curRow);
    }
    //处理删除数据
    itemDataChanged();

    updateReadDIDTableblViewIndex();
}

void Service_FB::on_pbDeleteAllIdentifiers0xFB_clicked()
{
    m_readDIDModel->removeRows(0, m_readDIDModel->rowCount());
}

void Service_FB::on_pbLoadDIDFromCsv0xFB_clicked()
{
    QStringList list;
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"));
    if (fileName.isEmpty()) {
        qDebug() << "load file failed";
        return;
    } else {
        QFile file(fileName);
        if (!file.open(QFile::ReadOnly | QFile::Text)) {
            qDebug() << "open file failed!";
            return;
        } else {
            QTextStream in(&file);
            while (!in.atEnd()) {
                QString line = in.readLine();
                QString strId;
                if (line.contains('\"')) {
                    QStringList lineList = line.split(("\",\""));
                    strId = lineList.at(0).mid(1);
                    list<<strId;
                } else {
                    QStringList lineList = line.split((","));
                    strId = lineList.at(0);
                    list<<strId;
                }
            }
        }
        file.close();
    }
    addItemsList(list);
}

void Service_FB::assertRet(DiagnoseWindow *window, int retVal)
{
    if(retVal)
    {
        if(window->getIsDignosing())
        {
            window->stopGrpService();
        }
        return;
    }
}



