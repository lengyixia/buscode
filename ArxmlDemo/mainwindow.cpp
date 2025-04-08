#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "show.h"
#include <QTreeWidget>
#include <QDebug>
#include <QSettings>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("xml解析");
    ui->treeWidget->setHeaderLabels(QStringList()<<"label"<<"text");
    ui->treeWidget->setColumnWidth(0,130);
    ui->treeWidget->setColumnWidth(1,160);

    connect(ui->treeWidget, &QTreeWidget::itemClicked, this, &MainWindow::onTreeClicked);
    //创建初始化arxml
    this->Item = new QTreeWidgetItem(ui->treeWidget);

    qRegisterMetaType<QSpinBox*>("QSpinBox*");

    QString settingPath=qApp->applicationDirPath()+"/config.ini";
    QSettings setting(settingPath,QSettings::IniFormat,this);
    ui->lineEdit->setText(setting.value("InterfaceIp").toString());
    ui->spinBox->setValue(setting.value("udpPort").toInt());
    ui->spinBox_2->setValue(setting.value("tcpServerPort").toInt());
    ui->spinBox_3->setValue(setting.value("ClientId").toInt());

    ui->lineEdit_2->setText(setting.value("SdIpAddr").toString());
    ui->spinBox_4->setValue(setting.value("SdPort").toInt());

    ui->listView->setModel(&listModel);

    testLightData.resize(24);

}

MainWindow::~MainWindow()
{
    libSomeIpExit();
    delete ui;

}

