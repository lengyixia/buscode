#include "show.h"
#include <QtXml/QDomDocument>
#include <QFile>
#include <QDebug>
#include <QTreeWidget>
#include <QString>
#include <QFileDialog>
#include <arxmlfile.h>


//Linear_Type,    //y=ax+b
//TextTable_Type, //映射为文本
//Identical_Type, //raw和物理值完全相同


void Show::vistComputh(std::shared_ptr<CompuMethod> compu,QTreeWidgetItem *parent_Item)
{

    if(compu==nullptr)
    {
        return;
    }
    QTreeWidgetItem *item;
    QString str;

    std::string c;
    switch (compu->category) {
        case 0:
            c="Line";
            break;
        case 1:
            {
                c="TextTable";
                for(int i=0;compu->table->compuScales.size();i++)
                {

                }
                break;
            }

       case 2:
            c="Identical";
             break;
       befault:
            c="";
    }
    item = new QTreeWidgetItem(parent_Item);
    QString name=QString::fromStdString(c);
    item->setText(0,"category");
    item->setText(1,name);

}

void Show::vistDataConstrs(std::shared_ptr<DataConstrs> constrs,QTreeWidgetItem *parent_Item)
{
    if(constrs==nullptr)
    {
        return;
    }
    QTreeWidgetItem *item;
    QString str;

    item = new QTreeWidgetItem(parent_Item);
    QString llimit=QString::number(constrs->lowerLimit);
    item->setText(0,"LowerLimit");
    item->setText(1,llimit);

    item = new QTreeWidgetItem(parent_Item);
    QString ulimit=QString::number(constrs->upperLimit);
    item->setText(0,"upperLimit");
    item->setText(1,ulimit);

}

void Show::vistNotifier(std::shared_ptr<Notifier>no, QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;

    item = new QTreeWidgetItem(parent_Item);
    QString name=QString::fromStdString(no->shortName);
    item->setText(0,"shortName");
    item->setText(1,name);

    item = new QTreeWidgetItem(parent_Item);
    QString id=QString::number(no->eventId);
    item->setText(0,"Id");
    item->setText(1,id);

    item = new QTreeWidgetItem(parent_Item);
    QString transportProtocol=QString::fromStdString(no->transportProtocol);
    item->setText(0,"transportProtocol");
    item->setText(1,transportProtocol);

}

void Show::vistGet(std::shared_ptr<Getting> get,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    QString id=QString::number(get->methodId);
    item->setText(0,"Id");
    item->setText(1,id);

    item = new QTreeWidgetItem(parent_Item);
    QString transportProtocol=QString::fromStdString(get->transportProtocol);
    item->setText(0,"transportProtocol");
    item->setText(1,transportProtocol);
}

void Show::vistSet(std::shared_ptr<Setting> set,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    QString id=QString::number(set->methodId);
    item->setText(0,"Id");
    item->setText(1,id);

    item = new QTreeWidgetItem(parent_Item);
    QString transportProtocol=QString::fromStdString(set->transportProtocol);
    item->setText(0,"transportProtocol");
    item->setText(1,transportProtocol);
}

void Show::vistEndpoint(std::shared_ptr<Endpoint> p,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    QString addr=QString::fromStdString(p->address);
    item->setText(0,"address");
    item->setText(1,addr);

    item = new QTreeWidgetItem(parent_Item);
    QString so=QString::fromStdString(p->source);
    item->setText(0,"source");
    item->setText(1,so);

    item = new QTreeWidgetItem(parent_Item);
    QString be=QString::fromStdString(p->ipAddressKeepBehavior);
    item->setText(0,"ipAddressKeepBehavior");
    item->setText(1,be);

    item = new QTreeWidgetItem(parent_Item);
    QString networkMask=QString::fromStdString(p->networkMask);
    item->setText(0,"networkMask");
    item->setText(1,networkMask);

    item = new QTreeWidgetItem(parent_Item);
    QString ttl=QString::number(p->ttl);
    item->setText(0,"ttl");
    item->setText(1,ttl);

    item = new QTreeWidgetItem(parent_Item);
    QString vlan=QString::fromStdString(p->vlanName);
    item->setText(0,"vlanName");
    item->setText(1,vlan);

    item = new QTreeWidgetItem(parent_Item);
    QString vlanIdentifier=QString::number(p->vlanIdentifier);
    item->setText(0,"vlanIdentifier");
    item->setText(1,vlanIdentifier);
}

