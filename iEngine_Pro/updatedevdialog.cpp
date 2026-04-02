#include "updatedevdialog.h"
#include "ui_updatedevdialog.h"
#include <QFileDialog>
#include <QFile>
#include <QCryptographicHash>
#include <QThread>
#include "canconnmanager.h"
#include <QElapsedTimer>
#include <QEventLoop>
#include <QMessageBox>
#include "iEngineCommprotocol.h"
#include <QDataStream>
#include "busnessdatapacket.h"
#include <QCloseEvent>

#define MD5_CODE_LENG 16
UpdateDevDialog::UpdateDevDialog(const QString &devName, CANCon::Connect_Type ctype, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UpdateDevDialog),m_devName(devName),m_ctype(ctype)
{
    ui->setupUi(this);
    Qt::WindowFlags flags = windowFlags();
    Qt::WindowFlags helpFlag = Qt::WindowContextHelpButtonHint;
    flags = flags & (~helpFlag); setWindowFlags(flags);
    ui->progressBar->setMaximum(100);
    ui->progressBar->setMinimum(0);
    ui->label_14->setText(m_devName);
    setWindowTitle("Device Firmware Upgrade");
    auto&&  list=ui->handwidget->findChildren<QLabel*>();
    for(auto& li:list)
    {
        li->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    }
    qRegisterMetaType<UPGRADESTEP>("UPGRADESTEP");

    setStep(0);
    connect(this,&UpdateDevDialog::updateError,
            this,[&](const QString& str){
     QMessageBox::critical(this,"Error",str);
    });

//下位机写入时间
    recvWriteTime=new QTimer(this);
    connect(recvWriteTime,&QTimer::timeout,this,[=]()
            {
                devRunRet=259;
                recvWriteTime->stop();
                emit stopWait();
            });
//握手时间
   waitTime=new QTimer(this);
   connect(waitTime,&QTimer::timeout,this,[=]()
            {
                devRunRet=256;
                waitTime->stop();
                emit stopWait();
            });
}

UpdateDevDialog::~UpdateDevDialog()
{
    delete ui;
}

void UpdateDevDialog::on_loadBin_clicked()
{
    m_fileName= QFileDialog::getOpenFileName(this,tr("Select update file"),"",tr("phex Files(*.phex)"));
    if(m_fileName.isEmpty())
        return;
    ui->label_2->setText(m_fileName);

}

void UpdateDevDialog::on_startUpdate_clicked()
{
    if(ui->label_2->text().isEmpty())
    {
        QMessageBox::critical(this,"Error","no phex file is selected,please select a bin file first!");
        return;
    }
    ui->progressBar->setValue(0);
    ui->startUpdate->setEnabled(false);
    QThread* thread=QThread::create(&UpdateDevDialog::runUpdate,this);
    connect(thread,&QThread::finished,this,[=](){
        thread->deleteLater();
        ui->startUpdate->setEnabled(true);
    });
    thread->start();
}

QByteArray UpdateDevDialog::makeMd5(const QByteArray &arr)
{
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(arr);
    return hash.result();
}

void UpdateDevDialog::dealDevUnswer(UPGRADESTEP fucntion, quint8 code)
{
    qInfo()<<"rec shake hand:"<<fucntion<<code;
    if(fucntion==UPGRADESTEP::HANDSHAKE
        ||fucntion==UPGRADESTEP::MD5CHECK
        )
    {
        if(!waitTime->isActive())// 已经超时了
            return;
        else
        {
            waitTime->stop();
            devRunRet=code;
            emit stopWait();
        }
    }
    else
        if(fucntion==UPGRADESTEP::WRITEPROGRESS)
        {
            if(!recvWriteTime->isActive())
                return;
            ui->progressBar_2->setValue(code);
            if(code==100)
            {
                devRunRet=0;
                recvWriteTime->stop();
                emit stopWait();
            }
            else
                startWriteTime(3000);
        }

    else
    {
        if(!waitTime->isActive())
            return;
        else
        {
            waitTime->stop();
            devRunRet=code;
            emit stopWait();
        }
    }
}

void UpdateDevDialog::startWaitHandShakeAnswer(int ms)
{
    waitTime->start(ms);
}

void UpdateDevDialog::showErrorMessage()
{
    switch (devRunRet) {
    case 256:
      QMessageBox::critical(this,"Error","wait for device answer overtime!");
      break;
    case 257:
      QMessageBox::critical(this,"Error","send data to dev error!");
      break;
    case 258:
      QMessageBox::critical(this,"Error","open bin file error!");
      break;
    case 259:
      QMessageBox::critical(this,"Error","wait device write progress overtime!");
      break;
    case 260:
        QMessageBox::critical(this,"Error","upgrade file check md5 fail!");
        break;
    case 0:
      QMessageBox::information(this,"Success","Wizbus fmware update success!");
      break;
    case 1:
      QMessageBox::critical(this,"Error","Update fail because of MD5 check fail");
      break;
    default:
      QMessageBox::critical(this,"Error","Unknow Error!");
      break;
    }
    runningUpgrade=false;
}

void UpdateDevDialog::setSendProgress(int value)
{
    ui->progressBar->setValue(value);
}

