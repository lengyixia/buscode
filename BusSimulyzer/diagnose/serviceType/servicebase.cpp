#include "servicebase.h"
#include "QLineEdit"
#include <QPlainTextEdit>
#include <QMessageBox>
#include "diagnosewindow.h"
#include "checkdiagnosisnamecollision.h"

ServiceBase::ServiceBase(ModelItem * p, QWidget *parent):QWidget(parent),item(p)
{
    /// @date: 2025.07.02 change by mahg
    /// @brief:绑定一个用于处理接收到的数据的虚函数，具体数据处理在每个服务中实现
    item->recvDataCallBack=std::bind(&ServiceBase::recvDiagnoseData,this,std::placeholders::_1);
}

ServiceBase::~ServiceBase()
{
    item->recvDataCallBack=nullptr;
}

void ServiceBase::initPage()
{
    QLineEdit* requestId=this->findChild<QLineEdit*>("requestId");
    if(requestId!=nullptr)
    {
      requestId->setText(QString::number(item->internalRequestId,16));
      connect(requestId,&QLineEdit::editingFinished,this,&ServiceBase::setRequestId);
    }

    QLineEdit* respId=this->findChild<QLineEdit*>("respId");
    if(respId!=nullptr)
    {
        respId->setText(QString::number(item->intermalResponseId,16));
        connect(respId,&QLineEdit::editingFinished,this,&ServiceBase::setResponseId);
    }

    QPlainTextEdit * dis=this->findChild<QPlainTextEdit*>("RawDataDisplay");
    if(dis){
        dis->setPlainText(item->getTxData().toHex(' '));
        connect(this,&ServiceBase::sendDataChanged,dis,&QPlainTextEdit::setPlainText);
    }

    QPlainTextEdit * rawdata=this->findChild<QPlainTextEdit*>("userRawData");
    if(rawdata){
        rawdata->setPlainText(QString(item->userDefineData.toHex(' ')));
        connect(rawdata,&QPlainTextEdit::textChanged,this,&ServiceBase::setUserDefineData);
    }


}

void ServiceBase::noticfyChange()
{
    QString text=item->getTxData().toHex(' ');
    emit sendDataChanged(text);
}

void ServiceBase::setName()
{
    QLineEdit* obj=qobject_cast<QLineEdit*>(sender());
    auto newName=obj->text();
    if(lastEditStr==newName||newName==item->Name)
        return;
    lastEditStr=newName;
    if(newName.trimmed().isEmpty())
        return;
    if(item->m_parent==nullptr)
        return;
    QString groupName=item->m_parent->Name;
    // 首先判断是否在当前组下是否已经有该名称服务
    bool isExist=CheckDiagnosisNameCollision::isServiceNameConflict(groupName,newName.trimmed());
    if(isExist)
    {
        QMessageBox::warning(this,tr("Service Name Conflict"),tr("The diagnostic service name is duplicated. Please rename it."));
        obj->blockSignals(true);
        obj->setText(item->Name);
        obj->blockSignals(false);
        return;
    }
    CheckDiagnosisNameCollision::changeServiceName(groupName,item->Name,newName.trimmed());
    item->Name=newName.trimmed();

}

void ServiceBase::setServiceData(const QByteArray &data)
{
    item->serviceData=data;

    noticfyChange();
}

void ServiceBase::changServiceData(char value, int pos)
{
    if(item->serviceData.size()<pos+1)
        return;
    item->serviceData[pos]=value;
    noticfyChange();
}

void ServiceBase::setUserDefineDataArray(const QByteArray &data)
{
    item->userDefineData=data;
    noticfyChange();
}

void ServiceBase::setUserDefineData()
{
        QPlainTextEdit * rawdata=qobject_cast<QPlainTextEdit *>(sender());
        QString text;
        QTextDocument *document=rawdata->document();
        for(auto textBlock=document->begin();textBlock!=document->end();textBlock=textBlock.next()){
            text.append(textBlock.text());
        }
        text.remove(QRegExp("\\s"));
        item->userDefineData=QByteArray::fromHex(text.toLatin1());

        noticfyChange();
}

void ServiceBase::setRequestId()
{
    QLineEdit* requestId=qobject_cast<QLineEdit*>(sender());
    QString text=requestId->text();
    bool ok;
    int id=text.toInt(&ok,16);
    if(ok)
        item->internalRequestId=id;
}

void ServiceBase::setResponseId()
{
    QLineEdit* resp=qobject_cast<QLineEdit*>(sender());
    QString text=resp->text();
    bool ok;
    int id=text.toInt(&ok,16);
    if(ok)
      item->intermalResponseId=id;
}

void ServiceBase::setIsFunctional(bool b)
{
    item->isFunctionalRequest=b;
}

void ServiceBase::launch()
{
    if(item->serviceId==0xfc)
    {
        QByteArrayList infoList=item->userDefineData2.split(';');
        bool isManual=infoList[1].toUInt();
        QByteArray key=infoList[3].toHex();
        QByteArray fileName=infoList[4];
        if(isManual)
        {
            if(key.isEmpty())
            {
                QMessageBox::warning(this,tr("Warning"),"please input key!");
                return;
            }
        }
        else
        {
            if(fileName.isEmpty())
            {
                QMessageBox::warning(this,tr("Warning"),"please load dll file!");
                return;
            }
        }
    }
    if(this->getItem()->m_window->getIsDignosing())
    {
        QMessageBox::warning(this,tr("Warning"),"There is already a diagnostic task group running!");
    }
    emit requestDiagnose();
}

void ServiceBase::startDiagnose(int protocol, const QString &name, int option)
{
    DiagnoseScriptPara scriptPara;
    scriptPara.isTask=false;
    item->startDiagnose(protocol,name,option,scriptPara);
}

void ServiceBase::recvDiagnoseData(const QByteArray &data)
{
    //do nothing
}

