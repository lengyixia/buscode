#include "fxrpanelwidget.h"
#include "databasemanager.h"
#include "fxrperiodicmessage.h"
#include "projectobject.h"
#include "panelsignalform.h"
#include "databasemanager.h"

FxrPanelWidget::FxrPanelWidget(QWidget *parent)
    : PanelWidget(Channel::FxrChannel,parent)
{
}

FxrPanelWidget::~FxrPanelWidget()
{
    qDeleteAll(m_msgMap);
}

void FxrPanelWidget::updateSigValue(quint32 msgId, const QString &vName, const QString &sigName, const QString &sigValue)
{
    int j = sigName.indexOf("]");
    QString temp = sigName.mid(j+1,-1);

    if(!isRunning()) return;
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vName);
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
        /// 格式改为了:[值]信号描述，如[9]Reserve.
        /// 所以要去掉sigValue前面的[值]
        QString sigText = sigValue;
        int pos = sigText.indexOf(']');
        if(pos != -1) sigText = sigText.mid(pos+2);
        sig->getValueDescriptionValue(sigText,rawValue);
    }
    //更改同chn，FibexFrameKey相同的数据
    const QString vsName = QString("%1:%2").arg(vName).arg(sigName);
    FxrPeriodicMessage *curMsg = m_msgMap[vsName];
    for(auto it = m_msgMap.begin();it!=m_msgMap.end();++it)
    {
        if(it.key().startsWith(vName))
        {
            FxrPeriodicMessage *msg = it.value();
            if(curMsg->getId()==msg->getId() && curMsg->getOffset()==msg->getOffset() && curMsg->getRepetition()==msg->getRepetition())
            {
                QByteArray ba = msg->getMessage();
                sig->encode((quint8*)ba.data(),rawValue);
                msg->setMessage(ba);
            }
        }
    }
    curMsg->setEnable(true);
}

void FxrPanelWidget::addNewPanelSignalForm(quint32 id, const QString &vName, const QString &sigName, const QString &sigValue, const QString &customName)
{
    //获取信息
    signalInfo sigInfo;
    double defaultValue;
    QString defaultText;
    const QString rname = vName + ":" + sigName;
    if(m_formTable.contains(rname)) return;

    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vName);
    if(!network) return;
    auto [sig,frame] = network->findSignalAndFrameByName(sigName);
    if(!sig) return;
    sigInfo.m_msgId = id;
    sigInfo.m_vname = vName;
    sigInfo.m_sigName = sigName;
    sigInfo.m_valueList = sig->getValueDescriptionTextAll();
    sigInfo.m_unit = sig->m_unit;
    sigInfo.m_minPhyValue = sig->minimumPhyValue();
    sigInfo.m_maxPhyValue = sig->maximumPhyValue();
    defaultValue = sig->rawToPhysicalValue(0);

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

    connect(sigForm, &PanelSignalForm::sigValueChanged, this, &FxrPanelWidget::updateSigValue);
    connect(sigForm, &PanelSignalForm::needDelete,this,&FxrPanelWidget::onNeedDelete);
    connect(sigForm,&PanelSignalForm::selected,this,&FxrPanelWidget::onSelectedFrom);

    //根据信号对应的帧创建一个周期性消息（如果没有创建的话）
    FibexFrameKey fk(frame->m_slotId,frame->m_baseCycle,frame->m_cycleRepetition);
    auto fxrMsg = new FxrPeriodicMessage(vName,fk);
    m_msgMap.insert(rname,fxrMsg);

    /// @date: 2024.07.26 change by MAHG
    /// @brief:当pannel正在运行时添加组件就更新一次值
    if(isRunning())
       updateSigValue(id,vName,sigName,sigForm->value());
    //====================================
}

void FxrPanelWidget::startFunc()
{
    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        updateSigValue(it.value()->msgId(),
                       it.value()->vName(),
                       it.value()->sigName(),
                       it.value()->value());
    }

}

void FxrPanelWidget::sotpFunc()
{
    for(auto &fmsg : m_msgMap)
    {
        fmsg->setEnable(false);
    }
}

void FxrPanelWidget::removeFunc(const QString &rName)
{
    delete m_msgMap[rName];
    m_msgMap.remove(rName);
}