void UpdateDevDialog::setStep(int step)
{
    showHand(step);
    enableStep(step);
}

void UpdateDevDialog::showHand(int number)
{
    auto&&  list=ui->handwidget->findChildren<QLabel*>();
    for(auto& li:list)
    {
      li->setVisible(false);
    }
    switch (number) {
    case 6:
        ui->label_16->setVisible(true);
      break;
    case 1:
        ui->label_8->setVisible(true);
        break;
    case 2:
      ui->label_9->setVisible(true);
      break;
    case 3:
      ui->label_10->setVisible(true);
      break;
    case 4:
      ui->label_11->setVisible(true);
      break;
    case 5:
      ui->label_12->setVisible(true);
      break;
    default:
      break;
    }
}

void UpdateDevDialog::enableStep(int number)
{
    switch (number) {
    case 0:
    {
      auto&& wid=ui->frame->findChildren<QLabel*>();
      for(auto& wd:wid)
      {
            QFont font=wd->font();
            font.setBold(false);
            wd->setFont(font);
      }
      ui->progressBar->setValue(0);
      ui->progressBar_2->setValue(0);
    }
      break;
    case 1:
    {
      QFont font=ui->label_4->font();
      font.setBold(true);
      ui->label_4->setFont(font);
    }
      break;
    case 2:
    {
      QFont font=ui->label_3->font();
      font.setBold(true);
      ui->label_3->setFont(font);
    }
      break;
    case 3:
    {
      QFont font=ui->label_5->font();
      font.setBold(true);
      ui->label_5->setFont(font);
    }
      break;
    case 4:
    {
      QFont font=ui->label_6->font();
      font.setBold(true);
      ui->label_6->setFont(font);
    }
      break;
    case 5:
    {
      QFont font=ui->label_7->font();
      font.setBold(true);
      ui->label_7->setFont(font);
    }
      break;
    case 6:
    {
        QFont font=ui->label_15->font();
        font.setBold(true);
        ui->label_15->setFont(font);
    }
    break;
    default:
      break;
    }
}

void UpdateDevDialog::devCommError(int)
{
    WriteError=true;
}

void UpdateDevDialog::setDevClient(QPointer<DevClient> p)
{
    p_client=p;
}

