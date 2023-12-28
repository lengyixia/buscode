#include "xreplayworker.h"
#include "xblock.h"
#include "iproject.h"
//#include "xframe.h"
#include <windows.h>
//#include "logparser.h"
#include "xframelogger.h"
#include "utils.h"
#include <QDateTime>

#include <QThread>

#include "databasemanager.h"
#include <qmessagebox.h>
#include <QDateTime>


XReplayWorker::XReplayWorker(IProject *p, XBlock *b)
    :
    m_pro(p),
    m_block(b),
    m_elapsed(0),replayConfig(nullptr)
{
    qRegisterMetaType<ReplayState>();
    m_replayState=ReplayStop;

    connect(this,&XReplayWorker::restartReplay,this,&XReplayWorker::startReplay);

}

XReplayWorker::~XReplayWorker()
{
    replayEnable = false;
    if (parserThread != nullptr) {
        parserThread->quit();
        parserThread->wait();
    }

    if(logTxThread)
    {
        logTxThread->quit();
        logTxThread->wait();
    }
}

void XReplayWorker::startReplay()
{
    if(oldLogParser)
    {
        //oldLogParser->deleteLater();
        oldLogParser=nullptr;
    }
    //开始解析
    if(!replayConfig||replayConfig->getLogPath().isEmpty())
    {
        emit setButtonStatus(ReplayStop);
        QMessageBox::information(nullptr,"Error","未选择Log文件！");
        return;
    }
    loadFramesFromFile(replayConfig->getLogPath());
    if (logParser == nullptr) {
        return;
    }
    emit setButtonStatus(ReplayRunning);
    m_replayState=ReplayRunning;

//开始发送
#if(QT_VERSION>=QT_VERSION_CHECK(5,15,0))
    logTxThread= QThread::create(&XReplayWorker::processReplayTask,this);
    connect(logTxThread,&QThread::finished,this,[=](){
        logTxThread->deleteLater();
        logTxThread=nullptr;
    });
    logTxThread->start(QThread::TimeCriticalPriority);
#else
    std::thread thread(&XReplayWorker::processReplayTask,this);
    thread.detach();
#endif
}

void XReplayWorker::pauseReplay()
{
  pauseTxLogData();
  emit setButtonStatus(ReplayPause);
}

void XReplayWorker::resumePeplay()
{
  m_replayState=ReplayRunning;
}

void XReplayWorker::stopReplay()
{
  if(logParser)
        //logParser->stopParse();
  stopTxLogData();
  emit setButtonStatus(ReplayStop);
}


void XReplayWorker::loadFramesFromFile(const QString fileName)
{
    qInfo()<<"start parse log data";
    m_baseElapsed = 0;
//    if (fileName.endsWith(FRAMELOG_ASC)) {
//        logParser = new ASCLogParser(m_pro,fileName);
//    } else if (fileName.endsWith(FRAMELOG_BIN)) {
//        logParser = new BINLogParser(m_pro, fileName);
//    } else if (fileName.endsWith(FRAMELOG_CSV)) {
//        logParser = new CSVLogParser(m_pro, fileName);
//    } else if (fileName.endsWith(FRAMELOG_BLF)) {
//        logParser = new BLFLogParser(m_pro,fileName);
//    }
    if (logParser == nullptr) {
        return;
    }

    parserThread = new QThread;
    //logParser->moveToThread(parserThread);
    connect(parserThread, &QThread::started, [&](){
        emit sigStartParse(false);
    });

//    while (m_thread->isFinished() == false)
//      {
//        QThread::sleep(100);
//      }
//      thread->start();
    //connect(this, &XReplayWorker::sigStartParse, logParser, &LogParser::startParse);

    //解析完不等于发送完，要等发送完后再删除logParser
//    connect(parserThread, &QThread::finished, logParser, &LogParser::deleteLater);
    connect(parserThread, &QThread::finished, parserThread, &QThread::deleteLater);
//    parserThread->setPriority(QThread::TimeCriticalPriority);   
    parserThread->start();
    parserThread->setPriority(QThread::TimeCriticalPriority);
}

