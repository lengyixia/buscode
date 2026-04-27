#include "Service_FC.h"
#include "ui_service_FC.h"
#include "Debus_Common.h"
#include "Debus_CAN.h"
#include "diagnosewindow.h"
#include "Debus_LIN.h"
#include <QFileDialog>
#include <QTime>
#include <QThread>

const int maxRecvTime=2000;

void preCallPythonScript(ModelItem* tmpitem,const QString &time,const QByteArray &arr,bool flag,const QString &serviceName,DiagnoseScriptPara &scriptPara,int ret)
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

Service_FC::Service_FC(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FC)
{
    ui->setupUi(this);
    QByteArrayList infoList=item->userDefineData2.split(';');
    QByteArray accType=infoList[0];
    QString sendKey = "sendKey";
    QString requestSeed = "requestSeed";
    QString ISOSAEReserved = "ISOSAEReserved";
    for(int i=1;i<0x7f;i++)
    {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        if (i<=0x42) {
            if(i%2)
            {
                ui->cmbAccessTypeReqSeed0xFC->addItem(base+requestSeed);
            }
            else
            {
                ui->cmbAccessTypeSendKey0xFC->addItem(base+sendKey);
            }
        }
        else if(i>0x42&&i<=0x5e)
        {
            if(i%2)
            {
                ui->cmbAccessTypeReqSeed0xFC->addItem(base+ISOSAEReserved);
            }
            else
            {
                ui->cmbAccessTypeSendKey0xFC->addItem(base+ISOSAEReserved);
            }
        }
        else
        {
            if(i%2)
            {
                ui->cmbAccessTypeReqSeed0xFC->addItem(base);
            }
            else
            {
                ui->cmbAccessTypeSendKey0xFC->addItem(base);
            }
        }
    }

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
    initPageInfo();
    if(!accType.isEmpty())
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex((accType.toInt()-1)/2);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex((accType.toInt()-1)/2);
    }
    else
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(0);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(0);
    }
}

Service_FC::~Service_FC()
{
    delete ui;
}

