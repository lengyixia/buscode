#include "inc/mainwindow.h"
#include "ui_mainwindow.h"
#include <QTreeView>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QFileDialog>
#include <QLabel>
#include <QFileInfo>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QDebug>
#include <QList>
#include <math.h>

#include "inc/LinVersion.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
//    QStandardItemModel *model = new QStandardItemModel;
//    model->setHorizontalHeaderLabels(QStringList()<<"nihao"<<"jahahaha");
//    QStandardItem *item = new QStandardItem();
//    item->setFlags(item->flags() & (~Qt::ItemIsEditable));     //item设置成不可编辑
//    item->setText("wahaha");
//    item->setIcon(QIcon(":/icons/openFile_icon.jpg"));
//    model->setItem(0,item);
//    QStandardItem *item2 = new QStandardItem("1829");
//    item->setChild(0,item2);
//    ui->treeView->setModel(model);
    this->setGeometry(0,0,1500,666);
    ui->encodingsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->encodingsTable->horizontalHeader()->setStretchLastSection(false);
    ui->statusBar->addWidget(lbLINProtocol);
    ui->statusBar->insertWidget(1,lbLINSpeed);
    ui->statusBar->insertWidget(2,lbMaster);
    ui->statusBar->insertWidget(3,lbJitter);
    ui->statusBar->insertWidget(4,lbTimebase);
    connect(ui->openFile_action,SIGNAL(triggered(bool)),this,SLOT(openFileTrigger()));
        connect(ui->tabWidget,SIGNAL(currentChanged(int)),this,SLOT(clearContent()));
}
void MainWindow::openFileTrigger()
{
   qDebug()<<this->size();
   QString filePath;
   filePath=path;
   path="";
   if (filePath.isEmpty() || (!QFile::exists(filePath))) {
        filePath = QFileDialog::getOpenFileName(this,"open file","C:/Users/wangjian/Desktop","(*.ldf)");
   }
   if(!this->newfile.load(filePath)){
       return;
   }
   tab1TreeModel->clear();
   tab2TreeModel->clear();
   tableModel->clear();
   FrmattriTableModel->clear();
   dialogSchTab->close();

   //状态栏信息显示
   Vector::LDF::LinVersion *lin_v = new Vector::LDF::LinVersion;
   lin_v = this->newfile.getLinversion();
   lbLINProtocol->setText("LIN Protocol: " + lin_v->LinProtocolVersion + "  ");
   lbLINSpeed->setText("LIN Speed: "+QString::number(this->newfile.getBaudrate())+" kbps  ");
   lbMaster->setText("Master: " + this->newfile.getNode()->masterName + "  ");
   lbJitter->setText("Jitter: " + QString::number(this->newfile.getNode()->masterJitter) + " ms  ");
   lbTimebase->setText("Timebase: " + this->newfile.getNode()->masterTimeBase + " ms  ");


   //tab1的树形结构显示
   QStandardItem *LDFItem = new QStandardItem;
   LDFItem->setIcon(QIcon(":/icons/LDF_icon.jpg"));
   LDFItem->setText(QFileInfo(filePath).fileName().remove(".ldf"));
   tab1TreeModel->setHorizontalHeaderItem(0,LDFItem);
   ui->tab1TreeView->setModel(tab1TreeModel);
//   QStandardItem *Item2 = new QStandardItem;
//   Nodes *node = new Nodes;
//   node = newfile.getNode();
//   Item2->setIcon(QIcon(":/icons/Node_icon.jpg"));
//   Item2->setFlags(Item2->flags() & (~Qt::ItemIsEditable));
//   Item2->setText(node->masterName);
//   model->setItem(0,Item2);
//   for(int i=0;i<node->slavesName.size();i++){
//       QStandardItem *item = new QStandardItem;
//       item->setIcon(QIcon(":/icons/Node_icon.jpg"));
//       item->setText(node->slavesName[i]);
//       item->setFlags(item->flags() & (~Qt::ItemIsEditable));
//       model->setItem(i+1,item);
//   }
   QStandardItem *unconditionalFrame = new QStandardItem;
   unconditionalFrame->setFlags(unconditionalFrame->flags() & (~Qt::ItemIsEditable));
   unconditionalFrame->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   unconditionalFrame->setText("Uncoditional Frames");
   tab1TreeModel->setItem(0,unconditionalFrame);
   Vector::LDF::Messages *message = this->newfile.getMessages();
   for(int i = 0;i<message->MessagesList.size();i++){
       QStandardItem *frameItem = new QStandardItem;
       frameItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
       frameItem->setText(message->MessagesList[i]->frmName);
       frameItem->setFlags(frameItem->flags() & (~Qt::ItemIsEditable));
       unconditionalFrame->setChild(i,frameItem);
   }

   QStandardItem *diagnosticFrame = new QStandardItem;
   diagnosticFrame->setFlags(diagnosticFrame->flags() & (~Qt::ItemIsEditable));
   diagnosticFrame->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   diagnosticFrame->setText("Diagnostic Frames");
   tab1TreeModel->setItem(1,diagnosticFrame);
   addDiagnosticFrames(diagnosticFrame);

   QStandardItem *EventTriggeredFrame = new QStandardItem;
   EventTriggeredFrame->setFlags(EventTriggeredFrame->flags() & (~Qt::ItemIsEditable));
   EventTriggeredFrame->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   EventTriggeredFrame->setText("Event-Triggered Frames");
   tab1TreeModel->setItem(2,EventTriggeredFrame);
   Vector::LDF::EventTriggeredFrames *eventTriggeredFrame = newfile.getEventTriggeredFrames();
   for(int i = 0;i<eventTriggeredFrame->EventTriggeredFramesList.size();i++){
       QStandardItem *eventTriggerFrameItem = new QStandardItem;
       eventTriggerFrameItem->setFlags(eventTriggerFrameItem->flags() & (~Qt::ItemIsEditable));
       eventTriggerFrameItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
       eventTriggerFrameItem->setText(eventTriggeredFrame->EventTriggeredFramesList[i]->frmName);
       EventTriggeredFrame->setChild(i,eventTriggerFrameItem);
       for(int j = 0;j<eventTriggeredFrame->EventTriggeredFramesList[i]->triggerFrmName.size();j++){
           QStandardItem *frmName = new QStandardItem;
           frmName->setFlags(frmName->flags() & (~Qt::ItemIsEditable));
           frmName->setIcon(QIcon(":/icons/Frame_icon.jpg"));
           frmName->setText(eventTriggeredFrame->EventTriggeredFramesList[i]->triggerFrmName[j]);
           eventTriggerFrameItem->setChild(j,frmName);
       }
   }

   //tab2的树形结构显示
   QStandardItem *LDF2Item = new QStandardItem;
   LDF2Item->setIcon(QIcon(":/icons/LDF_icon.jpg"));
   LDF2Item->setText(QFileInfo(filePath).fileName().remove(".ldf"));
   tab2TreeModel->setHorizontalHeaderItem(0,LDF2Item);
   ui->tab2TreeView->setModel(tab2TreeModel);

   QStandardItem *masterNodeItem = new QStandardItem;
   masterNodeItem->setIcon(QIcon(":/icons/Node_icon.jpg"));
   masterNodeItem->setFlags(masterNodeItem->flags() & (~Qt::ItemIsEditable));
   Vector::LDF::Nodes *node = newfile.getNode();
   masterNodeItem->setText(node->masterName);
   tab2TreeModel->setItem(0,masterNodeItem);

   QStandardItem *masterPublishedLabelItem = new QStandardItem;
   masterPublishedLabelItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
   masterPublishedLabelItem->setFlags(masterNodeItem->flags() & (~Qt::ItemIsEditable));
   masterPublishedLabelItem->setText("Published Signals");
   masterNodeItem->setChild(0,masterPublishedLabelItem);

   Vector::LDF::SignalsLDF *signalLDF = newfile.getSignalsLDF();
   int i = 0;
   for(auto elem : signalLDF->SignalsList){
       if( elem->signalPublishedNodeName == node->masterName){
           QStandardItem *publishedSignalsItem = new QStandardItem;
           publishedSignalsItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
           publishedSignalsItem->setFlags(publishedSignalsItem->flags() & (~Qt::ItemIsEditable));
           publishedSignalsItem->setText(elem->signalName);
           masterPublishedLabelItem->setChild(i,publishedSignalsItem);
           i++;
       }
   }
   addMasterReq(masterPublishedLabelItem);

   QStandardItem *subscribeSignalsLabelItem = new QStandardItem;
   subscribeSignalsLabelItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
   subscribeSignalsLabelItem->setFlags(subscribeSignalsLabelItem->flags() & (~Qt::ItemIsEditable));
   subscribeSignalsLabelItem->setText("Subscribed Signals");
   masterNodeItem->setChild(1,subscribeSignalsLabelItem);
   for(auto elem:signalLDF->SignalsList){
       if(elem->signalSubscribeNodeName.contains(node->masterName)){
           QStandardItem *subscribeSignalsItem = new QStandardItem;
           subscribeSignalsItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
           subscribeSignalsItem->setFlags(subscribeSignalsItem->flags() & (~Qt::ItemIsEditable));
           subscribeSignalsItem->setText(elem->signalName);
           subscribeSignalsLabelItem->appendRow(subscribeSignalsItem);
       }
   }
    addSlaveResp(subscribeSignalsLabelItem);


   QStandardItem *publishedFrameLabelItem = new QStandardItem;
   publishedFrameLabelItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   publishedFrameLabelItem->setFlags(publishedFrameLabelItem->flags() & (~Qt::ItemIsEditable));
   publishedFrameLabelItem->setText("Published Frames");
   masterNodeItem->setChild(2,publishedFrameLabelItem);

   for(auto elem : message->MessagesList){
       if(elem->frmTransNodeName == node->masterName){
           QStandardItem *publishedFrameItem = new QStandardItem;
           publishedFrameItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
           publishedFrameItem->setFlags(publishedFrameItem->flags() & (~Qt::ItemIsEditable));
           publishedFrameItem->setText(elem->frmName);
           publishedFrameLabelItem->appendRow(publishedFrameItem);
       }
   }
   //添加MasteReq
   QStandardItem *publishedFrameMasterReqItem = new QStandardItem;
   publishedFrameMasterReqItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   publishedFrameMasterReqItem->setFlags(publishedFrameMasterReqItem->flags() & (~Qt::ItemIsEditable));
   publishedFrameMasterReqItem->setText("MasterReq");
   publishedFrameLabelItem->appendRow(publishedFrameMasterReqItem);
   //添加父结点（Subscribed Frames）;
   QStandardItem *subscribedFrameLabelItem = new QStandardItem;
   subscribedFrameLabelItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   subscribedFrameLabelItem->setFlags(publishedFrameLabelItem->flags() & (~Qt::ItemIsEditable));
   subscribedFrameLabelItem->setText("Subscribed Frames");
   masterNodeItem->setChild(3,subscribedFrameLabelItem);
   //添加子内容
   for(auto elem : message->MessagesList){
       bool IsSub = false;
       for(QMap<quint8,QString>::const_iterator iter = elem->signalsMap.cbegin();iter != elem->signalsMap.cend(); iter++){
           for(auto elem2 : signalLDF->SignalsList){
               if(iter.value() == elem2->signalName && elem2->signalSubscribeNodeName.contains(node->masterName))
                   IsSub = true;
           }
       }
       if(IsSub == true){
           QStandardItem *subscribedFrameItem = new QStandardItem;
           subscribedFrameItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
           subscribedFrameItem->setFlags(subscribedFrameItem->flags() & (~Qt::ItemIsEditable));
           subscribedFrameItem->setText(elem->frmName);
           subscribedFrameLabelItem->appendRow(subscribedFrameItem);
       }
   }
   // Vector::LDF::EventTriggeredFrames *eventTriggeredFrames = newfile.getEventTriggeredFrames();
   //添加事件触发帧
   for(auto elem : eventTriggeredFrame->EventTriggeredFramesList){
       QStandardItem *eventTriggeredFrameItem = new QStandardItem;
       eventTriggeredFrameItem->setIcon(QIcon(":/icons/DiagFrame_icon.jpg"));
       eventTriggeredFrameItem->setFlags(eventTriggeredFrameItem->flags() & (~Qt::ItemIsEditable));
       eventTriggeredFrameItem->setText(elem->frmName);
       subscribedFrameLabelItem->appendRow(eventTriggeredFrameItem);
   }
   //添加SlaveResp
   QStandardItem *subscribedFrameSlaveRespItem = new QStandardItem;
   subscribedFrameSlaveRespItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
   subscribedFrameSlaveRespItem->setFlags(subscribedFrameSlaveRespItem->flags() & (~Qt::ItemIsEditable));
   subscribedFrameSlaveRespItem->setText("SlaveResp");
   subscribedFrameLabelItem->appendRow(subscribedFrameSlaveRespItem);

//添加从节点
   for(int i = 0 ; i < node->slavesName.size(); i++){
       QStandardItem *slaveNodeItem = new QStandardItem;
       slaveNodeItem->setIcon(QIcon(":/icons/Node_icon.jpg"));
       slaveNodeItem->setFlags(slaveNodeItem->flags() & (~Qt::ItemIsEditable));
       slaveNodeItem->setText(node->slavesName[i]);
       tab2TreeModel->setItem(i+1,slaveNodeItem);
       addSlaveInfo(slaveNodeItem,node->slavesName[i]);
   }

   ui->encodingsTable->setModel(FrmattriTableModel);
   ui->encodingsTable->horizontalHeader()->setHidden(true);
   dialogSchTab->ui->attributesTable->setModel(ScheattrTableModel);
   dialogSchTab->ui->attributesTable->horizontalHeader()->setHidden(true);
   connect(ui->tab1TreeView,SIGNAL(clicked(QModelIndex)),this,SLOT(showFramesAttributes(QModelIndex)));
   connect(ui->tab2TreeView,SIGNAL(clicked(QModelIndex)),this,SLOT(showSignalAttributes(QModelIndex)));
   connect(ui->tableView,SIGNAL(clicked(const QModelIndex&)),this,SLOT(showEncodingAttributes(const QModelIndex&)));
   connect(ui->scheTabButton,SIGNAL(clicked()),this,SLOT(showScheduleTables()));
}