void UpdateDevDialog::runUpdate()
{
    WriteError=false;//清除故障标志
    runningUpgrade=true;
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,0));
    /// @date: 2024.02.02 change by mahg
    /// @brief:添加从phex文件读取并校验功能
    /// 第0步：校验文件
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,6));
    QFile binfile(m_fileName);
    if(!binfile.open(QFile::ReadOnly))
    {
        devRunRet=258;
        QMetaObject::invokeMethod(this,"showErrorMessage");
        return;
    }
    QByteArray data=binfile.readAll();
    binfile.close();
    QByteArray fileMd5=data.right(MD5_CODE_LENG);
    data.resize(data.size()-MD5_CODE_LENG);
    auto md5Cal=makeMd5(data);
    if(md5Cal!=fileMd5)
    {
        devRunRet=260;
        QMetaObject::invokeMethod(this,"showErrorMessage");
        return;
    }

    updateClientp(m_devName);

    //第一步：先发启动更新命令
    PByteArr arr(new QByteArray);
    arr->append(0x87);
    arr->append(0x03);
    if(p_client.isNull())
    {
        qDebug()<<"Update Err:Device not link";
        emit updateError("Update Err:Device not link");
        return;
    }
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,1));

    BusnessDataPacket::packBunessData(*arr,0xae,0x80,0xe1);
    Wizbus4CommProtocol::packDataToDev(*arr,0,false,false,0);
    QMetaObject::invokeMethod(p_client,"sendUpdateDataToDev",Q_ARG(PByteArr,arr));
    QThread::msleep(3000);//休眠3000ms,等下位机重启重新链接
    qInfo()<<"start update";
    if(!runningUpgrade)
        return;
    //等待下位机建立链接
    QElapsedTimer time;
    time.start();
    updateClientp("BootLoader");
    if(p_client.isNull()&&time.elapsed()>1000*10)
    {
        emit updateError("Update Err:Device lost link");
        return;
    }

    //在下位机从 app跳到bootloader时,usb会断开重连,也会报错误，所以还需要清除一次错误
     WriteError=false;//清除故障标志
    //发送 shake hand 命令

    int headLen=*(int*)data.data();
    QByteArray fileHead=data.left(headLen+sizeof(int));
    data.remove(0,headLen+sizeof(int));
    QByteArray deviceOption=fileHead.right(12);
    qDebug()<<"deviceOption:"<<deviceOption.toHex(' ');
    arr->clear();
    arr->append(QString("wizbus-").toLatin1());
    //12字节配置子：option  4字节，model  4字节，custmor  4字节
    arr->append(deviceOption);

    quint32 size= data.size();
    quint32 allSize=size+MD5_CODE_LENG;
    qDebug()<<"all length:"<<allSize;
    QByteArray allSizeByte=QByteArray::fromRawData((char*)&allSize,4);
    for(int i=0;i<allSizeByte.size();i++)
    {
        arr->append(allSizeByte.at(allSizeByte.size()-1-i));
    }
    BusnessDataPacket::packBunessData(*arr,0xae,0x80,0xe2);
    Wizbus4CommProtocol::packDataToDev(*arr,0,false,false,0);
    QMetaObject::invokeMethod(p_client,"sendUpdateDataToDev",Q_ARG(PByteArr,arr));
    QEventLoop loop;
    QMetaObject::invokeMethod(this,"startWaitHandShakeAnswer",Q_ARG(int,1000));
    connect(this,&UpdateDevDialog::stopWait,&loop,&QEventLoop::quit);
    loop.exec();
    qInfo()<<"dev run ret:"<<devRunRet;
    if(devRunRet)
    {
        QMetaObject::invokeMethod(this,"showErrorMessage");
        sendCancelUpgrade();
        return;
    }
    if(!runningUpgrade)
        return;
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,2));

    //发送数据
    int num=0,bytesHasSend=0;
    QCryptographicHash hash(QCryptographicHash::Md5);

    while(!data.isEmpty())
    {
        PByteArr dataarr(new QByteArray(data.left(490)));
        int byte=dataarr->size();
        hash.addData(*dataarr);
        if(byte>0)
        {
            if(!runningUpgrade)
            {
                return;
            }
            bytesHasSend+=byte;           
            BusnessDataPacket::packBunessData(*dataarr,0xae,0x80,0xee);
            Wizbus4CommProtocol::packDataToDev(*dataarr,0,false,false,0);
            QMetaObject::invokeMethod(p_client,"sendUpdateDataToDev",Q_ARG(PByteArr,dataarr));
            int persent=float(bytesHasSend)/float(size)*100.0;
            QMetaObject::invokeMethod(this,"setSendProgress",Q_ARG(int,persent));
            data.remove(0,byte);
            QThread::msleep(1);           
        }
        if(WriteError)
        {
            devRunRet=257;
            QMetaObject::invokeMethod(this,"showErrorMessage");
            sendCancelUpgrade();
            return;
        }
    }
    //只要文件发送完，就不允许取消更新了
    QMetaObject::invokeMethod(ui->pushButton,"setEnabled",Q_ARG(bool,false));
    PByteArr md5code(new QByteArray(hash.result()));
    BusnessDataPacket::packBunessData(*md5code,0xae,0x80,0xee);
    Wizbus4CommProtocol::packDataToDev(*md5code,0,false,false,num);
    QMetaObject::invokeMethod(p_client,"sendUpdateDataToDev",Q_ARG(PByteArr,md5code));
    QMetaObject::invokeMethod(this,"startWaitHandShakeAnswer",Q_ARG(int,4000));
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,3));
    loop.exec();
    if(devRunRet)
    {
        QMetaObject::invokeMethod(this,"showErrorMessage");//数据发送完根据下位机结果反馈
        return;
    }

    QMetaObject::invokeMethod(this,"startWriteTime",Q_ARG(int,4000));
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,4)); //接收并显示写入进度
    loop.exec();
    if(devRunRet)
    {
        QMetaObject::invokeMethod(this,"showErrorMessage");//数据发送完根据下位机结果反馈
        return;
    }
    QMetaObject::invokeMethod(this,"setStep",Q_ARG(int,5));
    QMetaObject::invokeMethod(this,"showErrorMessage");//数据发送完根据下位机结果反馈
    QMetaObject::invokeMethod(ui->pushButton,"setEnabled",Q_ARG(bool,true));
    return;
}

void UpdateDevDialog::readAndAddMD5(const QString &str)
{
    QFile file(str);
    if(file.open(QIODevice::ReadOnly))
    {
        binData=file.readAll();
        file.close();
    }
    if(binData.isEmpty())
        return;
    QByteArray md5=makeMd5(binData);
    binData.append(md5);
}

void UpdateDevDialog::updateClientp(const QString &name)
{
    QMetaObject::invokeMethod(devCommManager,"setUpdateDialogPointer",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QString,name)
                              ,Q_ARG(CANCon::Connect_Type,m_ctype)
                              ,Q_ARG(QPointer<UpdateDevDialog>,QPointer<UpdateDevDialog>(this)));
}

//取消更新
void UpdateDevDialog::on_pushButton_clicked()
{
    runningUpgrade=false;
    sendCancelUpgrade();
}

void UpdateDevDialog::closeEvent(QCloseEvent * e)
{
    if(runningUpgrade)
    {
        QMessageBox::warning(this,"Warning","Upgrade is running,please stop upgrade first!");
        e->ignore();
        return;
    }
    emit upgradeWindowClose();
}

void UpdateDevDialog::startWriteTime(int ms)
{
    recvWriteTime->start(ms);

}

void UpdateDevDialog::sendCancelUpgrade()
{
    PByteArr arr(new QByteArray);
    BusnessDataPacket::packBunessData(*arr,0xae,0x80,0xef);
    Wizbus4CommProtocol::packDataToDev(*arr,0,false,false,0);
    QMetaObject::invokeMethod(p_client,"sendUpdateDataToDev",Q_ARG(PByteArr,arr));
}