void Service_FC::startDiagnose(int protocol,const QByteArray &name,int option,DiagnoseScriptPara &scriptPara,ModelItem *tmpitem)
{
    CodeString resultCode;
    QString retString;
    tmpitem->updateUserData(true);
    QByteArrayList infoList=tmpitem->userDefineData2.split(';');
    switch(protocol)
    {
    case 0:
    {
        SetDoCanIds(name.data(),tmpitem->internalRequestId,tmpitem->intermalResponseId);
        QByteArray data=tmpitem->getTxData();
        uint8_t recvNRC78=0;
        uint8_t respData[4096];
        uint16_t respLen=4096;
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        int ret=SendDoCanDataWaitResp(name.data(),(c_uint8_t*)data.data(),data.size(),option,
                                        1000,true,1000,10000,&recvNRC78,respData,&respLen);

        parseReturnCodeToString(ret,resultCode);
        retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QString serviceName;
        tmpitem->getDiagnosticServicePath(serviceName);
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)respData,respLen)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        assertRet(tmpitem->m_window,ret);
        QByteArray seed=QByteArray::fromRawData(reinterpret_cast<char*>(respData),respLen);
        if(seed.at(0)==0x7f)
        {
            QString data=QString(seed.toHex());
            QMetaObject::invokeMethod(tmpitem->m_window,"showRequestKeyFailDialog",
                                      Q_ARG(const QString&,data));
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        seed=seed.right(seed.size() - 2);
        QByteArray key=infoList[3];
        if(infoList[1].isEmpty())
        {
            QMetaObject::invokeMethod(tmpitem->m_window,"showKeyOrDllLoadErrorDialog");
            preCallPythonScript(tmpitem,time,QByteArray((char*)respData,respLen),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }

        if(!infoList[1].toInt())
        {
            ret = tmpitem->getKeyByDLL(seed,key);
            // 通过种子计算key值错误弹窗提醒，如果这个服务是通过组的形式运行就停止该组诊断服务
            if(ret)
            {
                preCallPythonScript(tmpitem,time,QByteArray((char*)respData,respLen),true,serviceName,scriptPara,ret);
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                QMetaObject::invokeMethod(tmpitem->m_window,"showKeyValueCalculationFailurePromptBox",
                                              Q_ARG(int,ret));
                return;
            }
        }
        if(key.isEmpty())
        {
            QMetaObject::invokeMethod(tmpitem->m_window,"showKeyOrDllErrorDialog");
            preCallPythonScript(tmpitem,time,QByteArray((char*)respData,respLen),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        tmpitem->updateUserData(false,key);
        data=tmpitem->getTxData();
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        ret=SendDoCanDataWaitResp(name.data(),(c_uint8_t*)data.data(),data.size(),option,
                                                1000,true,1000,10000,&recvNRC78,respData,&respLen);

        parseReturnCodeToString(ret,resultCode);
        retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,data),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
        if(respLen==0)
        {
            preCallPythonScript(tmpitem,time,QByteArray((char*)respData,respLen),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)respData,respLen)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        preCallPythonScript(tmpitem,time,QByteArray((char*)respData,respLen),true,serviceName,scriptPara,ret);
        if(ret)
        {
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
    }
    break;
    case 1:
    {
        QByteArray data=tmpitem->getTxData();
        c_uint8_t nrcTimes=0;
        c_uint8_t nad;
        c_uint8_t response[4096];
        c_uint16_t respSz=sizeof(response);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        int ret=SendDoLinDataWaitResp(name.data(),
                                          (c_uint8_t*)data.data(),
                                          data.size(),false,1000*30,!tmpitem->noResponse,option,
                                          maxRecvTime,maxRecvTime*5,&nrcTimes,&nad,response,&respSz);
        parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QString serviceName;
        tmpitem->getDiagnosticServicePath(serviceName);
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        QThread::msleep(option);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        parseReturnCodeToString(ret,resultCode);
        retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        if(ret)
        {
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,respSz),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        QByteArray seed=QByteArray::fromRawData(reinterpret_cast<const char*>(response),respSz);
        seed=seed.right(seed.size() - 2);
        QByteArray key=infoList[3];
        if(infoList[1].isEmpty())
        {
            QMetaObject::invokeMethod(tmpitem->m_window,"showKeyOrDllLoadErrorDialog");
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,respSz),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        if(!infoList[1].toInt())
        {
            ret = tmpitem->getKeyByDLL(seed,key);
            if(ret)
            {
                preCallPythonScript(tmpitem,time,QByteArray((char*)response,respSz),true,serviceName,scriptPara,ret);
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                QMetaObject::invokeMethod(tmpitem->m_window,"showKeyValueCalculationFailurePromptBox",
                                              Q_ARG(int,ret));
                return;
            }
        }
        if(key.isEmpty())
        {
            QMetaObject::invokeMethod(tmpitem->m_window,"showKeyOrDllErrorDialog");
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,respSz),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        tmpitem->updateUserData(false,key);
        data=tmpitem->getTxData();
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        ret=SendDoLinDataWaitResp(name.data(),(c_uint8_t*)data.data(),
                                    data.size(),false,1000*30,!tmpitem->noResponse,option,
                                    maxRecvTime,maxRecvTime*5,&nrcTimes,&nad,response,&respSz);
        parseReturnCodeToString(ret,resultCode);
        retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        QThread::msleep(option);
        if(respSz==0)
        {
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,respSz),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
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
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
    }
    break;
    case 2: //DOIP
    {
        QByteArray data=tmpitem->getTxData();
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        int ackType,nackCode;
        char response[4096];
        int respSize=sizeof(response);
        int realRetSize=0;
        int ret=sendRequestWaitResponse(tmpitem->m_window->getInstance(),0x27,
                                        data.data()+1,data.size()-1,&ackType,&nackCode,
                                        response,respSize,&realRetSize);
        parseDoIpReturnCodeToString(ret,resultCode);
        retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QString serviceName;
        tmpitem->getDiagnosticServicePath(serviceName);
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        if(ret)
        {
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,realRetSize),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        QByteArray seed=QByteArray::fromRawData(reinterpret_cast<char*>(response),realRetSize);
        seed=seed.right(seed.size() - 2);
        QByteArray key=infoList[3];
        if(infoList[1].isEmpty())
        {
            QMetaObject::invokeMethod(tmpitem->m_window,"showKeyOrDllLoadErrorDialog");
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,realRetSize),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        if(!infoList[1].toInt())
        {
            ret = tmpitem->getKeyByDLL(seed,key);
            if(ret)
            {
                preCallPythonScript(tmpitem,time,QByteArray((char*)response,realRetSize),true,serviceName,scriptPara,ret);
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                QMetaObject::invokeMethod(tmpitem->m_window,"showKeyValueCalculationFailurePromptBox",
                                              Q_ARG(int,ret));
                return;
            }
        }
        if(key.isEmpty())
        {
            QMetaObject::invokeMethod(tmpitem->m_window,"showKeyOrDllErrorDialog");
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,realRetSize),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
        tmpitem->updateUserData(false,key);
        data=tmpitem->getTxData();
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        ret=sendRequestWaitResponse(tmpitem->m_window->getInstance(),0x27,
                                    data.data()+1,data.size()-1,&ackType,&nackCode,
                                    response,respSize,&realRetSize);
        parseDoIpReturnCodeToString(ret,resultCode);
        retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QString&,serviceName),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret),Q_ARG(const QString&,retString));
        if(realRetSize==0)
        {
            preCallPythonScript(tmpitem,time,QByteArray((char*)response,realRetSize),true,serviceName,scriptPara,ret);
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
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
            if(tmpitem->m_window->getIsDignosing())
            {
                tmpitem->m_window->stopGrpService();
            }
            return;
        }
    }
    break;
    }
}