void XReplayWorker::setReplayConfig(ReplayConfig *filter)
{
  replayConfig=filter;
}

// move to utils.h
void XReplayWorker::convertFromXFrameToFrame(XFrameData *xfd, FrameData *fd)
{
    if (!xfd || !fd) return;
    QSharedPointer<XBusFrame> bfPtr(new XBusFrame(xfd->bus(), xfd->isReceived(), xfd->id(), xfd->data()));
    if (!bfPtr || !bfPtr->isValid())
        return;
    fd->ts = QString("%1.%2").arg(xfd->timestamp()/1000).arg(xfd->timestamp()%1000,3,10,QChar('0'));

    fd->chn = xfd->channel();
    fd->data = xfd->data();
    fd->dataLen = QString::number(xfd->dataLen());
    fd->dir = xfd->isReceived() ? "Rx":"Tx";
    fd->format = xfd->format();
    fd->message_id = Utils::Base::formatHexNum(xfd->id());
    fd->m_completeCode = xfd->completeCode();
    fd->m_bfPtr = bfPtr;
    fd->m_timestamp = xfd->timestamp();

    if (xfd->isFlexRayFrame()) {
        fd->m_bfPtr->setFrCycleCount(xfd->frCycleCount());
        fd->m_bfPtr->setFrChannel(xfd->frChannel());
        /// @date: 2023.01.06 change by mahg
        /// @brief:新增
        fd->m_bfPtr->setFrOffset(xfd->frOffset());
        fd->m_bfPtr->setFrRepetition(xfd->frRepetition());
    }
}