void Show::visitSd(std::shared_ptr<ServiceDiscocery> sd,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    QString port=QString::fromStdString(sd->serviceDiscoveryPort);
    item->setText(0,"sdPort");
    item->setText(1,port);

    item = new QTreeWidgetItem(parent_Item);
    //std::shared_ptr<Endpoint> end=requ->at(i)->unicastEndpoint;
    item->setText(0,"Endpoint");
    vistEndpoint(sd->endpoint,item);
}

void Show::vistEventGroup(std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>eventGroup,QTreeWidgetItem *parent_Item)
{
    if(eventGroup!=nullptr)
    {
        for(int i=0;i<eventGroup->size();i++)
        {
            QTreeWidgetItem *item;
            QString str;
            item = new QTreeWidgetItem(parent_Item);
            QString id=QString::number(eventGroup->at(i)->eventGroupId);
            item->setText(0,"EventGroupId");
            item->setText(1,id);

            item = new QTreeWidgetItem(parent_Item);
            QString name=QString::fromStdString(eventGroup->at(i)->shortName);
            item->setText(0,"shortName");
            item->setText(1,name);
            if(eventGroup->at(i)->notifier!=nullptr)
            {
                for(int j=0;j<eventGroup->at(i)->notifier->size();j++)
                {
                    std::cout<<"note: "<<eventGroup->at(i)->notifier->at(j)->shortName<<endl;
                    item = new QTreeWidgetItem(parent_Item);
                    item->setText(0,"notifier");
                    vistNotifier(eventGroup->at(i)->notifier->at(j),item);
                }
            }
        }
    }
}

void Show::visiSubElement( std::shared_ptr<std::vector<std::shared_ptr<SubElement>>> subelement,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    for(int i=0;i<subelement->size();i++)
    {
        QTreeWidgetItem *item2 = new QTreeWidgetItem(parent_Item);
        item2->setText(0,"["+QString::number(i)+"]");

        item = new QTreeWidgetItem(item2);
        QString name=QString::fromStdString(subelement->at(i)->shortName);
        item->setText(0,"shortName");
        item->setText(1,name);

        item = new QTreeWidgetItem(item2);
        //QString has=QString::fromStdString(subelement->at(i)->subCpp);
        item->setText(0,"Cpp");
        //item->setText(1,has);
        vistCpp(subelement->at(i)->subCpp,item);
    }
}

