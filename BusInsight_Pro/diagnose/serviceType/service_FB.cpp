#include "service_FB.h"
#include "ui_service_FB.h"
#include <QStandardItem>
#include <QFileDialog>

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

void Service_FB::startDiagnose(const ModelItem *item)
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
        QByteArray arr=item.getTxData();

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
    QStringList list;
    while(start<item->userDefineData.size())
    {
        list<<QString("0x%1").arg(QString(item->userDefineData.mid(start,2).toHex()));
        start+=2;
    }
    addItemsList(list);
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
    for(auto& str:list)
    {
        QList<QStandardItem *> standardItem;
        QStandardItem *index = new QStandardItem("");
        QStandardItem *id = new QStandardItem(str);
        QStandardItem *value = new QStandardItem("");

        index->setEditable(false);
        index->setTextAlignment(Qt::AlignCenter);
        id->setTextAlignment(Qt::AlignCenter);
        value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        value->setEditable(false);

        standardItem.append(index);
        standardItem.append(id);
        standardItem.append(value);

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

//    QByteArray data;
//    for (auto did : list) {
//        quint16 dataLen = did.data.size();
//        data.append((did.id >> 8) & 0xFF);
//        data.append((did.id) & 0xFF);
//        data.append((dataLen >> 8) & 0xFF);
//        data.append((dataLen) & 0xFF);
//        data.append(did.data);
//    }
//    setUserDefineDataArray(data);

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