void MainWindow::on_pushButton_clicked()
{
    libSomeIpInit(ui->spinBox_3->value(),ui->lineEdit->text().toLatin1().data(),ui->spinBox->value(),ui->spinBox_2->value());
    auto fuction=std::bind(&MainWindow::valuechangedCb,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
    setServiceFieldValueCallBackObj(fuction);

    if(ui->radioButton->isChecked())
    {
        OfferServiceInfo offer;
        offer.serviceId=ui->spinBox_7->value();
        offer.instanceId=ui->spinBox_8->value();
        offer.majorVersion=ui->spinBox_9->value();
        offer.minorVersion=ui->spinBox_10->value();
        offer.ttl=ui->spinBox_11->value();
        QByteArray addr=ui->lineEdit_2->text().toLatin1();
        offer.sdAddrParamit.destSdIp=addr.data();
        offer.sdAddrParamit.destPort=ui->spinBox_4->value();
        vector<ServiceField> fields;
        for(auto& info:ServiceFieldInfo)
        {
            fields.emplace_back(ServiceField());
            auto& field=fields.back();          
            field.fieldName=info.first.c_str();
            field.fieldValue.elementType=info.second.valueType;
            if(field.fieldValue.elementType<=E_DOUBLE)
                field.fieldValue.setValue(info.second.value);
            else
            {
                field.fieldValue.setStructureValue(testLightData.data(),testLightData.size());
            }
            field.fieldFunction.getter=info.second.getter;
            field.fieldFunction.setter=info.second.setter;
            field.fieldFunction.notify=info.second.notifier;
        }

        offer.field=fields.data();
        offer.fieldNumber=fields.size();

        vector<EventGroupInfo> eventGroups;
        for(auto& group:EventGroupParamit)
        {
            eventGroups.emplace_back(EventGroupInfo());
            auto& egroup= eventGroups.back();
            egroup.eventGroupId=group.first;
            egroup.notifierId=group.second.data();
            egroup.idNumber=group.second.size();
        }

        offer.eventGroup=eventGroups.data();
        offer.eventGroupNumber=eventGroups.size();
        if(ui->checkBox_4->isChecked())
        {
            EndPoint first;
            QByteArray ip1=ui->lineEdit_6->text().toLatin1();
            first.IpString=ip1.data();
            first.family=IpV4;
            addOfferService(&offer,UseOptionType(ui->comboBox_4->currentIndex()),&first);
        }
        else
        {
          addOfferService(&offer,UseOptionType(ui->comboBox_4->currentIndex()),nullptr);
        }
    }
    else
    {
        RequiredServiceInfo required;
        required.serviceId=ui->spinBox_7->value();
        required.instanceId=ui->spinBox_8->value();
        required.majorVersion=ui->spinBox_9->value();
        required.minorVersion=ui->spinBox_10->value();
        required.ttl=ui->spinBox_11->value();
        QByteArray addr=ui->lineEdit_2->text().toLatin1();
        required.sdAddrParamit.destSdIp=addr.data();
        required.sdAddrParamit.destPort=ui->spinBox_4->value();
        vector<ServiceField> fields;
        for(auto& info:ServiceFieldInfo)
        {
            fields.emplace_back(ServiceField());
            auto& field=fields.back();            
            field.fieldName=info.first.c_str();
            field.fieldValue.elementType=info.second.valueType;
            field.fieldValue.setValue(info.second.value);
            field.fieldFunction.getter=info.second.getter;
            field.fieldFunction.setter=info.second.setter;
            field.fieldFunction.notify=info.second.notifier;
        }

        required.field=fields.data();
        required.fieldNumber=fields.size();
        auto groupId=ui->comboBox_3->currentText().toInt();
        required.groupToSubscript.eventGroupId=groupId;
        required.groupToSubscript.initialData=ui->checkBox->isChecked();
        required.groupToSubscript.ttl=ui->spinBox_24->value();
        required.groupToSubscript.isReliable=ui->checkBox_3->isChecked();
        required.groupToSubscript.subscritptWhenFound=ui->checkBox_2->isChecked();
        if(ui->checkBox_4->isChecked())
        {
            EndPoint first;
            QByteArray ip1=ui->lineEdit_6->text().toLatin1();
            first.IpString=ip1.data();
            first.family=IpV4;
            addRequiredService(&required,&first);
        }
        else
            addRequiredService(&required);

    }
}


void MainWindow::on_pushButton_2_clicked()
{
    startSomeIp();
}


void MainWindow::on_pushButton_3_clicked()
{
    stopSomeIp();
}


void MainWindow::on_spinBox_12_valueChanged(int arg1)
{
    ElementValue value;
    int ret=readServiceFieldValue(ui->spinBox_7->value(),ui->comboBox_2->currentText().toLatin1().data(),&value);
    qDebug()<<"read value ret:"<<ret;
    value.setValue(arg1);
    ret=setServiceFieldValue(ui->spinBox_7->value(),ui->comboBox_2->currentText().toLatin1().data(),&value);
    qDebug()<<"set value ret:"<<ret;
}

void MainWindow::valuechangedCb(uint16_t s, uint16_t e, const char * name, const ElementValue *v)
{
    qDebug()<<"call back:"<<s<<e<<name<<v->value();

    string nm(name);
    auto& fp=ServiceFieldInfo.at(nm);
    fp.value=v->value();
    if(ui->comboBox_2->currentText()==QString(name))
    {
        QSpinBox* box=ui->spinBox_12;
        QMetaObject::invokeMethod(this,"setSpinBoxValue",Q_ARG(QSpinBox*,box),Q_ARG(int,v->value()));
    }

}

void MainWindow::setSpinBoxValue(QSpinBox * box, int v)
{
    box->blockSignals(true);
    box->setValue(v);
    box->blockSignals(false);
}

//点击选择arxml树槽函数
void MainWindow::onTreeClicked(QTreeWidgetItem *item, int column)
{

    QString interfaceName=item->text(column);
    qDebug()<<"item: "<<item->text(column);
    std::shared_ptr<InterfaceInformation> interface;
    ar->getServiceInterfaceInformation(interfaceName.toStdString().c_str(),interface);
    if(interface==nullptr)
    {
        return;
    }
    //server
    if(interface->providedServiceInstaceInfo->size()>0)
    {
        ui->radioButton_2->setChecked(true);
        std::shared_ptr<Endpoint> endpoint=interface->providedServiceInstaceInfo->at(0)->unicastEndpoint;
        auto string=QString::fromStdString(endpoint->address);
        ui->lineEdit_3->setText(string);
        auto index=string.lastIndexOf(".");
        string.remove(index+1,string.size());
        string.append("1");
        ui->lineEdit_6->setText(string);
        if(interface->providedServiceInstaceInfo->at(0)->protocol=="UDP")
        {
            ui->spinBox->setValue(interface->providedServiceInstaceInfo->at(0)->port);
        }
        if(interface->providedServiceInstaceInfo->at(0)->protocol=="TCP")
        {
            ui->spinBox_2->setValue(interface->providedServiceInstaceInfo->at(0)->port);
        }
        //sd
        std::shared_ptr<ServiceDiscocery> sd=interface->providedServiceInstaceInfo->at(0)->sd;
        ui->lineEdit_2->setText(QString::fromStdString(sd->endpoint->address));
        ui->spinBox_4->setValue(std::stoi(sd->serviceDiscoveryPort));


        //OfferServiceInfo
        ui->spinBox_7->setValue(interface->serviceInterfaceId);
        if(interface->providedServiceInstaceInfo->size()>0)
        {
            ui->spinBox_8->setValue(interface->providedServiceInstaceInfo->at(0)->serviceInstanceId);
                //此处的ttl为sd中endpoint的ttl
            ui->spinBox_11->setValue(interface->providedServiceInstaceInfo->at(0)->sd->endpoint->ttl);
        }
        ui->spinBox_9->setValue(interface->interfaceMajorversion);
        ui->spinBox_10->setValue(interface->interfaceMinorVersion);

        //feld
        std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field=interface->field;
        ServiceFieldInfo.clear();
        ui->comboBox_2->blockSignals(true);
        ui->comboBox_2->clear();
        for(auto& fe:*field)
        {
            FieldPara para;
            if(fe->getting)
                para.getter=fe->getting->methodId;
            if(fe->setting)
                para.setter=fe->setting->methodId;
            if(fe->notifier)
                para.notifier=fe->notifier->eventId;
            if(fe->Cpp->categry==TYPE_REFERENCE||fe->Cpp->categry==VALUE)
            {
                para.valueType=(ElementValueType)fe->Cpp->type;
                para.value=fe->Cpp->currntValue;
            }
            else
            {
                if(fe->Cpp->categry==VECTOR)
                {
                    para.valueType= E_VECTOR;
                }
                if(fe->Cpp->categry==STRUCTURE)
                {
                    para.valueType= E_STRUCTURE;
                }
                if(fe->Cpp->categry==ARRAY)
                {
                    para.valueType= E_ARRAY;
                }
                para.value=0;

            }
            ServiceFieldInfo[fe->shortName]=para;
            ui->comboBox_2->addItem(QString::fromStdString(fe->shortName));
        }
        ui->comboBox_2->blockSignals(false);
        ui->comboBox_2->setCurrentIndex(0);
        qDebug()<<"bbbbbb";

        //EventGroup
        std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>eventGroup=interface->eventGroup;
        EventGroupParamit.clear();
        ui->comboBox_3->blockSignals(true);
        ui->comboBox_3->clear();
        for(auto& eg:*eventGroup)
        {
            vector<NotifierId> events;
            std::shared_ptr<std::vector<std::shared_ptr<Notifier>>>notifier=eg->notifier;

            for(auto& noti:*notifier)
            {
                events.emplace_back(noti->eventId);
            }
            EventGroupParamit[eg->eventGroupId]= events;
            ui->comboBox_3->addItem(QString::number(eg->eventGroupId));
        }
        ui->comboBox_3->blockSignals(false);
        ui->comboBox_3->setCurrentIndex(0);

    }
    //client
    else
    {
        if(interface->requiredServiceInstaceInfo->size()>0)
        {
            ui->radioButton->setChecked(true);
            std::shared_ptr<Endpoint> endpoint=interface->requiredServiceInstaceInfo->at(0)->unicastEndpoint;
            auto string=QString::fromStdString(endpoint->address);
            ui->lineEdit_3->setText(string);
            auto index=string.lastIndexOf(".");
            string.remove(index+1,string.size());
            string.append("1");
            ui->lineEdit_6->setText(string);
            if(interface->requiredServiceInstaceInfo->at(0)->protocol=="UDP")
            {
                //这里有问题
                // ui->spinBox->setValue(interface->requiredServiceInstaceInfo->at(0)->port);
            }
            if(interface->requiredServiceInstaceInfo->at(0)->protocol=="TCP")
            {
                ui->spinBox_2->setValue(interface->requiredServiceInstaceInfo->at(0)->port);
            }
            //sd
            std::shared_ptr<ServiceDiscocery> sd=interface->requiredServiceInstaceInfo->at(0)->sd;
            ui->lineEdit_2->setText(QString::fromStdString(sd->endpoint->address));
            ui->spinBox_4->setValue(std::stoi(sd->serviceDiscoveryPort));


            //require
            ui->spinBox_7->setValue(interface->serviceInterfaceId);
            if(interface->requiredServiceInstaceInfo->size()>0)
            {
                ui->spinBox_8->setValue(interface->requiredServiceInstaceInfo->at(0)->requiredServiceInstanceId);
                    //此处的ttl为sd中endpoint的ttl
                ui->spinBox_11->setValue(interface->requiredServiceInstaceInfo->at(0)->sd->endpoint->ttl);
            }
            ui->spinBox_9->setValue(interface->interfaceMajorversion);
            ui->spinBox_10->setValue(interface->interfaceMinorVersion);

            //feld
            std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field=interface->field;
            ServiceFieldInfo.clear();
            ui->comboBox_2->blockSignals(true);
            ui->comboBox_2->clear();
            for(auto& fe:*field)
            {
                FieldPara para;
                if(fe->getting)
                    para.getter=fe->getting->methodId;
                if(fe->setting)
                    para.setter=fe->setting->methodId;
                if(fe->notifier)
                    para.notifier=fe->notifier->eventId;
                if(fe->Cpp->categry==TYPE_REFERENCE||fe->Cpp->categry==VALUE)
                {
                    para.valueType=(ElementValueType)fe->Cpp->type;
                    para.value=fe->Cpp->currntValue;
                }
                else
                {
                    if(fe->Cpp->categry==VECTOR)
                    {
                        para.valueType= E_VECTOR;
                    }
                    if(fe->Cpp->categry==STRUCTURE)
                    {
                        para.valueType= E_STRUCTURE;
                    }
                    if(fe->Cpp->categry==ARRAY)
                    {
                        para.valueType= E_ARRAY;
                    }

                }
                ServiceFieldInfo[fe->shortName]=para;
                ui->comboBox_2->addItem(QString::fromStdString(fe->shortName));
            }
            on_comboBox_2_currentTextChanged(ui->comboBox_2->currentText());
            ui->comboBox_2->blockSignals(false);

            //EventGroup
            std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>eventGroup=interface->eventGroup;
            EventGroupParamit.clear();
            ui->comboBox_3->blockSignals(true);
            ui->comboBox_3->clear();
            for(auto& eg:*eventGroup)
            {
                vector<NotifierId> events;
                std::shared_ptr<std::vector<std::shared_ptr<Notifier>>>notifier=eg->notifier;

                for(auto& noti:*notifier)
                {
                    events.emplace_back(noti->eventId);
                }
                EventGroupParamit[eg->eventGroupId]= events;
                ui->comboBox_3->addItem(QString::number(eg->eventGroupId));
            }
            on_comboBox_3_currentTextChanged(ui->comboBox_3->currentText());
            ui->comboBox_3->blockSignals(false);
        }
    }

}


void clearTreeItemChildren(QTreeWidgetItem *item)
{
    if (item == nullptr) {
        return;
    }
    // 循环移除所有子节点
    while (item->childCount() > 0) {
        // 移除并释放第一个子节点
        delete item->takeChild(0);
    }
}

void MainWindow::on_pushButton_5_clicked()
{
    // 弹出文件选择对话框，获取用户选择的文件路径
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("选择Arxml文件"),
                                                    "",
                                                    tr("所有文件 (*.*)"));

    if (!fileName.isEmpty())
    {
        if(this->Item==nullptr)
        {
            this->Item=new QTreeWidgetItem(ui->treeWidget);
        }
        Item->setText(0,"解析结果:");
        clearTreeItemChildren(Item);

        ar= new ArxmlFile(fileName.toStdString().c_str());
        ar->init();
        this->s.parseFile(this->Item, ar);

    } else {
        qDebug() << "用户取消了文件选择";
    }


}