void Show::vistCpp(std::shared_ptr<Cpp> cpp,QTreeWidgetItem *parent_Item)
{

    std::cout<<"cpp:"<<cpp->shortName<<std::endl;
    if(cpp==nullptr)
    {
        std::cout<<"00"<<std::endl;
        return ;
    }
    QTreeWidgetItem *item;
    QString str;
    //shortName
    item = new QTreeWidgetItem(parent_Item);
    QString name=QString::fromStdString(cpp->shortName);
    item->setText(0,"shortName");
    item->setText(1,name);

    //category
    std::cout<<"category"<<std::endl;
    FieldCategory ca=cpp->categry;
    std::string castr;
    switch (ca) {
        case 0:
            castr="TYPE_REFERENCE";
            break;
        case 1:
            castr="VECTOR";
            break;
        case 2:
            castr="STRUCTURE";
            break;
        case 3:
            castr="VALUE";
            break;
        case 4:
            castr="ARRAY";
            break;
        case 5:
            castr="NONE";
            break;
    }
    item = new QTreeWidgetItem(parent_Item);
    item->setText(0,"category");
    item->setText(1,QString::fromStdString(castr));

    //type
    std::cout<<"type"<<std::endl;
    Type type=cpp->type;
    std::string   typeStr;
    switch (type) {
        case 0:
            typeStr=" none";
            break;
        case 1:
            typeStr="bool";
            break;
        case 2:
            typeStr="uint8_t";
            break;
        case 3:
            typeStr="int8_t";
            break;
        case 4:
            typeStr="uint16_t";
            break;
        case 5:
            typeStr="int16_t";
            break;
        case 6:
            typeStr="uint32_t";
            break;
        case 7:
            typeStr="int32_t";
            break;
        case 8:
            typeStr="uint64_t";
            break;
        case 9:
            typeStr="int64_t";
            break;
        case 10:
            typeStr="float";
            break;
        case 11:
            typeStr="double";
            break;
        default:
            typeStr=" none";
            break;
    }

    item = new QTreeWidgetItem(parent_Item);
    item->setText(0,"type");
    item->setText(1,QString::fromStdString(typeStr));

    //temArgument

    item = new QTreeWidgetItem(parent_Item);
    item->setText(0,"temArgument");
    std::shared_ptr<std::vector<std::shared_ptr<Cpp>>>temArgument=cpp->temArgument;
    if(temArgument!=nullptr)
    {
        std::cout<<"1"<<std::endl;
        std::cout<<"size: "<<temArgument->size()<<std::endl;
        for(int i=0;i<temArgument->size();++i)
        {
            std::cout<<"11"<<std::endl;
            std::shared_ptr<Cpp> tem=temArgument->at(i);
            vistCpp(tem,item);
            std::cout<<"999"<<std::endl;
        }
        std::cout<<"end"<<std::endl;
    }
    //subElemrnt

    item = new QTreeWidgetItem(parent_Item);
    item->setText(0,"SubElement");
    //std::shared_ptr<std::vector<std::shared_ptr<SubElement>>> subelement=cpp->subElement;
    visiSubElement(cpp->subElement,item);


    //computh

//    item = new QTreeWidgetItem(parent_Item);
//    item->setText(0,"Computhed");
//    vistComputh(cpp->computhed,item);

//    //computh
//    item = new QTreeWidgetItem(parent_Item);
//    item->setText(0,"DataConstrs");
//    vistDataConstrs(cpp->dataConstrs,item);
//    std::cout<<"111"<<std::endl;

   // item->setText(1,name);

//    if(subelement!=nullptr)
//    {
//        std::cout<<"1"<<std::endl;
//        std::cout<<"size: "<<subelement->size()<<std::endl;
//        for(int i=0;i<subelement->size();++i)
//        {
//            //std::cout<<"0000000000000000000000000000"<<std::endl;
//            std::shared_ptr<SubElement> sub=subelement->at(i);
//            visiSubElement(sub,item);
//        }
//        std::cout<<"end"<<std::endl;
//    }

}

void Show::vistField(std::shared_ptr<std::vector< std::shared_ptr<FieldInfo>>>field,QTreeWidgetItem *parent_Item)
{
    if(field!=nullptr)
    {
        std::cout<<"999999"<<std::endl;
        QTreeWidgetItem *item;
        QString str;
        for(int i=0;i<field->size();i++)
        {
            QTreeWidgetItem *item2 = new QTreeWidgetItem(parent_Item);
            item2->setText(0,"["+QString::number(i)+"]");

            item = new QTreeWidgetItem(item2);
            QString name=QString::fromStdString(field->at(i)->shortName);
            item->setText(0,"shortName");
            item->setText(1,name);

            item = new QTreeWidgetItem(item2);
            QString has=QString::number(field->at(i)->hasGetSetNotifier);
            item->setText(0,"hasGetSetNotifier");
            item->setText(1,has);

            //cpp
            item = new QTreeWidgetItem(item2);
            std::shared_ptr<Cpp> cpp=field->at(i)->Cpp;
            item->setText(0,"Cpp");
            vistCpp(cpp,item);

            std::cout<<"2200000"<<std::endl;
            //get
            item = new QTreeWidgetItem(item2);
            if(field->at(i)->getting!=nullptr)
            {
                std::shared_ptr<Getting> get=field->at(i)->getting;
                item->setText(0,"get");
                vistGet(get,item);
            }
            item = new QTreeWidgetItem(item2);
            if(field->at(i)->setting!=nullptr)
            {
                std::shared_ptr<Setting> set=field->at(i)->setting;
                item->setText(0,"set");
                vistSet(set,item);
            }


            //vistNotifier
            item = new QTreeWidgetItem(item2);
            if(field->at(i)->notifier!=nullptr)
            {
                std::shared_ptr<Notifier> no=field->at(i)->notifier;
                item->setText(0,"Notifier");
                vistNotifier(no,item);

            }
        }
    }
}