void Service_FC::on_pbLoadAlgrthmScript0xFC_clicked()
{
    QString fileName=QFileDialog::getOpenFileName(this,"打开一个DLL文件",".");
    if(fileName.isEmpty())
    {
        return;
    }
    ui->leScriptFileName0xFC->setText(fileName);
    updateFocusUserDefineData(4);
}

void Service_FC::on_cmbAccessTypeReqSeed0xFC_currentIndexChanged(int index)
{
    ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(index);
    updateFocusUserDefineData(0);
}

void Service_FC::on_cmbAccessTypeSendKey0xFC_currentIndexChanged(int index)
{
    ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(index);
    updateFocusUserDefineData(0);
}

void Service_FC::on_ckSuppressPosRes0xFC_toggled(bool checked)
{
    updateFocusUserDefineData(5);
}

void Service_FC::on_leDataRecord0xFC_editingFinished()
{
    updateFocusUserDefineData(2);

}


void Service_FC::on_cmbLoadKeyBy0xFC_currentIndexChanged(int index)
{
    updateFocusUserDefineData(1);
    ui->stkWidget0xFC->setCurrentIndex(index);
}

void Service_FC::on_leKey0xFC_editingFinished()
{
    updateFocusUserDefineData(3);
}

void Service_FC::on_lineEdit_Cariant_editingFinished()
{
    updateFocusUserDefineData(6);
}

void Service_FC::on_lineEdit_Option_editingFinished()
{
    updateFocusUserDefineData(7);
}

