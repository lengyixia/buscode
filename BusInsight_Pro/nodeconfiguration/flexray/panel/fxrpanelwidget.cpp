#include "fxrpanelwidget.h"
#include "databasemanager.h"
#include "fxrperiodicmessage.h"
#include "projectobject.h"
#include "panelsignalform.h"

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

}

void FxrPanelWidget::addNewPanelSignalForm(quint32 id, const QString &vName, const QString &sigName, const QString &sigValue, const QString &customName)
{
    //获取信息
    SignalInfo sigInfo;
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

    if(sigInfo.m_valueList.empty())
    {
        QString tmp = sigValue.isEmpty() ? QString::number(defaultValue,'f',6)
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
        sigForm = new PanelSignalForm(SignalContinuous,sigInfo,nullptr,QString::number(defaultValue,'f',6));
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
    connect(sigForm,&PanelSignalForm::selected,this,&FxrPanelWidget::restoreStyleSheet);

    //根据信号对应的帧创建一个周期性消息（如果没有创建的话）
    FibexFrameKey fk(frame->m_slotId,frame->m_baseCycle,frame->m_cycleRepetition);
    auto fxrMsg = new FxrPeriodicMessage(vName,fk,frame);
    m_msgMap.insert(rname,fxrMsg);
}

void FxrPanelWidget::startFunc()
{
    for(auto &fmsg : m_msgMap)
    {
        fmsg->setEnable(true);
    }
}

void FxrPanelWidget::sotpFunc()
{
    for(auto &fmsg : m_msgMap)
    {
        fmsg->setEnable(false);
    }
}

void FxrPanelWidget::removeFunc(const QString rName)
{
    delete m_msgMap[rName];
    m_msgMap.remove(rName);
}