void Show::vistArgument(std::shared_ptr<std::vector< std::shared_ptr<ArgumentData>>> argu,QTreeWidgetItem *parent_Item)
{
    if(argu!=nullptr)
    {
        QTreeWidgetItem *item;
        QString str;
        for(int i=0;i<argu->size();i++)
        {
            QTreeWidgetItem *item2 = new QTreeWidgetItem(parent_Item);
            item2->setText(0,"["+QString::number(i)+"]");

            item = new QTreeWidgetItem(item2);
            QString name=QString::fromStdString(argu->at(i)->shortName);
            item->setText(0,"shortName");
            item->setText(1,name);
            //firection
            item = new QTreeWidgetItem(item2);
            QString dir=QString::fromStdString(argu->at(i)->direction);
            item->setText(0,"direction");
            item->setText(1,dir);

            //cpp
            item = new QTreeWidgetItem(item2);
            std::shared_ptr<Cpp> cpp=argu->at(i)->cpp;
            item->setText(0,"Cpp");
            vistCpp(cpp,item);


        }
    }
}

void Show::visitMethod(std::shared_ptr<std::vector< std::shared_ptr<MethodInfo>>>method,QTreeWidgetItem *parent_Item)
{
    if(method!=nullptr)
    {
        QTreeWidgetItem *item;
        QString str;
        for(int i=0;i<method->size();i++)
        {
            QTreeWidgetItem *item2 = new QTreeWidgetItem(parent_Item);
            item2->setText(0,"["+QString::number(i)+"]");

            item = new QTreeWidgetItem(item2);
            QString name=QString::fromStdString(method->at(i)->shortName);
            item->setText(0,"shortName");
            item->setText(1,name);

            item = new QTreeWidgetItem(item2);
            QString id=QString::number(method->at(i)->methodId);
            item->setText(0,"methodId");
            item->setText(1,id);

            item = new QTreeWidgetItem(item2);
            QString transportProtocol=QString::fromStdString(method->at(i)->transportProtocol);
            item->setText(0,"transportProtocol");
            item->setText(1,transportProtocol);

            item = new QTreeWidgetItem(item2);
            QString fireAndForget=QString::fromStdString(method->at(i)->fireAndForget);
            item->setText(0,"fireAndForget");
            item->setText(1,fireAndForget);

            //vistArgument
            item = new QTreeWidgetItem(item2);
            std::shared_ptr<std::vector<std::shared_ptr<ArgumentData>>>argumentData=method->at(i)->ArgumentData;
            item->setText(0,"ArgumentData");
            vistArgument(argumentData,item);
        }

    }

}

void Show::visitClientConfig(std::shared_ptr<ClientConfig> client,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    QString initalDelayMaxValue=QString::number(client->initalDelayMaxValue);
    item->setText(0,"initalDelayMaxValue");
    item->setText(1,initalDelayMaxValue);

    item = new QTreeWidgetItem(parent_Item);
    QString initalDelayMinValue=QString::number(client->initalDelayMinValue);
    item->setText(0,"initalDelayMinValue");
    item->setText(1,initalDelayMinValue);

    item = new QTreeWidgetItem(parent_Item);
    QString initialRepetitionMax=QString::number(client->initialRepetitionMax);
    item->setText(0,"initialRepetitionMax");
    item->setText(1,initialRepetitionMax);

    item = new QTreeWidgetItem(parent_Item);
    QString initialRepetitionsBaseDelay=QString::number(client->initialRepetitionsBaseDelay);
    item->setText(0,"initialRepetitionsBaseDelay");
    item->setText(1,initialRepetitionsBaseDelay);

    item = new QTreeWidgetItem(parent_Item);
    QString serviceFindTimeToLive=QString::number(client->serviceFindTimeToLive);
    item->setText(0,"serviceFindTimeToLive");
    item->setText(1,serviceFindTimeToLive);

}