void MainWindow::showFramesAttributes(const QModelIndex &index){
    //    qDebug()<<index.column();
    //    qDebug()<<index.row();
    //    qDebug()<<"point:"<<index.internalId();
    ui->tableView->setModel(tableModel);
    tableModel->clear();
    if(!index.data().toString().endsWith(" Frames")&&index.parent().data()=="Uncoditional Frames"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Signal"<<"Startbit"<<"Publisher"<<"Subscribers"<<"Length(bit)"<<"Init Value");
        Vector::LDF::Messages *tempMessages = this->newfile.getMessages();
        int FrmIndex = index.row();
        QMap<quint8,QString> tempSignalMap (tempMessages->MessagesList.at(FrmIndex)->signalsMap);
        int i = 0;
        for(QMap<quint8,QString>::const_iterator iter = tempSignalMap.cbegin();iter != tempSignalMap.cend();iter++){
            QStandardItem *signalNameItem = new QStandardItem;
            signalNameItem->setFlags(signalNameItem->flags() & (~Qt::ItemIsEditable));
            signalNameItem->setText(iter.value());
            tableModel->setItem(i,0,signalNameItem);
            QStandardItem *startBitItem = new QStandardItem;
            startBitItem->setFlags(startBitItem->flags() & (~Qt::ItemIsEditable));
            startBitItem->setText(QString::number(iter.key(),10));
            tableModel->setItem(i,1,startBitItem);
            Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
            int sigIndex = 0;
            int k=0;
            for(auto elem:signalsLDF->SignalsList){
                if(elem->signalName == iter.value()){
                    sigIndex = k;
                    break;
                }
                k++;
            }
            QStandardItem *publisherItem = new QStandardItem;
            publisherItem->setFlags(publisherItem->flags() & (~Qt::ItemIsEditable));
            publisherItem->setText(signalsLDF->SignalsList[sigIndex]->signalPublishedNodeName);
            tableModel->setItem(i,2,publisherItem);
            QString content = "";
            for(auto elem:signalsLDF->SignalsList[sigIndex]->signalSubscribeNodeName){
                content += elem;
                content += ",";
            }
            content = content.mid(0,content.length()-1);
            QStandardItem *subscribersItem = new QStandardItem;
            subscribersItem->setFlags(subscribersItem->flags() & (~Qt::ItemIsEditable));
            subscribersItem->setText(content);
            tableModel->setItem(i,3,subscribersItem);

            QStandardItem *lengthItem = new QStandardItem;
            lengthItem->setFlags(lengthItem->flags() & (~Qt::ItemIsEditable));
            lengthItem->setText(QString::number(signalsLDF->SignalsList[sigIndex]->bitLength));
            tableModel->setItem(i,4,lengthItem);

            QStandardItem *initValueItem = new QStandardItem;
            initValueItem->setFlags(initValueItem->flags() & (~Qt::ItemIsEditable));
            initValueItem->setText(QString::number(signalsLDF->SignalsList[sigIndex]->signalInitValue));
            tableModel->setItem(i,5,initValueItem);


            i++;
            //            qDebug()<<i;
        }

    }else if (index.data().toString() == "Uncoditional Frames") {
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Frame"<<"ID"<<"Length(Byte)"<<"Publisher"<<"Subscribers");
        Vector::LDF::Messages *message = this->newfile.getMessages();
        int i=0;
        for(auto elem:message->MessagesList){
            QStandardItem *frmNameItem = new QStandardItem;
            frmNameItem->setFlags(frmNameItem->flags() & (~Qt::ItemIsEditable));
            frmNameItem->setText(elem->frmName);
            tableModel->setItem(i,0,frmNameItem);

            QStandardItem *frmIDItem = new QStandardItem;
            frmIDItem->setFlags(frmIDItem->flags() & (~Qt::ItemIsEditable));
            frmIDItem->setText(elem->frmId);
            tableModel->setItem(i,1,frmIDItem);

            QStandardItem *frmLengthItem = new QStandardItem;
            frmLengthItem->setFlags(frmLengthItem->flags() & (~Qt::ItemIsEditable));
            if(elem->frmLength.isEmpty()){
                // qDebug()<<elem->signalsMap.cend().key();
                Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
                int sigIndex = 0;
                int k = 0;
                for (auto elem2:signalsLDF->SignalsList) {
                    if(elem2->signalName == (elem->signalsMap.cend()-1).value()){
                        sigIndex = k;
                        break;
                    }
                    k++;
                }
                quint8 frmLength = (elem->signalsMap.cend()-1).key()+signalsLDF->SignalsList[sigIndex]->bitLength - 1;
                quint8 valueTemp = (frmLength - 1) / 8 + 1;
                quint8 length;
                for(int i = 0;i <= 6;i++){
                    if(pow(2,i)>=valueTemp){
                        length = quint8(pow(2,i));
                        break;
                    }
                }
                frmLengthItem->setText(QString::number(length,10));
            }
            else{
                frmLengthItem->setText(elem->frmLength);
            }
            tableModel->setItem(i,2,frmLengthItem);

            QStandardItem *frmPublisherItem = new QStandardItem;
            frmPublisherItem->setFlags(frmPublisherItem->flags() & (~Qt::ItemIsEditable));
            frmPublisherItem->setText(elem->frmTransNodeName);
            tableModel->setItem(i,3,frmPublisherItem);

            Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
            QString subscribers = "";
            //qDebug()<<elem->signalsMap;
            for(QMap<quint8,QString>::const_iterator iter= elem->signalsMap.cbegin();iter != elem->signalsMap.cend();iter++){
                int k = 0;
                int sigIndex = 0;
                for(auto elem2:signalsLDF->SignalsList){
                    if(elem2->signalName == iter.value()){
                        sigIndex = k;
                        // qDebug()<<sigIndex;
                        break;
                    }
                    k++;
                }
                //qDebug()<<signalsLDF->SignalsList[sigIndex]->signalName<<signalsLDF->SignalsList[sigIndex]->signalNodeName;
                for(auto elem2 : signalsLDF->SignalsList[sigIndex]->signalSubscribeNodeName){
                    if(!subscribers.contains(elem2))
                        subscribers.append(elem2 + ",");
                }
            }
            subscribers.chop(1);
            QStandardItem *subscribersItem = new QStandardItem;
            subscribersItem->setFlags(subscribersItem->flags() & (~Qt::ItemIsEditable));
            subscribersItem->setText(subscribers);
            tableModel->setItem(i,4,subscribersItem);
            //在上面写
            i++;
        }
    }
    else if (index.data().toString() == "Diagnostic Frames"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Frame"<<"ID"<<"Length(Byte)"<<"Publisher"<<"Subscribers");
        QStandardItem *item1 = new QStandardItem;
        item1->setFlags(item1->flags() & (~Qt::ItemIsEditable));
        item1->setText("MasterReq");
        tableModel->setItem(0,0,item1);
        QStandardItem *item2 = new QStandardItem;
        item2->setFlags(item2->flags() & (~Qt::ItemIsEditable));
        item2->setText("60[60]");
        tableModel->setItem(0,1,item2);
        QStandardItem *item3 = new QStandardItem;
        item3->setFlags(item3->flags() & (~Qt::ItemIsEditable));
        item3->setText("8");
        tableModel->setItem(0,2,item3);
        QStandardItem *item4 = new QStandardItem;
        item4->setFlags(item4->flags() & (~Qt::ItemIsEditable));
        item4->setText("master(Master node)");
        tableModel->setItem(0,3,item4);
        QStandardItem *item5 = new QStandardItem;
        item5->setFlags(item5->flags() & (~Qt::ItemIsEditable));
        item5->setText("Each slave node");
        tableModel->setItem(0,4,item5);
        QStandardItem *item6 = new QStandardItem;
        item6->setFlags(item6->flags() & (~Qt::ItemIsEditable));
        item6->setText("SlaveResp");
        tableModel->setItem(1,0,item6);
        QStandardItem *item7 = new QStandardItem;
        item7->setFlags(item7->flags() & (~Qt::ItemIsEditable));
        item7->setText("61[125]");
        tableModel->setItem(1,1,item7);
        QStandardItem *item8 = new QStandardItem;
        item8->setFlags(item8->flags() & (~Qt::ItemIsEditable));
        item8->setText("61[125]");
        tableModel->setItem(1,2,item8);
        QStandardItem *item9 = new QStandardItem;
        item9->setFlags(item9->flags() & (~Qt::ItemIsEditable));
        item9->setText("8");
        tableModel->setItem(1,2,item9);
        QStandardItem *item10 = new QStandardItem;
        item10->setFlags(item10->flags() & (~Qt::ItemIsEditable));
        item10->setText("Each slave node");
        tableModel->setItem(1,3,item10);
        QStandardItem *item11 = new QStandardItem;
        item11->setFlags(item11->flags() & (~Qt::ItemIsEditable));
        item11->setText("master(Master node)");
        tableModel->setItem(1,4,item11);
    }
    else if(index.parent().data().toString() == "Diagnostic Frames"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Signal"<<"Startbit"<<"Publisher"<<"Subscribers"<<"Length(bit)"<<"Init Value");
        if(index.data().toString() == "MasterReq"){
            showDiagnosticFramesMaster();
        }
        else{
            showDiagnosticFramesSlave();
        }
    }
    else if(index.parent().data().toString() == "Event-Triggered Frames"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Frame"<<"ID"<<"Length(Byte)"<<"Publisher"<<"Subscribers");
        Vector::LDF::EventTriggeredFrames *eventTemp = newfile.getEventTriggeredFrames();
        for(int i = 0;i<eventTemp->EventTriggeredFramesList.size();i++){
            QStandardItem *frmItem = new QStandardItem;
            frmItem->setFlags(frmItem->flags() & (~Qt::ItemIsEditable));
            for(auto element:eventTemp->EventTriggeredFramesList[i]->triggerFrmName){
                frmItem->setText(element);
                tableModel->setItem(i,0,frmItem);
                Vector::LDF::Messages *message = newfile.getMessages();
                    for(auto elem:message->MessagesList){
                    if(element == elem->frmName){
                        QStandardItem *frmIDItem = new QStandardItem;
                        frmIDItem->setFlags(frmIDItem->flags() & (~Qt::ItemIsEditable));
                        frmIDItem->setText(elem->frmId);
                        tableModel->setItem(i,1,frmIDItem);
                        QStandardItem *frmLengthItem = new QStandardItem;
                        frmLengthItem->setFlags(frmLengthItem->flags() & (~Qt::ItemIsEditable));
                        if(elem->frmLength.isEmpty()){
                            // qDebug()<<elem->signalsMap.cend().key();
                            Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
                            int sigIndex = 0;
                            int k = 0;
                            for (auto elem2:signalsLDF->SignalsList) {
                                if(elem2->signalName == (elem->signalsMap.cend()-1).value()){
                                    sigIndex = k;
                                    break;
                                }
                                k++;
                            }
                            quint8 frmLength = (elem->signalsMap.cend()-1).key()+signalsLDF->SignalsList[sigIndex]->bitLength - 1;
                            quint8 valueTemp = (frmLength - 1) / 8 + 1;
                            quint8 length;
                            for(int i = 0; i <= 6; i++){
                                if(pow(2,i)>=valueTemp){
                                    length = quint8(pow(2,i));
                                    break;
                                }
                            }
                            frmLengthItem->setText(QString::number(length,10));

                        }
                        else{
                            frmLengthItem->setText(elem->frmLength);
                        }
                        tableModel->setItem(i,2,frmLengthItem);

                        QStandardItem *frmPublisherItem = new QStandardItem;
                        frmPublisherItem->setFlags(frmPublisherItem->flags() & (~Qt::ItemIsEditable));
                        frmPublisherItem->setText(elem->frmTransNodeName);
                        tableModel->setItem(i,3,frmPublisherItem);

                        Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
                        QString subscribers = "";
                        //qDebug()<<elem->signalsMap;
                        for(QMap<quint8,QString>::const_iterator iter= elem->signalsMap.cbegin();iter != elem->signalsMap.cend();iter++){
                            int k = 0;
                            int sigIndex = 0;
                            for(auto elem2:signalsLDF->SignalsList){
                                if(elem2->signalName == iter.value()){
                                    sigIndex = k;
                                    // qDebug()<<sigIndex;
                                    break;
                                }
                                k++;
                            }
                            //qDebug()<<signalsLDF->SignalsList[sigIndex]->signalName<<signalsLDF->SignalsList[sigIndex]->signalNodeName;
                            for(auto elem : signalsLDF->SignalsList[sigIndex]->signalSubscribeNodeName){
                                if(!subscribers.contains(elem))
                                    subscribers.append(elem+",");
                            }
                        }
                        subscribers.chop(1);
                        QStandardItem *subscribersItem = new QStandardItem;
                        subscribersItem->setFlags(subscribersItem->flags() & (~Qt::ItemIsEditable));
                        subscribersItem->setText(subscribers);
                        tableModel->setItem(i,4,subscribersItem);
                    }
                }
            }
        }
        showEventTriggerAddtributes(index);
    }
    else if(index.parent().parent().data().toString() == "Event-Triggered Frames"){
         tableModel->setHorizontalHeaderLabels(QStringList()<<"Signal"<<"Startbit"<<"Publisher"<<"Subscribers"<<"Length(bit)"<<"Init Value");
        Vector::LDF::Messages *message = newfile.getMessages();
        Vector::LDF::SignalsLDF *signalLDF = newfile.getSignalsLDF();
        for(auto elem : message->MessagesList){
            if(elem->frmName == index.data().toString()){
                for(QMap<quint8,QString>::const_iterator iter = elem->signalsMap.cbegin();iter != elem->signalsMap.cend();iter++){
                    QList<QStandardItem *> itemList;
                    QStandardItem *signalItem = new QStandardItem;
                    signalItem->setFlags(signalItem->flags() & (~Qt::ItemIsEditable));
                    signalItem->setText(iter.value());
                    itemList.append(signalItem);
                    QStandardItem *startBitItem = new QStandardItem;
                    startBitItem->setFlags(startBitItem->flags() & (~Qt::ItemIsEditable));
                    startBitItem->setText(QString::number(iter.key()));
                    itemList.append(startBitItem);
                    for(auto element : signalLDF->SignalsList){
                        if(element->signalName == iter.value()){
                            QStandardItem *publisherItem = new QStandardItem;
                            publisherItem->setFlags(publisherItem->flags() & (~Qt::ItemIsEditable));
                            publisherItem->setText(element->signalPublishedNodeName);
                            itemList.append(publisherItem);

                            QStandardItem *sunscribersItem = new QStandardItem;
                            sunscribersItem->setFlags(sunscribersItem->flags() & (~Qt::ItemIsEditable));
                            QString subscribers = "";
                            for(auto elem2 : element->signalSubscribeNodeName)
                                subscribers += elem2 + ",";
                            subscribers.chop(1);
                            sunscribersItem->setText(subscribers);
                            itemList.append(sunscribersItem);

                            QStandardItem *lengthItem = new QStandardItem;
                            lengthItem->setFlags(lengthItem->flags() & (~Qt::ItemIsEditable));
                            lengthItem->setText(QString::number(element->bitLength));
                            itemList.append(lengthItem);

                            QStandardItem *initValueItem = new QStandardItem;
                            initValueItem->setFlags(lengthItem->flags() & (~Qt::ItemIsEditable));
                            initValueItem->setText(QString::number(element->signalInitValue));
                            itemList.append(initValueItem);
                            tableModel->appendRow(itemList);
                        }
                    }
                }
            }
        }
    }
}
void MainWindow::showEncodingAttributes(const QModelIndex &index){
//    qDebug()<<index.row();
//    qDebug()<<index.column();
//    ui->tableView->model();
//    FrmattriTableModel->setRowCount(3);
//    FrmattriTableModel->setColumnCount(2);

    FrmattriTableModel->clear();
    ui->groupBox->setTitle("Signal Encodings");

    QStandardItem *nameItem = new QStandardItem;
    nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
    nameItem->setText("Name");
    FrmattriTableModel->setItem(0,0,nameItem);

    QStandardItem *physicalItem = new QStandardItem;
    physicalItem->setFlags(physicalItem->flags() & (~Qt::ItemIsEditable));
    physicalItem->setText("physical");
    FrmattriTableModel->setItem(1,0,physicalItem);

    QStandardItem *logicalItem = new QStandardItem;
    logicalItem->setFlags(logicalItem->flags() & (~Qt::ItemIsEditable));
    logicalItem->setText("logical");
    FrmattriTableModel->setItem(2,0,logicalItem);

    QString sigName = tableModel->item(index.row(),0)->text();
    Vector::LDF::SignalRepresentation *signalRep = newfile.getSignalRepresentation();
    QString encodName;
    for(QMap<QString,QStringList>::const_iterator iter=signalRep->signalRepMap.cbegin();
        iter!=signalRep->signalRepMap.cend();iter++){
        if(iter.value().contains(sigName)){
            encodName = iter.key();
            QStandardItem *encodNameItem = new QStandardItem;
            encodNameItem->setFlags(encodNameItem->flags() & (~Qt::ItemIsEditable));
            encodNameItem->setText(encodName);
            FrmattriTableModel->setItem(0,1,encodNameItem);
        }
    }

    Vector::LDF::SignalEncodingTypes *signalEncodType = newfile.getSignalEncodingTypes();
    for(auto elem:signalEncodType->signalEncodingTypeList){

        if(elem->encodingName == encodName){
            QStandardItem *phyValueItem = new QStandardItem;
            QStandardItem *logValueItem = new QStandardItem;
            logValueItem->setFlags(logValueItem->flags() & (~Qt::ItemIsEditable));
            QString phyText = "";
            //QList<Vector::LDF::physicalValue *> tempList = elem->physicalValueList;
            for(auto temp:elem->physicalValueList){
                if(temp->zoomMultiples == 1 && temp->jitter == 0){ 
                    phyText +=QString("(%1-%2):phy=raw;").arg(temp->minValue).arg(temp->maxValue);
                }
                else {
                    QString text;
                    if(temp->jitter >= 0)
                        text = "+"+QString::number(temp->jitter);
                    else text = QString::number(temp->jitter);
                    phyText += QString("(%1-%2):%3*raw%4;").arg(temp->minValue).arg(temp->maxValue).arg(temp->zoomMultiples).arg(text);
                }
            }
            //qDebug()<<"phyText"<<phyText;

            phyText.chop(1);
            phyValueItem->setText(phyText);
            FrmattriTableModel->setItem(1,1,phyValueItem);
            QString logicText = "";
            for(QMap<quint16,QString>::const_iterator iter=elem->logicalValue.cbegin();iter!=elem->logicalValue.cend();iter++){
                logicText += QString("%1:%2,").arg(QString::number(iter.key(),10)).arg(iter.value());
            }
            //qDebug()<<"logicText:"<<logicText;
            logicText.chop(1);
            logValueItem->setText(logicText);
            FrmattriTableModel->setItem(2,1,logValueItem);
        }
    }
}
void MainWindow::showEventTriggerAddtributes(const QModelIndex &index){
    FrmattriTableModel->clear();
    ui->groupBox->setTitle("Event-Triggered Frame Properties");
    QStandardItem *nameItem = new QStandardItem;
    nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
    nameItem->setText("Name");
    FrmattriTableModel->setItem(0,0,nameItem);

    QStandardItem *nameValueItem = new QStandardItem;
    nameValueItem->setFlags(nameValueItem->flags() & (~Qt::ItemIsEditable));
    nameValueItem->setText(index.data().toString());
    FrmattriTableModel->setItem(0,1,nameValueItem);


    QStandardItem *IDItem = new QStandardItem;
    IDItem->setFlags(IDItem->flags() & (~Qt::ItemIsEditable));
    IDItem->setText("Frame ID");
    FrmattriTableModel->setItem(1,0,IDItem);

    QStandardItem *IDValueItem = new QStandardItem;
    QStandardItem *collisionValueItem = new QStandardItem;
    QStandardItem *AssociatedFrmItem = new QStandardItem;
    IDValueItem->setFlags(IDValueItem->flags() & (~Qt::ItemIsEditable));
    collisionValueItem->setFlags(collisionValueItem->flags() & (~Qt::ItemIsEditable));
    AssociatedFrmItem->setFlags(AssociatedFrmItem->flags() & (~Qt::ItemIsEditable));
    Vector::LDF::EventTriggeredFrames *eventTriggeredFrame = newfile.getEventTriggeredFrames();
    for (auto elem:eventTriggeredFrame->EventTriggeredFramesList){
        if(elem->frmName == index.data().toString()){
            IDValueItem->setText(elem->frmId);
            collisionValueItem->setText(elem->scheduleTableName);
            QString text = "";
            for(auto element:elem->triggerFrmName){
                text += element + ", ";
            }
            text.chop(2);
            AssociatedFrmItem->setText(text);
            break;
        }
    }
    FrmattriTableModel->setItem(1,1,IDValueItem);
    FrmattriTableModel->setItem(2,1,collisionValueItem);
    FrmattriTableModel->setItem(3,1,AssociatedFrmItem);

    QStandardItem *collisionItem = new QStandardItem;
    collisionItem->setFlags(collisionItem->flags() & (~Qt::ItemIsEditable));
    collisionItem->setText("Collision Resolution");
    FrmattriTableModel->setItem(2,0,collisionItem);

    QStandardItem *AssociatedItem = new QStandardItem;
    AssociatedItem->setFlags(AssociatedItem->flags() & (~Qt::ItemIsEditable));
    AssociatedItem->setText("Associated Frames");
    FrmattriTableModel->setItem(3,0,AssociatedItem);


}