void *XReplayWorker::convert(QSharedPointer<XBusFrame> &bfPtr, FrameDataWrapper &fdWrapper)
{
    if (m_pro == nullptr) return nullptr;
    Vector::DBC::Message *pMsg = NULL;
    uint8_t *raw = nullptr;
    FrameData *f = fdWrapper.m_fdPtr.data();
    f->bus=bfPtr->bus();
    raw = (uint8_t *)(bfPtr->payload().data());

    if (bfPtr->isCanFrame()) {
//        if(DataBaseManager::Instance()->getDbcHandler(bfPtr->bus()) == NULL)
//            return NULL;
//        pMsg = DataBaseManager::Instance()->getDbcHandler(bfPtr->bus())->network()->findMsgByID(bfPtr->id());
//        if(pMsg == NULL) {
//#ifndef F_NO_DEBUG
//            //qWarning() << tr("No message 0x%1 found in database").arg(c->id(), 0, 16, QChar('0'));
//#endif
//            return NULL;
//        }

        f->name = pMsg->name;

        if (pMsg->transmitters.count())
            f->m_isMultiTxNodes = true;

        for (auto ciSig = pMsg->m_signals.constBegin(); ciSig != pMsg->m_signals.constEnd(); ciSig++) {
            //QString sigString;
            Vector::DBC::Signal sig = ciSig.value();
            SigValueInfo info;

            info.rawValue = sig.decode(raw);
            info.phyValue = sig.rawToPhysicalValue(info.rawValue);
            info.unit = sig.unit;
            info.description = sig.comment;

            bool ret = sig.getTextValues(raw, info.valueString, info.valueDescription);
            if (!ret) {
                qDebug() << "sig.getTextValues() return false";
            }

            f->sigs.insert(ciSig.key(), info);
        }

        return pMsg;

    } else if (bfPtr->isFlexRayFrame()) {
        ASAM::FIBEX::File *pFibexFile = NULL;
//        if ((pFibexFile = DataBaseManager::Instance()->getFibexHandler(bfPtr->bus())) == NULL)
//            return NULL;
        ASAM::FIBEX::FBChannel *fbChannel = pFibexFile->fibex()->m_channels.values().at(0);
        QList<ASAM::FIBEX::FBFrame*> matchedFrames = fbChannel->m_slotFrames.values(bfPtr->id());
        ASAM::FIBEX::FBFrame *fbFrame = NULL;
        for (auto fr : matchedFrames) {
            if (!((bfPtr->frCycleCount() - fr->m_baseCycle) % (fr->m_cycleRepetition))
                    ) {
                fbFrame = fr;
                break;
            }
        }
        if (fbFrame) {
            f->name = fbFrame->name();
            /// @date: 2023.01.06 change by mahg
            /// @brief:解决flexray本地回放，id相同，offset、repetition不同也会合并到一起的问题
            fdWrapper.m_fdPtr->m_bfPtr->setFrOffset(fbFrame->m_baseCycle);
            fdWrapper.m_fdPtr->m_bfPtr->setFrRepetition(fbFrame->m_cycleRepetition);

//            bfPtr->setFrOffset(fbFrame->m_baseCycle);
//            bfPtr->setFrRepetition(fbFrame->m_cycleRepetition);

            for (auto ciSig = fbFrame->m_signals.constBegin(); ciSig != fbFrame->m_signals.constEnd(); ciSig++) {
                QString sigString;
                ASAM::FIBEX::FBSignal &sig = *ciSig.value();
                SigValueInfo info;

                info.rawValue = sig.decode(raw);
                info.phyValue = sig.rawToPhysicalValue(info.rawValue);
                info.unit = sig.m_unit;
                info.description = sig.description();

                bool ret = sig.getTextValues(raw, info.valueString, info.valueDescription);
                if (!ret) {
                    qDebug() << "sig.getTextValues() return false";
                }
                f->sigs.insert(sig.name(), info);
            }
        }

        return fbFrame;
    } else if (bfPtr->isLinFrame()) {
        if (m_pro == nullptr) return nullptr;
//        if(DataBaseManager::Instance()->getLdfHandler(bfPtr->bus()) == nullptr)
//            return nullptr;
//        ASAM::LDF::LdfFrame *pLDFMsg = DataBaseManager::Instance()->getLdfHandler(bfPtr->bus())->network()->getFrameById(bfPtr->id());
//       if(pLDFMsg == nullptr) {
//           return nullptr;
//       }
//       f->name = pLDFMsg->name();
//       for (auto ciSig = pLDFMsg->mySignals().constBegin(); ciSig != pLDFMsg->mySignals().constEnd(); ciSig++) {
//           ASAM::LDF::LdfSignal* sig = ciSig.value().signal;
//           SigValueInfo info;

//           info.rawValue = pLDFMsg->decode(raw, sig->name());
//           info.phyValue = sig->rawToPhysicalValue(info.rawValue);
//           info.unit = sig->getUnit();

//           bool ret = sig->getValueDescription(info.rawValue, info.valueDescription);
//           if (!ret) {
//               qDebug() << "can not find value description";
//           }
//           f->sigs.insert(ciSig.key(), info);
//       }
//       return pLDFMsg;
   }
    return nullptr;
}

void XReplayWorker::stopTxLogData()
{
    m_replayState=ReplayStop;

}

void XReplayWorker::pauseTxLogData()
{
    m_replayState=ReplayPause;
}

void XReplayWorker::setReplayTime()
{
    sendtimes=replayConfig->getReplayCycles();
}