void Service_FC::initPageInfo()
{
    QList<QByteArray> infoList=item->userDefineData2.split(';');
    if(infoList.isEmpty())
    {
        return;
    }
    if(infoList[0].isEmpty())
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(0);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(0);
    }
    else
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex((infoList[0].toInt()-1)/2);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex((infoList[0].toInt()-1)/2);
    }
    if(infoList[1].isEmpty())
    {
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(0);
        ui->stkWidget0xFC->setCurrentIndex(0);
    }
    else
    {
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(!infoList[1].toInt());
        ui->stkWidget0xFC->setCurrentIndex(!infoList[1].toInt());
    }
    if(!infoList[2].isEmpty())
        ui->leDataRecord0xFC->setText(infoList[2].toHex());
    if(!infoList[3].isEmpty())
        ui->leKey0xFC->setText(infoList[3].toHex());
    if(!infoList[4].isEmpty())
        ui->leScriptFileName0xFC->setText(QString(infoList[4]));
    if(infoList[5].isEmpty())
    {
        ui->ckSuppressPosRes0xFC->setCheckState(Qt::Unchecked);
    }
    else
    {
        if(infoList[5].toInt()==0)
        {
            ui->ckSuppressPosRes0xFC->setCheckState(Qt::Unchecked);
        }
        else
        {
            ui->ckSuppressPosRes0xFC->setCheckState(Qt::Checked);
        }
    }
    if(!infoList[6].isEmpty())
    {
        ui->lineEdit_Cariant->setText(QString(infoList[6]));
    }
    if(!infoList[7].isEmpty())
    {
        ui->lineEdit_Option->setText(QString(infoList[7]));
    }

}

void Service_FC::updateFocusUserDefineData(int index)
{
    QByteArrayList infoList=item->userDefineData2.split(';');
    if(index==-1)
    {
        item->userDefineData2.clear();
        QByteArray arry;
        int accessType=2*(ui->cmbAccessTypeReqSeed0xFC->currentIndex())+1;
        arry.append(QByteArray::number(accessType));
        arry.append(";");
        bool isManual=ui->cmbLoadKeyBy0xFC->currentIndex()==0?true:false;
        arry.append(QByteArray::number(isManual));
        arry.append(";");
        QByteArray dataCord=ui->leDataRecord0xFC->text().toLatin1();
        arry.append(QByteArray::fromHex(dataCord));
        arry.append(";");
        QByteArray keyCord=ui->leKey0xFC->text().toLatin1();
        arry.append(QByteArray::fromHex(keyCord));
        arry.append(";");
        QByteArray fileName=ui->leScriptFileName0xFC->text().toLatin1();
        arry.append(fileName);
        arry.append(";");
        bool isSupress=ui->ckSuppressPosRes0xFC->checkState();
        arry.append(QByteArray::number(isSupress));
        arry.append(";");
        item->userDefineData2.append(arry);
        QByteArray variant=ui->lineEdit_Cariant->text().toLatin1();
        arry.append(variant);
        return;
    }
    if(index==0)
    {
        infoList[0].clear();
        int accessType=2*(ui->cmbAccessTypeReqSeed0xFC->currentIndex())+1;
        infoList[0].append(QByteArray::number(accessType));
    }
    else if(index==1)
    {
        infoList[1].clear();
        bool isManual=ui->cmbLoadKeyBy0xFC->currentIndex()==0?true:false;
        infoList[1].append(QByteArray::number(isManual));
    }
    else if(index==2)
    {
        infoList[2].clear();
        QByteArray dataCord=ui->leDataRecord0xFC->text().toLatin1();
        infoList[2].append(QByteArray::fromHex(dataCord));
    }
    else if(index==3)
    {
        infoList[3].clear();
        QByteArray keyCord=ui->leKey0xFC->text().toLatin1();
        infoList[3].append(QByteArray::fromHex(keyCord));
    }
    else if(index==4)
    {
        infoList[4].clear();
        QByteArray fileName=ui->leScriptFileName0xFC->text().toLatin1();
        infoList[4].append(fileName);
    }
    else if(index==5)
    {
        infoList[5].clear();
        bool isSupress=ui->ckSuppressPosRes0xFC->checkState();
        infoList[5].append(QByteArray::number(isSupress));
    }
    else if(index==6)
    {
        infoList[6].clear();
        QByteArray variant=QByteArray::fromHex(ui->lineEdit_Cariant->text().toLatin1().toHex());
        infoList[6].append(variant);
    }
    else if(index==7)
    {
        infoList[7].clear();
        QByteArray variant=QByteArray::fromHex(ui->lineEdit_Option->text().toLatin1().toHex());
        infoList[7].append(variant);
    }
    item->userDefineData2.clear();
    item->userDefineData2.append(infoList.join(';'));
}

void Service_FC::assertRet(DiagnoseWindow *window, int retVal)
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