void MainWindow::addDiagnosticFrames(QStandardItem *parentItem){
    QStandardItem *masterItem = new QStandardItem;
    masterItem->setText("MasterReq");
    masterItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
    masterItem->setFlags(masterItem->flags() & (~Qt::ItemIsEditable));
    parentItem->setChild(0,masterItem);

    QStandardItem *slaveItem = new QStandardItem;
    slaveItem->setText("SlaveResp");
    slaveItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
    slaveItem->setFlags(slaveItem->flags() & (~Qt::ItemIsEditable));
    parentItem->setChild(1,slaveItem);
}
void MainWindow::showDiagnosticFramesMaster(){
    QStringList masterSignals,startBit;
    masterSignals<<"MasterReqB0"<<"MasterReqB1"<<"MasterReqB2"<<"MasterReqB3"<<"MasterReqB4"<<"MasterReqB5"<<"MasterReqB6"<<"MasterReqB7";
    //slaveSiganals<<"SlaveRespB0"<<"SlaveRespB1"<<"SlaveRespB2"<<"SlaveRespB3"<<"SlaveRespB4"<<"SlaveRespB5"<<"SlaveRespB6"<<"SlaveRespB7";
    startBit<<"0"<<"8"<<"16"<<"24"<<"32"<<"40"<<"48"<<"56";
    for(int i = 0;i<masterSignals.size();i++){
        QStandardItem *Item1 = new QStandardItem;
        Item1->setFlags(Item1->flags() & (~Qt::ItemIsEditable));
        Item1->setText(masterSignals[i]);
        tableModel->setItem(i,0,Item1);

        QStandardItem *Item2 = new QStandardItem;
        Item2->setFlags(Item2->flags() & (~Qt::ItemIsEditable));
        Item2->setText(startBit[i]);
        tableModel->setItem(i,1,Item2);

        QStandardItem *Item3 = new QStandardItem;
        Item3->setFlags(Item3->flags() & (~Qt::ItemIsEditable));
        Item3->setText("master(Master)");
        tableModel->setItem(i,2,Item3);

        QStandardItem *Item4 = new QStandardItem;
        Item4->setFlags(Item4->flags() & (~Qt::ItemIsEditable));
        Item4->setText("Each slave node");
        tableModel->setItem(i,3,Item4);

        QStandardItem *Item5 = new QStandardItem;
        Item5->setFlags(Item5->flags() & (~Qt::ItemIsEditable));
        Item5->setText("8");
        tableModel->setItem(i,4,Item5);

        QStandardItem *Item6 = new QStandardItem;
        Item6->setFlags(Item6->flags() & (~Qt::ItemIsEditable));
        Item6->setText("0");
        tableModel->setItem(i,5,Item6);
    }
}