void Show::visitServiceConfig(std::shared_ptr<ServerConfig>server,QTreeWidgetItem *parent_Item)
{
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    QString initalDelayMaxValue=QString::number(server->initalDelayMaxValue);
    item->setText(0,"initalDelayMaxValue");
    item->setText(1,initalDelayMaxValue);

    item = new QTreeWidgetItem(parent_Item);
    QString initalDelayMinValue=QString::number(server->initalDelayMinValue);
    item->setText(0,"initalDelayMinValue");
    item->setText(1,initalDelayMinValue);

    item = new QTreeWidgetItem(parent_Item);
    QString initialRepetitionMax=QString::number(server->initialRepetitionMax);
    item->setText(0,"initialRepetitionMax");
    item->setText(1,initialRepetitionMax);

    item = new QTreeWidgetItem(parent_Item);
    QString initialRepetitionsBaseDelay=QString::number(server->initialRepetitionsBaseDelay);
    item->setText(0,"initialRepetitionsBaseDelay");
    item->setText(1,initialRepetitionsBaseDelay);

    item = new QTreeWidgetItem(parent_Item);
    QString serviceFindTimeToLive=QString::number(server->serviceFindTimeToLive);
    item->setText(0,"serviceFindTimeToLive");
    item->setText(1,serviceFindTimeToLive);

    item = new QTreeWidgetItem(parent_Item);
    QString offerCyclicDelay=QString::number(server->offerCyclicDelay);
    item->setText(0,"offerCyclicDelay");
    item->setText(1,offerCyclicDelay);

    item = new QTreeWidgetItem(parent_Item);
    QString requestResponseDelayMax=QString::number(server->requestResponseDelayMax);
    item->setText(0,"requestResponseDelayMax");
    item->setText(1,requestResponseDelayMax);

    item = new QTreeWidgetItem(parent_Item);
    QString requestResponseDelayMin=QString::number(server->requestResponseDelayMin);
    item->setText(0,"requestResponseDelayMin");
    item->setText(1,requestResponseDelayMin);

    item = new QTreeWidgetItem(parent_Item);
    QString serviceOfferTimeToLive=QString::number(server->serviceOfferTimeToLive);
    item->setText(0,"serviceOfferTimeToLive");
    item->setText(1,serviceOfferTimeToLive);

}


void Show::visitRequired(std::shared_ptr<std::vector< std::shared_ptr<RequiredServiceInstaceInfo>>>requ,QTreeWidgetItem *parent_Item)
{
    if(requ!=nullptr)
    {
        std::cout<<"999999999999"<<std::endl;
        QTreeWidgetItem *item;
        QString str;
        for(int i=0;i<requ->size();i++)
        {
            QTreeWidgetItem *item2 = new QTreeWidgetItem(parent_Item);
            item2->setText(0,"["+QString::number(i)+"]");

            item = new QTreeWidgetItem(item2);
            QString name=QString::fromStdString(requ->at(i)->shortName);
            item->setText(0,"shortName");
            item->setText(1,name);

            item = new QTreeWidgetItem(item2);
            QString id=QString::number(requ->at(i)->requiredServiceInstanceId);
            item->setText(0,"requiredServiceInstanceId");
            item->setText(1,id);

            item = new QTreeWidgetItem(item2);
            QString protocol=QString::fromStdString(requ->at(i)->protocol);
            item->setText(0,"protocol");
            item->setText(1,protocol);

            item = new QTreeWidgetItem(item2);
            QString port=QString::number(requ->at(i)->port);
            item->setText(0,"port");
            item->setText(1,port);

            item = new QTreeWidgetItem(item2);
            QString requiredMinorVersion=QString::number(requ->at(i)->requiredMinorVersion);
            item->setText(0,"requiredMinorVersion");
            item->setText(1,requiredMinorVersion);

            item = new QTreeWidgetItem(item2);
            std::shared_ptr<Endpoint> end=requ->at(i)->unicastEndpoint;
            item->setText(0,"unicastEndpoint");
            vistEndpoint(end,item);

            item = new QTreeWidgetItem(item2);
            std::shared_ptr<ServiceDiscocery> sdend=requ->at(i)->sd;
            item->setText(0,"sd");
            //vistEndpoint(sdend,item);
            visitSd(sdend,item);

            //visitClientConfig
            item = new QTreeWidgetItem(item2);
            std::shared_ptr<ClientConfig> client=requ->at(i)->config;
            item->setText(0,"config");
            this->visitClientConfig(client,item);
       }
    }
}