void XReplayWorker::sendFrameFromList()
{

//        if(logParser->m_parseState==LogParser::ParseStopped&& //解析停止
//            logParser->getDataReadSize()==0&& //parser中数据取完
//            dataList.empty()) //数据发送完
//        {
//       if(--sendtimes>0)
//       {
//           oldLogParser=logParser;
//           logParser=nullptr;
//           timedelay.invalidate();
//           m_replayState=ReplayRestart;
//           emit restartReplay();
//           return;
//       }
//           m_replayState=ReplayStop;
//           emit setButtonStatus(ReplayStop);

//           timedelay.invalidate();
//           qInfo()<<"send log data over!";
//           return;
//        }
//        if(dataList.isEmpty()&&logParser->getDataReadSize()!=0)
//        {
//           XFrameData data=logParser->getFirst();
//           dataList.append(data);
//           while(!logParser->dataEmpty())
//           {
//               if(logParser->refFirst().timestamp()==data.timestamp())
//               {
//                   dataList.append(logParser->getFirst());
//               }
//               else
//                   break;
//           }
//        }
        if(dataList.isEmpty())
           return;

         //以毫秒计时
//        int setspeed = 1;
//        int setspeed = replayConfig->spdvalue;  //增加速度设定值，调整回放速度  ly
//        qInfo()<<setspeed;
        if (replayConfig->getIsOnLine())
        {
           timed=dataList.first().timestamp()-frontFrameTime;
        }
        else
        {
           timed= (dataList.first().timestamp()-frontFrameTime)/replayConfig->getSpeed();                                            //测试完成，可以依据设定速度进行倍速
        }
        if(!timedelay.isValid()  //首帧
            ||timedelay.nsecsElapsed()>(timed*1000-100)*1000) //首帧之后周期发送的帧
        {
           for(auto& data:dataList)
           {
               if(!replayConfig->ifNeedSend(data)) //设置了过滤，不需要发送
                   continue;
               if(replayConfig->getIsOnLine())
               {
    //               if(!timedelay.isValid()  //首帧
    //                   ||timedelay.nsecsElapsed()>(timed*1000-100)*1000)
    //                {
//                   qInfo()<<"1";
                   XBusFrame* frame;
                   frame=new XBusFrame(data.bus(), data.isReceived(), data.id(), data.data());
                   frame->setNeedDelete(true);
                   if(data.isFlexRayFrame())
                   {
                        frame->setFrTxMode(0);
                        frame->setFrChannel(data.frChannel());
                        frame->setFrOffset(data.frOffset());
                        frame->setFrRepetition(data.frRepetition());
                        frame->setDataLen(data.dataLen());
                        frame->setBus(data.bus());
                        //此行可能有问题

                        frame->setFrFlags(data.frFlags());
                        frame->setFrFlags(32);
                        frame->setTimestamp(data.timestamp());
                   }
                   else
                   {
                      qInfo()<<"is can frame";
                      frame->setFlexibleDataRateFormat(data.hasFlexibleDataRateFormat());
                   }
//                   m_pro->sendFrame(frame);
    //                }
               }
               else
               {
    //               if(!timedelay.isValid()  //首帧
    //                   ||setspeed*timedelay.nsecsElapsed()>(timed*1000-100)*1000)
    //                {
    //               qInfo()<<"2";
                   FrameDataPtr fdPtr;
                   fdPtr.reset(new FrameData);
                   fdPtr->error="Success";
                   convertFromXFrameToFrame(&data, fdPtr.data());
                   FrameDataWrapper fdWrapper(fdPtr);
                   if(fdPtr->m_bfPtr.data()->dataLen() == 0) {
                        continue;
                   }
                   convert(fdPtr->m_bfPtr, fdWrapper);
                   // send to xblock
//                   m_pro->notifyFrameToRoot(m_block->bus(), fdWrapper, fdWrapper.m_isRx);
    //                }
               }
            }
            frontFrameTime=dataList.last().timestamp();  // 毫秒
            if(timedelay.isValid())
                timedelay.restart();
            else
                timedelay.start();
            dataList.clear();
        }

//        if (recycletimes != 1)
//        {
//            for(int i=1;i<recycletimes;i++)
//            {
//                startReplay();
//            }
//        }
//    }


    /*
    //测试程序
    static int nums=0;
    if(isFirstReplayFrame)
    {
       isFirstReplayFrame=false;
       nums=0;
    }
    if(m_pSendingReplayData->isEmpty()||nums>=1000)
    {
       qInfo()<<"replay end";
       if(m_replayState!=ReplayStop)
            setReplayState(ReplayStop);
       return;
    }
    nums++;
    XFrameData data=m_pSendingReplayData->takeFirst();
    XBusFrame* frame;
    frame=new XBusFrame(data.bus(), data.isReceived(), data.id(), data.data());
    frame->setFlexibleDataRateFormat(data.hasFlexibleDataRateFormat());
    frame->setNeedDelete(true);
    m_pro->sendFrame(frame);
*/
}