void MainWindow::showDiagnosticFramesSlave(){
    QStringList slaveSignals,startBit;
    slaveSignals<<"SlaveRespB0"<<"SlaveRespB1"<<"SlaveRespB2"<<"SlaveRespB3"<<"SlaveRespB4"<<"SlaveRespB5"<<"SlaveRespB6"<<"SlaveRespB7";
    startBit<<"0"<<"8"<<"16"<<"24"<<"32"<<"40"<<"48"<<"56";
    for(int i = 0;i<slaveSignals.size();i++){
        QStandardItem *Item1 = new QStandardItem;
        Item1->setFlags(Item1->flags() & (~Qt::ItemIsEditable));
        Item1->setText(slaveSignals[i]);
        tableModel->setItem(i,0,Item1);

        QStandardItem *Item2 = new QStandardItem;
        Item2->setFlags(Item2->flags() & (~Qt::ItemIsEditable));
        Item2->setText(startBit[i]);
        tableModel->setItem(i,1,Item2);

        QStandardItem *Item3 = new QStandardItem;
        Item3->setFlags(Item3->flags() & (~Qt::ItemIsEditable));
        Item3->setText("Each slave node");
        tableModel->setItem(i,2,Item3);

        QStandardItem *Item4 = new QStandardItem;
        Item4->setFlags(Item4->flags() & (~Qt::ItemIsEditable));
        Item4->setText("master(Master)");
        tableModel->setItem(i,3,Item4);

        QStandardItem *Item5 = new QStandardItem;
        Item5->setFlags(Item5->flags() & (~Qt::ItemIsEditable));
        Item5->setText("8");
        tableModel->setItem(i,4,Item5);

        QStandardItem *Item6 = new QStandardItem;
        Item6->setFlags(Item6->flags() & (~Qt::ItemIsEditable));
        Item6->setText("0");
        tableModel->setItem(i,5,Item6);
    }

}
void MainWindow::showScheduleTables(){
//    dialogSchTab = new DialogScheduleTable;
    dialogSchTab->setWindowTitle("Schedule Tables");
    dialogSchTab->show();
    int i = 0;
    QStandardItemModel *scheTabModel = new QStandardItemModel;
    dialogSchTab->ui->scheTabTree->setModel(scheTabModel);
    dialogSchTab->ui->scheTabTree->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    dialogSchTab->ui->scheTabTree->header()->setStretchLastSection(false);
    scheTabModel->setHorizontalHeaderLabels(QStringList()<<"Table/Slot"<<"Type"<<"Delay(ms)");
    Vector::LDF::ScheduleTables *scheTab = newfile.getScheduleTables();
    if (scheTab->configSched != nullptr){
        QStandardItem *labelName = new QStandardItem;
        labelName->setFlags(labelName->flags() & (~Qt::ItemIsEditable));
        labelName->setText("Configuration_Schedule");
        scheTabModel->setItem(i,0,labelName);
        int j = 0;
        if(!scheTab->configSched->assignNADList.isEmpty()){
            for(auto elem:scheTab->configSched->assignNADList){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("AssignNAD");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(elem->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
            }
        }
        if (!scheTab->configSched->assignIDRangeList.isEmpty()){
            for(auto elem:scheTab->configSched->assignIDRangeList){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("AssignFrameIdRange");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(elem->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
            }
        }
        if(!scheTab->configSched->conditionalChangeNADList.isEmpty()){
            for(auto elem:scheTab->configSched->conditionalChangeNADList){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("ConditionalChangeNAD");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(elem->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
            }
        }
        if(!scheTab->configSched->dataDumpList.isEmpty()){
            for(auto elem:scheTab->configSched->dataDumpList){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("DataDump");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(elem->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
            }
        }
        if(!scheTab->configSched->saveConfigList.isEmpty()){
            for(auto elem:scheTab->configSched->saveConfigList){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("SaveConfiguration");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(elem->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
            }
        }
        if(!scheTab->configSched->assignIDList.isEmpty()){
            for(auto elem:scheTab->configSched->assignIDList){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("AssignFrameId");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(elem->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
            }
        }
        if(scheTab->configSched->freeFormat != nullptr){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText("MasterReq");
                labelName->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                typeItem->setText("FreeFormat");
                labelName->setChild(j,1,typeItem);
                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(QString::number(scheTab->configSched->freeFormat->TimeSlot));
                labelName->setChild(j,2,delayItem);
                j++;
        }
        i++;
    }
    if(!scheTab->otherScheds.isEmpty()){
        for(auto elem:scheTab->otherScheds){
            qDebug()<<elem->TableName;
            QStandardItem *labelItem = new QStandardItem;
            labelItem->setFlags(labelItem->flags() & (~Qt::ItemIsEditable));
            labelItem->setText(elem->TableName);
            scheTabModel->setItem(i,0,labelItem);
            int j = 0;
            for(int k = 0;k<elem->ScheduleSequence.size();k++){
                QStandardItem *nameItem = new QStandardItem;
                nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
                nameItem->setText(elem->ScheduleSequence[k]);
                labelItem->setChild(j,0,nameItem);
                QStandardItem *typeItem = new QStandardItem;
                typeItem->setFlags(typeItem->flags() & (~Qt::ItemIsEditable));
                Vector::LDF::Messages *message =  newfile.getMessages();
                for(auto element:message->MessagesList){
                    if(element->frmName == elem->ScheduleSequence[k]){
                        typeItem->setText("Unconditional");
                        break;
                    }
                }
                if(elem->ScheduleSequence[k] == "MasterReq" ||elem->ScheduleSequence[k] == "SlaveResp"){
                    typeItem->setText("Diagnostic");
                }
                Vector::LDF::EventTriggeredFrames *event = newfile.getEventTriggeredFrames();
                for(auto element:event->EventTriggeredFramesList){
                    if(element->frmName == elem->ScheduleSequence[k]){
                        typeItem->setText("Diagnostic");
                        break;
                    }
                }
                labelItem->setChild(j,1,typeItem);

                QStandardItem *delayItem = new QStandardItem;
                delayItem->setFlags(delayItem->flags() & (~Qt::ItemIsEditable));
                delayItem->setText(elem->RelativeTimeSlot[k]);
                labelItem->setChild(j,2,delayItem);
                j++;
            }
            i++;
        }
    }
    connect(dialogSchTab->ui->scheTabTree,SIGNAL(clicked(QModelIndex)),this,SLOT(showScheTabAttributes(QModelIndex)));
}
void MainWindow::showScheTabAttributes(QModelIndex index){
    ScheattrTableModel->clear();
    dialogSchTab->ui->attributesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    dialogSchTab->ui->attributesTable->horizontalHeader()->setStretchLastSection(false);
    dialogSchTab->ui->groupBox->setTitle("Schedule Table Properties");
    if(!index.parent().isValid()){

        QStandardItem *nameItem = new QStandardItem;
        nameItem->setFlags(nameItem->flags() & (~Qt::ItemIsEditable));
        nameItem->setText("Name");
        ScheattrTableModel->setItem(0,0,nameItem);

        QStandardItem *nameValueItem = new QStandardItem;
        nameValueItem->setFlags(nameValueItem->flags() & (~Qt::ItemIsEditable));
        nameValueItem->setText(index.data().toString());
        ScheattrTableModel->setItem(0,1,nameValueItem);

        QStandardItem *tableIdItem = new QStandardItem;
        tableIdItem->setFlags(tableIdItem->flags() & (~Qt::ItemIsEditable));
        tableIdItem->setText("Table Id");
        ScheattrTableModel->setItem(1,0,tableIdItem);
        //qDebug()<<index;

        QStandardItem *tableIDValueItem = new QStandardItem;
        tableIDValueItem->setFlags(tableIDValueItem->flags() & (~Qt::ItemIsEditable));
        tableIDValueItem->setText(QString::number(index.row()));
        ScheattrTableModel->setItem(1,1,tableIDValueItem);

        QStandardItem *busLoadItem = new QStandardItem;
        busLoadItem->setFlags(busLoadItem->flags() & (~Qt::ItemIsEditable));
        busLoadItem->setText("Bus Load[%]");
        ScheattrTableModel->setItem(2,0,busLoadItem);

        //这里填写BusLoad的Item代码（包括算法计算代码）
        //.....
        //

        QStandardItem *totalCycleTimeItem = new QStandardItem;
        totalCycleTimeItem->setFlags(totalCycleTimeItem->flags() & (~Qt::ItemIsEditable));
        totalCycleTimeItem->setText("Total Cycle Time[ms]");
        ScheattrTableModel->setItem(3,0,totalCycleTimeItem);

        QStandardItem *totalCycleTimeValueItem = new QStandardItem;
        totalCycleTimeValueItem->setFlags(totalCycleTimeValueItem->flags() & (~Qt::ItemIsEditable));
        Vector::LDF::ScheduleTables *scheduleTables = newfile.getScheduleTables();
        quint32 totalValue = 0;
        int idx = index.row();
        if(scheduleTables->configSched != nullptr){
            idx--;
        }
        if(index.data().toString() != "Configuration_Schedule"){
            for(auto elem : scheduleTables->otherScheds[idx]->RelativeTimeSlot){
                totalValue += elem.toUInt();
            }
        }
        else {
            for(auto elem : scheduleTables->configSched->assignNADList)
                totalValue += elem->TimeSlot;
            for(auto elem : scheduleTables->configSched->assignIDRangeList)
                totalValue += elem->TimeSlot;
            for(auto elem : scheduleTables->configSched->conditionalChangeNADList)
                totalValue += elem->TimeSlot;
            for(auto elem : scheduleTables->configSched->dataDumpList)
                totalValue += elem->TimeSlot;
            for(auto elem : scheduleTables->configSched->saveConfigList)
                totalValue += elem->TimeSlot;
            for(auto elem : scheduleTables->configSched->assignIDList)
                totalValue += elem->TimeSlot;
            if(scheduleTables->configSched->freeFormat != nullptr)
                totalValue += scheduleTables->configSched->freeFormat->TimeSlot;

        }
        totalCycleTimeValueItem->setText(QString::number(totalValue));
        ScheattrTableModel->setItem(3,1,totalCycleTimeValueItem);
    }
}
void MainWindow::addMasterReq(QStandardItem *Item){
    for(int i = 0; i <= 7; i++){
        QStandardItem *masterReqItem = new QStandardItem;
        masterReqItem->setIcon(QIcon(":/icons/DiagSignal_icon.jpg"));
        masterReqItem->setFlags(masterReqItem->flags() & (~Qt::ItemIsEditable));
        masterReqItem->setText(QString("MasterReqB%1").arg(i));
        Item->appendRow(masterReqItem);
    }
}
void MainWindow::addSlaveResp(QStandardItem *Item){
    for(int i = 0; i <= 7; i++){
        QStandardItem *slaveRespItem = new QStandardItem;
        slaveRespItem->setIcon(QIcon(":/icons/DiagSignal_icon.jpg"));
        slaveRespItem->setFlags(slaveRespItem->flags() & (~Qt::ItemIsEditable));
        slaveRespItem->setText(QString("SlaveRespB%1").arg(i));
        Item->appendRow(slaveRespItem);
    }
}
void MainWindow::addSlaveInfo(QStandardItem *Item,QString nodeName){
    QStandardItem *publishedSignalabelItem = new QStandardItem;
    publishedSignalabelItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
    publishedSignalabelItem->setFlags(publishedSignalabelItem->flags() & (~Qt::ItemIsEditable));
    publishedSignalabelItem->setText("Published Signals");
    Item->appendRow(publishedSignalabelItem);

    Vector::LDF::SignalsLDF *signalLDF = newfile.getSignalsLDF();
    for(auto elem : signalLDF->SignalsList){
        if( elem->signalPublishedNodeName == nodeName){
            QStandardItem *publishedSignalsItem = new QStandardItem;
            publishedSignalsItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
            publishedSignalsItem->setFlags(publishedSignalsItem->flags() & (~Qt::ItemIsEditable));
            publishedSignalsItem->setText(elem->signalName);
            publishedSignalabelItem->appendRow(publishedSignalsItem);
        }
    }
    addSlaveResp(publishedSignalabelItem);

    QStandardItem *subscribeSignalsLabelItem = new QStandardItem;
    subscribeSignalsLabelItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
    subscribeSignalsLabelItem->setFlags(subscribeSignalsLabelItem->flags() & (~Qt::ItemIsEditable));
    subscribeSignalsLabelItem->setText("Subscribed Signals");
    Item->appendRow(subscribeSignalsLabelItem);
    for(auto elem:signalLDF->SignalsList){
        if(elem->signalSubscribeNodeName.contains(nodeName)){
            QStandardItem *subscribeSignalsItem = new QStandardItem;
            subscribeSignalsItem->setIcon(QIcon(":/icons/Signal_icon.jpg"));
            subscribeSignalsItem->setFlags(subscribeSignalsItem->flags() & (~Qt::ItemIsEditable));
            subscribeSignalsItem->setText(elem->signalName);
            subscribeSignalsLabelItem->appendRow(subscribeSignalsItem);
        }
    }
     addMasterReq(subscribeSignalsLabelItem);

     QStandardItem *publishedFrameLabelItem = new QStandardItem;
     publishedFrameLabelItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
     publishedFrameLabelItem->setFlags(publishedFrameLabelItem->flags() & (~Qt::ItemIsEditable));
     publishedFrameLabelItem->setText("Published Frames");
     Item->appendRow(publishedFrameLabelItem);
     Vector::LDF::Messages *message = newfile.getMessages();
     for(auto elem : message->MessagesList){
         if(elem->frmTransNodeName == nodeName){
             QStandardItem *publishedFrameItem = new QStandardItem;
             publishedFrameItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
             publishedFrameItem->setFlags(publishedFrameItem->flags() & (~Qt::ItemIsEditable));
             publishedFrameItem->setText(elem->frmName);
             publishedFrameLabelItem->appendRow(publishedFrameItem);
         }
     }
     //添加事件触发帧
     Vector::LDF::EventTriggeredFrames *eventTriggeredFrame = newfile.getEventTriggeredFrames();
     for(auto elem : eventTriggeredFrame->EventTriggeredFramesList){
         QStandardItem *eventTriggeredFrameItem = new QStandardItem;
         eventTriggeredFrameItem->setIcon(QIcon(":/icons/DiagFrame_icon.jpg"));
         eventTriggeredFrameItem->setFlags(eventTriggeredFrameItem->flags() & (~Qt::ItemIsEditable));
         eventTriggeredFrameItem->setText(elem->frmName);
         publishedFrameLabelItem->appendRow(eventTriggeredFrameItem);
     }
     //添加SlaveResp
     QStandardItem *publishedFrameSlaveRespItem = new QStandardItem;
     publishedFrameSlaveRespItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
     publishedFrameSlaveRespItem->setFlags(publishedFrameSlaveRespItem->flags() & (~Qt::ItemIsEditable));
     publishedFrameSlaveRespItem->setText("SlaveResp");
     publishedFrameLabelItem->appendRow(publishedFrameSlaveRespItem);
     //添加父结点（Subscribed Frames）;
     QStandardItem *subscribedFrameLabelItem = new QStandardItem;
     subscribedFrameLabelItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
     subscribedFrameLabelItem->setFlags(subscribedFrameLabelItem->flags() & (~Qt::ItemIsEditable));
     subscribedFrameLabelItem->setText("Subscribed Frames");
     Item->appendRow(subscribedFrameLabelItem);
     //添加子内容
     for(auto elem : message->MessagesList){
         bool IsSub = false;
         for(QMap<quint8,QString>::const_iterator iter = elem->signalsMap.cbegin();iter != elem->signalsMap.cend(); iter++){
             for(auto elem2 : signalLDF->SignalsList){
                 if(iter.value() == elem2->signalName && elem2->signalSubscribeNodeName.contains(nodeName))
                     IsSub = true;
             }
         }
         if(IsSub == true){
             QStandardItem *subscribedFrameItem = new QStandardItem;
             subscribedFrameItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
             subscribedFrameItem->setFlags(subscribedFrameItem->flags() & (~Qt::ItemIsEditable));
             subscribedFrameItem->setText(elem->frmName);
             subscribedFrameLabelItem->appendRow(subscribedFrameItem);
         }
     }
     QStandardItem *subscribedFrameMasterReqItem = new QStandardItem;
     subscribedFrameMasterReqItem->setIcon(QIcon(":/icons/Frame_icon.jpg"));
     subscribedFrameMasterReqItem->setFlags(subscribedFrameMasterReqItem->flags() & (~Qt::ItemIsEditable));
     subscribedFrameMasterReqItem->setText("MasterReq");
     subscribedFrameLabelItem->appendRow(subscribedFrameMasterReqItem);

}
void MainWindow::showSignalAttributes(QModelIndex index){
    ui->tableView->setModel(tableModel);
    tableModel->clear();
    if(index.data().toString() == "Published Signals"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Signal"<<"Length[Bit]"<<"Subscribers"<<"Publisher");
        Vector::LDF::SignalsLDF *signalLDF = newfile.getSignalsLDF();
        for(auto elem : signalLDF->SignalsList){
            if(elem->signalPublishedNodeName == index.parent().data().toString()){
                QList<QStandardItem *> itemList;
                QStandardItem *signalsItem = new QStandardItem;
                signalsItem->setFlags(signalsItem->flags() & (~Qt::ItemIsEditable));
                signalsItem->setText(elem->signalName);
                itemList.append(signalsItem);
                QStandardItem *lengthItem = new QStandardItem;
                lengthItem->setFlags(lengthItem->flags() & (~Qt::ItemIsEditable));
                lengthItem->setText(QString::number(elem->bitLength));
                itemList.append(lengthItem);
                QStandardItem *subscribersItem = new QStandardItem;
                subscribersItem->setFlags(subscribersItem->flags() & (~Qt::ItemIsEditable));
                QString subscribers = "";
                for(auto element : elem->signalSubscribeNodeName)
                    subscribers += element + ",";
                subscribers.chop(1);
                subscribersItem->setText(subscribers);
                itemList.append(subscribersItem);
                QStandardItem *publisherItem = new QStandardItem;
                publisherItem->setFlags(publisherItem->flags() & (~Qt::ItemIsEditable));
                publisherItem->setText(elem->signalPublishedNodeName);
                itemList.append(publisherItem);
                tableModel->appendRow(itemList);
            }
        }
        // qDebug()<<index.parent().row();
        if(index.parent().row() == 0)
            addNodeMasterReq();
        else addNodeSlaveResp();
    }
    else if(index.data().toString() == "Subscribed Signals"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Signal"<<"Length[Bit]"<<"Subscribers"<<"Publisher");
        Vector::LDF::SignalsLDF *signalLDF = newfile.getSignalsLDF();
        for(auto elem:signalLDF->SignalsList){
            if(elem->signalSubscribeNodeName.contains(index.parent().data().toString())){
                QList<QStandardItem *> itemList;
                QStandardItem *signalsItem = new QStandardItem;
                signalsItem->setFlags(signalsItem->flags() & (~Qt::ItemIsEditable));
                signalsItem->setText(elem->signalName);
                itemList.append(signalsItem);
                QStandardItem *signalsLengthItem = new QStandardItem;
                signalsLengthItem->setFlags(signalsLengthItem->flags() & (~Qt::ItemIsEditable));
                signalsLengthItem->setText(QString::number(elem->bitLength));
                itemList.append(signalsLengthItem);
                QStandardItem *signalsSubScriItem = new QStandardItem;
                signalsSubScriItem->setFlags(signalsItem->flags() & (~Qt::ItemIsEditable));
                QString subscribers = "";
                for(auto element : elem->signalSubscribeNodeName)
                    subscribers += element + ",";
                subscribers.chop(1);
                signalsSubScriItem->setText(subscribers);
                itemList.append(signalsSubScriItem);
                QStandardItem *signalsPubItem = new QStandardItem;
                signalsPubItem->setFlags(signalsItem->flags() & (~Qt::ItemIsEditable));
                signalsPubItem->setText(elem->signalPublishedNodeName);
                itemList.append(signalsPubItem);
                tableModel->appendRow(itemList);
            }
        }
        if(index.parent().row() == 0){
            addNodeSlaveResp();
        }
        else addNodeMasterReq();
    }
    else if(index.data().toString() == "Published Frames"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Frame"<<"ID"<<"Length[Byte]"<<"Publisher"<<"Subscribers");
        Vector::LDF::Messages *message = newfile.getMessages();
        for(auto elem : message->MessagesList){
            if(elem->frmTransNodeName == index.parent().data().toString()){
                QList<QStandardItem *> itemList;
                QStandardItem *frameItem = new QStandardItem;
                frameItem->setFlags(frameItem->flags() & (~Qt::ItemIsEditable));
                frameItem->setText(elem->frmName);
                itemList.append(frameItem);
                QStandardItem *frameIDItem = new QStandardItem;
                frameIDItem->setFlags(frameItem->flags() & (~Qt::ItemIsEditable));
                frameIDItem->setText(elem->frmId);
                itemList.append(frameIDItem);
                QStandardItem *frameLengthItem = new QStandardItem;
                frameLengthItem->setFlags(frameLengthItem->flags() & (~Qt::ItemIsEditable));
                frameLengthItem->setText(elem->frmLength);
                itemList.append(frameLengthItem);
                QStandardItem *framePubItem = new QStandardItem;
                framePubItem->setFlags(framePubItem->flags() & (~Qt::ItemIsEditable));
                framePubItem->setText(elem->frmTransNodeName);
                itemList.append(framePubItem);
                QStandardItem *frameSubscriItem = new QStandardItem;
                frameSubscriItem->setFlags(frameSubscriItem->flags() & (~Qt::ItemIsEditable));
                QString subscribers = "";
                for(QMap<quint8,QString>::const_iterator iter= elem->signalsMap.cbegin();iter != elem->signalsMap.cend();iter++){
                    int k = 0;
                    int sigIndex = 0;
                    Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
                    for(auto elem2:signalsLDF->SignalsList){
                        if(elem2->signalName == iter.value()){
                            sigIndex = k;
                            break;
                        }
                        k++;
                    }
                    for(auto elem2 : signalsLDF->SignalsList[sigIndex]->signalSubscribeNodeName){
                        if(!subscribers.contains(elem2))
                            subscribers.append(elem2 + ",");
                    }
                }
                subscribers.chop(1);
                frameSubscriItem->setText(subscribers);
                itemList.append(frameSubscriItem);
                tableModel->appendRow(itemList);
            }
        }
    }
    else if(index.data().toString() == "Subscribed Frames"){
        tableModel->setHorizontalHeaderLabels(QStringList()<<"Frame"<<"ID"<<"Length[Byte]"<<"Publisher"<<"Subscribers");
        Vector::LDF::Messages *message = newfile.getMessages();
        Vector::LDF::SignalsLDF *signalLDF = newfile.getSignalsLDF();
        for(auto elem : message->MessagesList){
            bool IsSub = false;
            for(QMap<quint8,QString>::const_iterator iter = elem->signalsMap.cbegin();iter != elem->signalsMap.cend(); iter++){
                for(auto elem2 : signalLDF->SignalsList){
                    if(iter.value() == elem2->signalName && elem2->signalSubscribeNodeName.contains(index.parent().data().toString()))
                        IsSub = true;
                }
            }
            if(IsSub == true){
                QList<QStandardItem *> itemList;
                QStandardItem *frameItem = new QStandardItem;
                frameItem->setFlags(frameItem->flags() & (~Qt::ItemIsEditable));
                frameItem->setText(elem->frmName);
                itemList.append(frameItem);
                QStandardItem *frameIDItem = new QStandardItem;
                frameIDItem->setFlags(frameItem->flags() & (~Qt::ItemIsEditable));
                frameIDItem->setText(elem->frmId);
                itemList.append(frameIDItem);
                QStandardItem *frameLengthItem = new QStandardItem;
                frameLengthItem->setFlags(frameLengthItem->flags() & (~Qt::ItemIsEditable));
                frameLengthItem->setText(elem->frmLength);
                itemList.append(frameLengthItem);
                QStandardItem *framePubItem = new QStandardItem;
                framePubItem->setFlags(framePubItem->flags() & (~Qt::ItemIsEditable));
                framePubItem->setText(elem->frmTransNodeName);
                itemList.append(framePubItem);
                QStandardItem *frameSubscriItem = new QStandardItem;
                frameSubscriItem->setFlags(frameSubscriItem->flags() & (~Qt::ItemIsEditable));
                QString subscribers = "";
                for(QMap<quint8,QString>::const_iterator iter= elem->signalsMap.cbegin();iter != elem->signalsMap.cend();iter++){
                    int k = 0;
                    int sigIndex = 0;
                    Vector::LDF::SignalsLDF *signalsLDF = newfile.getSignalsLDF();
                    for(auto elem2:signalsLDF->SignalsList){
                        if(elem2->signalName == iter.value()){
                            sigIndex = k;
                            break;
                        }
                        k++;
                    }
                    for(auto elem2 : signalsLDF->SignalsList[sigIndex]->signalSubscribeNodeName){
                        if(!subscribers.contains(elem2))
                            subscribers.append(elem2 + ",");
                    }
                }
                subscribers.chop(1);
                frameSubscriItem->setText(subscribers);
                itemList.append(frameSubscriItem);
                tableModel->appendRow(itemList);

            }
        }
    }
}
void MainWindow::addNodeMasterReq(){
    for(int i = 0;i <= 7;i++){
        QList<QStandardItem *> masterMasterReqList;
        QStandardItem *masterMasterReqNameItem = new QStandardItem;
        masterMasterReqNameItem->setFlags(masterMasterReqNameItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqNameItem->setText(QString("MasterReqB%1").arg(i));
        masterMasterReqList.append(masterMasterReqNameItem);
        QStandardItem *masterMasterReqLengthItem = new QStandardItem;
        masterMasterReqLengthItem->setFlags(masterMasterReqLengthItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqLengthItem->setText("8");
        masterMasterReqList.append(masterMasterReqLengthItem);
        QStandardItem *masterMasterReqSubscItem = new QStandardItem;
        masterMasterReqSubscItem->setFlags(masterMasterReqSubscItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqSubscItem->setText("Each slave node");
        masterMasterReqList.append(masterMasterReqSubscItem);
        QStandardItem *masterMasterReqPubItem = new QStandardItem;
        Vector::LDF::Nodes *node = newfile.getNode();
        masterMasterReqPubItem->setFlags(masterMasterReqSubscItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqPubItem->setText(node->masterName);
        masterMasterReqList.append(masterMasterReqPubItem);
        tableModel->appendRow(masterMasterReqList);
    }
}
void MainWindow::addNodeSlaveResp(){
    for(int i = 0;i <= 7;i++){
        QList<QStandardItem *> masterMasterReqList;
        QStandardItem *masterMasterReqNameItem = new QStandardItem;
        masterMasterReqNameItem->setFlags(masterMasterReqNameItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqNameItem->setText(QString("SlaveRespB%1").arg(i));
        masterMasterReqList.append(masterMasterReqNameItem);
        QStandardItem *masterMasterReqLengthItem = new QStandardItem;
        masterMasterReqLengthItem->setFlags(masterMasterReqLengthItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqLengthItem->setText("8");
        masterMasterReqList.append(masterMasterReqLengthItem);
        QStandardItem *masterMasterReqSubscItem = new QStandardItem;
        masterMasterReqSubscItem->setFlags(masterMasterReqSubscItem->flags() & (~Qt::ItemIsEditable));
        Vector::LDF::Nodes *node = newfile.getNode();
        masterMasterReqSubscItem->setText(node->masterName);
        masterMasterReqList.append(masterMasterReqSubscItem);
        QStandardItem *masterMasterReqPubItem = new QStandardItem;
        masterMasterReqPubItem->setFlags(masterMasterReqSubscItem->flags() & (~Qt::ItemIsEditable));
        masterMasterReqPubItem->setText("Each slave node");
        masterMasterReqList.append(masterMasterReqPubItem);
        tableModel->appendRow(masterMasterReqList);
    }
}
void MainWindow::clearContent(){
    tableModel->clear();
    ui->groupBox->setTitle("");
    FrmattriTableModel->clear();
}

void MainWindow::openDbFile(const QString fileName)
{
    qDebug()<<"filename:"<<fileName;
    QString fullFileName = fileName;
    path=fileName;
    openFileTrigger();
}



MainWindow::~MainWindow()
{
    delete ui;
}