void Show::visitProvided(std::shared_ptr<std::vector< std::shared_ptr<ProvidedServiceInstaceInfo>>>pro,QTreeWidgetItem *parent_Item)
{
    if(pro!=nullptr)
    {
        std::cout<<"999999999999"<<std::endl;
        QTreeWidgetItem *item;
        QString str;
        for(int i=0;i<pro->size();i++)
        {
            QTreeWidgetItem *item2 = new QTreeWidgetItem(parent_Item);
            item2->setText(0,"["+QString::number(i)+"]");

            item = new QTreeWidgetItem(item2);
            QString name=QString::fromStdString(pro->at(i)->shortName);
            item->setText(0,"shortName");
            item->setText(1,name);

            item = new QTreeWidgetItem(item2);
            QString protocol=QString::fromStdString(pro->at(i)->protocol);
            item->setText(0,"protocol");
            item->setText(1,protocol);

            item = new QTreeWidgetItem(item2);
            QString port=QString::number(pro->at(i)->port);
            item->setText(0,"port");
            item->setText(1,port);

            item = new QTreeWidgetItem(item2);
            QString id=QString::number(pro->at(i)->serviceInstanceId);
            item->setText(0,"serviceInstanceId");
            item->setText(1,id);

            item = new QTreeWidgetItem(item2);
            std::shared_ptr<Endpoint> end=pro->at(i)->unicastEndpoint;
            item->setText(0,"unicastEndpoint");
            vistEndpoint(end,item);

            item = new QTreeWidgetItem(item2);
            std::shared_ptr<ServiceDiscocery> sdend=pro->at(i)->sd;
            item->setText(0,"sd");
            //vistEndpoint(sdend,item);
            visitSd(sdend,item);

//            item = new QTreeWidgetItem(item2);
//            QString requiredMinorVersion=QString::number(requ->at(i)->requiredMinorVersion);
//            item->setText(0,"requiredMinorVersion");
//            item->setText(1,requiredMinorVersion);

            //visitClientConfig
            item = new QTreeWidgetItem(item2);
            std::shared_ptr<ServerConfig> ser=pro->at(i)->config;
            item->setText(0,"config");
            this->visitServiceConfig(ser,item);
       }
    }

}