void MainWindow::on_comboBox_3_currentTextChanged(const QString &arg1)
{
    try{
    auto & vec=EventGroupParamit.at(arg1.toInt());
    QStringList list;
    for(auto& v:vec)
    {
        list.append(QString::number(v));
    }
    listModel.setStringList(list);
    }
    catch(std::out_of_range)
    {
        qDebug()<<"key"<<arg1.toInt();
    }
}


void MainWindow::on_comboBox_2_currentTextChanged(const QString &arg1)
{
    try{
    auto& fildPara=ServiceFieldInfo.at(arg1.toStdString());
    qDebug()<<"value type:"<<fildPara.valueType;
    ui->comboBox->setCurrentIndex(fildPara.valueType);
    ui->spinBox_12->setValue(fildPara.value);
    ui->spinBox_13->setValue(fildPara.getter);
    ui->spinBox_14->setValue(fildPara.setter);
    ui->spinBox_15->setValue(fildPara.notifier);
    }
    catch(std::out_of_range)
    {
        qDebug()<<"rang over!";
    }
}


void MainWindow::on_checkBox_5_clicked(bool checked)
{
    testLightData.at(ui->spinBox_16->value())=checked;
}


void MainWindow::on_pushButton_4_clicked()
{
    ElementValue value;
    int ret=readServiceFieldValue(ui->spinBox_7->value(),ui->comboBox_2->currentText().toLatin1().data(),&value);
    qDebug()<<"read value ret:"<<ret;
    if(value.elementType!=E_STRUCTURE)
        return;
    value.setStructureValue(testLightData.data(),testLightData.size());
    ret=setServiceFieldValue(ui->spinBox_7->value(),ui->comboBox_2->currentText().toLatin1().data(),&value);
    qDebug()<<"set value ret:"<<ret;
}


void MainWindow::on_spinBox_16_valueChanged(int arg1)
{
    testLightData.at(arg1)=ui->checkBox_5->checkState()?1:0;
}


void MainWindow::on_pushButton_6_clicked()
{

}