void XReplayWorker::processReplayTask()
{
    //开始发送时等待读取线程读取到足够数据 ,如果不足5000条等待停止
//    while (logParser->getDataReadSize()<5000) {
//       qInfo()<<"too less data"<<logParser->m_parseState<<m_replayState;
//        if(logParser->m_parseState==LogParser::ParseStopped||m_replayState==ReplayStop)
//          break;
//        QThread::msleep(100);
//    }
    qInfo()<<"start to replay";
    /// @date: 2023.01.03 change by mahg
    /// @brief:根据实测  SetWaitableTimer 定时器分辨率在15ms，无法满足 flexray回放时间精度要求，
    /// 改用 qt 本身定时器      
    QElapsedTimer time;
    time.start();
    bool isReplaying=true;
    while(isReplaying&&replayEnable)
    {
//        if(time.nsecsElapsed()>1000*cycle) //1ms
          if(time.nsecsElapsed()>100*minTimeUnity) //分辨率100us
        {
          time.restart();
          switch(m_replayState) {
          case ReplayRunning:
               sendFrameFromList();
               break;
          case ReplayPause:
               QThread::msleep(100);
               break;
          case ReplayRestart: //本cycle回放结束
               isReplaying=false;
               dataList.clear();
               break;
          case ReplayStop:
               isReplaying=false;
               dataList.clear();
               if(oldLogParser)
               {
//                 oldLogParser->deleteLater();
                 oldLogParser=nullptr;
               }
               if(logParser)
               {
//                logParser->deleteLater();
                logParser=nullptr;
               }
               break;
          default:
              ;
          }
        }
    }
}
    // setup waitable Win32 periodic timer
    /*
    HANDLE hTE = (HANDLE)CreateWaitableTimer(NULL, false, NULL);

    if (hTE != NULL) {
        LARGE_INTEGER tLT;
        tLT.QuadPart = -m_clockRate*10*1000*5; //单位 100ns,总时间5ms
        if (!SetWaitableTimer(hTE, &tLT, m_clockRate, NULL, NULL, false)) {
            CloseHandle(hTE);
            hTE = NULL;
        }
    }

    //    // wait for 10 ticks for stable timing
    //    for (int i = 0; i < 10; i++)
    //    {
    //        if (hTE == NULL) Sleep(m_clockRate);
    //        else WaitForSingleObject(hTE, m_clockRate*10);
    //    }

    // start our timing loop, wait for abort flag
    quint32 cycles = 0;
    while (m_running)
    {
        DWORD ret;
        if (hTE == NULL) {
            Sleep(m_clockRate);
            continue;
        } else {
            ret=WaitForSingleObject(hTE,m_clockRate*10); //最长10ms
        }
        if(ret==WAIT_OBJECT_0)
        {
            switch(m_replayState) {
            case ReplayRunning:
                sendFrameFromList();
                break;
            case ReplayPause:
                break;
            case ReplayStop:
                break;
            default:
                ;
            }
        }
        // we should give chance for signal/slot and so on
        if (cycles++ % 500 == 0) {
            QCoreApplication::processEvents();
        }

    }
    if (hTE != NULL) {
        CloseHandle(hTE);
    }
*/