void Show:: visitTree(std::shared_ptr<InterfaceInformation> &info,QTreeWidgetItem *parent_Item)
{

    std::cout<<"shortName: "<<info->shortName<<std::endl;
    QTreeWidgetItem *item;
    QString str;
    item = new QTreeWidgetItem(parent_Item);
    str=QString::fromStdString(info->shortName);
    item->setText(0,str);

    if(info->providedServiceInstaceInfo->size()>0)
    {
        item->setText(1,"provided");
    }else
    {
        item->setText(1,"required");
    }

    QTreeWidgetItem *item11 = new QTreeWidgetItem(item);
    item11->setText(0,"serviceInterfaceId");
    QString  id=QString::number(info->serviceInterfaceId);
    item11->setText(1,id);

//    //endpint
//    QTreeWidgetItem *item12 = new QTreeWidgetItem(item);
//    item12->setText(0,"endpoint");
//    if(info->endpoint!=nullptr)
//    {
//       this->vistEndpoint(info->endpoint,item12);
//    }


    //EventGroup
    QTreeWidgetItem *item13 = new QTreeWidgetItem(item);
    item13->setText(0,"eventGroup");
    if(info->eventGroup!=nullptr)
    {
        std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>eventGroup =info->eventGroup;
        this->vistEventGroup(eventGroup,item13);
    }
    std::cout<<"12"<<std::endl;

    std::cout<<"3222222233333333333333333333"<<std::endl;


    //std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field
    //Field
    QTreeWidgetItem *item14 = new QTreeWidgetItem(item);
    item14->setText(0,"Field");
    if(info->field!=nullptr)
    {
        std::cout<<"00000"<<std::endl;
        std::cout<<info->field<<std::endl;
        std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field =info->field;
        this->vistField(field,item14);

    }
    std::cout<<"123"<<std::endl;

    //method
    QTreeWidgetItem *item15 = new QTreeWidgetItem(item);
    item15->setText(0,"method");
    if(info->method!=nullptr)
    {
        std::shared_ptr<std::vector<std::shared_ptr<MethodInfo>>> method =info->method;
        this->visitMethod(method,item15);
    }
    std::cout<<"1234"<<std::endl;


    //visitRequired
    QTreeWidgetItem *item16 = new QTreeWidgetItem(item);
    item16->setText(0,"requiredServiceInstace");
    if(info->requiredServiceInstaceInfo!=nullptr)
    {
        std::cout<<"11111"<<std::endl;
        std::shared_ptr<std::vector<std::shared_ptr<RequiredServiceInstaceInfo>>> requiredServiceInstace =info->requiredServiceInstaceInfo;
        this->visitRequired(requiredServiceInstace,item16);
    }
    //visitprovided
    QTreeWidgetItem *item17 = new QTreeWidgetItem(item);
    item17->setText(0,"providedServiceInstace");
    if(info->providedServiceInstaceInfo!=nullptr)
    {
        std::cout<<"11111"<<std::endl;
        std::shared_ptr<std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>>> providedServiceInstace =info->providedServiceInstaceInfo;
        this->visitProvided(providedServiceInstace,item17);
    }


    //interfaceMajorersion
    QTreeWidgetItem *item18 = new QTreeWidgetItem(item);
    item18->setText(0,"interfaceMajorersion");
    QString major=QString::number(info->interfaceMajorversion);
    item18->setText(0,"interfaceMajorersion");
    item18->setText(1,major);


    //interfaceMajorersion
    QTreeWidgetItem *item19 = new QTreeWidgetItem(item);
    item19->setText(0,"interfaceMinorVersion");
    QString interfaceMinorVersion=QString::number(info->interfaceMinorVersion);
    item19->setText(0,"interfaceMinorVersion");
    item19->setText(1,interfaceMinorVersion);


//    item11->setText(1,id);
//    QTreeWidgetItem *item12 = new QTreeWidgetItem(item);
//    item12->setText(0,"protocol");
//    //item12->setText(1,QString(service->protocol.c_str()));
//    QTreeWidgetItem *item13 = new QTreeWidgetItem(item);
   // item13->setText(0,"provideServiceInstance");
/*
    if(reInstance!=nullptr)
    {
        QTreeWidgetItem *item23 = new QTreeWidgetItem(item13);
        item23->setText(0,"requiredMinorVersion");
        item23->setText(1,QString::number(reInstance->requiredMinorVersion));
        QTreeWidgetItem *item24 = new QTreeWidgetItem(item13);
        item24->setText(0,"requiredServiceInstanceId");
        item24->setText(1,QString(QString::number(reInstance->requiredServiceInstanceId)));
    }

    */
}

void Show::parseFile( QTreeWidgetItem *item,ArxmlFile * ar)
{
//     ArxmlFile * ar= new ArxmlFile("C:/Users/wangjian/Desktop/arxml/12.arxml");
//     ar->init();
     std::shared_ptr<InterfaceInformation> interfaceInfo;
     std::vector<std::string> names;
     ar->getAllServiceInterfaceNames(names);

     for(std::string n:names)
     {
        // std::cout<<"n: "<<n<<std::endl;
         int res=ar->getServiceInterfaceInformation(n.c_str(),interfaceInfo);
         std::cout<<"res: "<<res<<std::endl;
         if(res==0)
         {
            visitTree(interfaceInfo,item);
         }
     }
}

Show::Show()
{

}
