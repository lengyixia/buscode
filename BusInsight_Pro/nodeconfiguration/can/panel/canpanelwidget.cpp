#include "canpanelwidget.h"
#include "databasemanager.h"
#include "canperiodicmessage.h"
#include "projectobject.h"
#include "panelsignalform.h"
#include "appsingleton.h"

CanPanelWidget::CanPanelWidget(QWidget *parent)
    : PanelWidget(Channel::CanChannel,parent)
{
    m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,true,this);
    m_configWidget->hide();
}

void CanPanelWidget::updateSigValue(quint32 msgId, const QString &vName, const QString &sigName, const QString &sigValue)
{
    int j = sigName.indexOf("]");
    QString temp = sigName.mid(j+1,-1);

    //qDebug() <<QString("msgId:%1,vName:%2,sigName:%3,sigValue:%4").arg(msgId).arg(vName,sigName,sigValue);
    if(!isRunning()) return;
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
    if(!network) return;
    auto sig = network->findSignalByName(temp);
    if(!sig) return;

    bool ok;
    double value = sigValue.toDouble(&ok);
    double rawValue = 0;
    if(ok) //滑动条
    {
        rawValue = sig->physicalToRawValue(value);
    }
    else //下拉框
    {
        /// @date: 2024.01.18 change by whm
        /// @brief:格式改为了:[值]信号描述，如[9]Reserve.
        /// 所以要去掉sigValue前面的[值]
        QString sigText = sigValue;
        int pos = sigText.indexOf(']');
        if(pos != -1) sigText = sigText.mid(pos+1);
        sig->getValueDescriptionValue(sigText,rawValue);
    }

    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == vName && pmsg->getId() == msgId)
        {
            sig->encode((uint8_t*)pmsg->getMessageRef().data(),rawValue);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
        }
    }
}

void CanPanelWidget::addNewPanelSignalForm(quint32 id, const QString &vName, const QString &sigName, const QString &sigValue, const QString &customName)
{
    //获取信息
    SignalInfo sigInfo;
    double defaultValue;
    QString defaultText;
    const QString rname = vName + ":" + sigName;
    if(m_formTable.contains(rname)) return;

    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
    if(!network) return;
    auto sig = network->findSignalByName(sigName);
    if(!sig) return;
    sigInfo.m_msgId = id;
    sigInfo.m_vname = vName;
    sigInfo.m_sigName = sigName;
    sigInfo.m_valueList = sig->getValueDescriptionTextAll();
    sigInfo.m_unit = sig->unit;
    sigInfo.m_minPhyValue = sig->minimumPhyValue();
    sigInfo.m_maxPhyValue = sig->maximumPhyValue();
    defaultValue = sig->rawToPhysicalValue(0);

    if(!m_signal.contains(id))
    {
        m_configWidget->setMessage(vName,sigName,id);
        m_signal[id].append(rname);
    }

    QString tmp;
    if(sigInfo.m_valueList.empty())
    {
        tmp = sigValue.isEmpty() ? QString::number(defaultValue,'f',6)
                                       : sigValue;
        sigInfo.m_valueList.append(tmp);
    }
    else
    {
        defaultText = sigValue.isEmpty() ? sig->getValueDescriptionText(defaultValue)
                                         : sigValue;
    }

    //创建控件
    PanelSignalForm *sigForm = nullptr;
    if(sigInfo.m_valueList.size()==1)
    {
//        sigForm = new PanelSignalForm(SignalContinuous,sigInfo,nullptr,QString::number(defaultValue,'f',6));
        sigForm = new PanelSignalForm(SignalContinuous,sigInfo,nullptr,tmp);
    }
    else
    {
        sigForm = new PanelSignalForm(SignalDiscrete,sigInfo,nullptr,defaultText,defaultText);
    }
    if(!customName.isEmpty()) sigForm->setCustomName(customName);
    addItem(sigForm);
    m_formTable.insert(rname,sigForm);
    connect(sigForm, &PanelSignalForm::sigValueChanged, this, &CanPanelWidget::updateSigValue);
    connect(sigForm, &PanelSignalForm::needDelete,this,&CanPanelWidget::onNeedDelete);
    connect(sigForm,&PanelSignalForm::selected,this,&CanPanelWidget::onSelectedFrom);
}

void CanPanelWidget::startFunc()
{
    m_configWidget->penelEnable();
    //启动时先发送一遍信号
    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        updateSigValue(it.value()->msgId(),
                       it.value()->vName(),
                       it.value()->sigName(),
                       it.value()->value());
    }
}

void CanPanelWidget::sotpFunc()
{
    m_configWidget->panelDisbale();
}

void CanPanelWidget::removeFunc(const QString &rName)
{
//    for(auto it = m_signal.cbegin();it!=m_signal.cend();++it)
//    {
//        if(it.value().contains(rName))
//        {
//            if(it.value().size() == 1){
//                m_configWidget->delesignal(it.key());
//                m_signal.remove(it.key());
//                break;
//            }

//            break;
//        }
//    }

    auto it = m_signal.begin();
    while (it != m_signal.end()) {
        // 检查当前 QList<QString> 是否包含特定的字符串 rName
        if (it.value().contains(rName)) {
            // 检查 QList 中元素的数量
            if (it.value().size() == 1) {
                // 如果 QList 只有一个元素，且为 rName，则移除整个键
                m_configWidget->delesignal(it.key());
                it = m_signal.erase(it); // erase 后 it 自动更新到下一个元素
            } else {
                // 如果 QList 中不止一个元素，需要删除特定的字符串 rName
                it.value().removeOne(rName);
                ++it; // 手动更新迭代器
            }
        } else {
            ++it; // 如果不包含，直接移动到下一个元素
        }
    }
}
