#include "paneldialog.h"
#include "ui_paneldialog.h"
#include "dbobjselectdialog.h"
#include <QDebug>
#include "panelsignalform.h"
#include <QMessageBox>
#include "databasemanager.h"
#include "periodicmessage.h"

#define SHOWCOLUM 2
#define MAXCOLUMWIDHT 400
#define MINCOLUMWIDHT 300

PanelDialog::PanelDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PanelDialog),
    m_channel(Channel(Channel::CanChannel,"CAN-1"))
{
    Q_ASSERT(m_channel.type == Channel::CanChannel);
    ui->setupUi(this);

    QFont font;
    font.setPixelSize(16);
    qApp->setFont(font);

    for(int i=0;i<SHOWCOLUM;i++)
    {
       QWidget* wid=new QWidget;
       wid->setSizePolicy(QSizePolicy::Policy::Maximum,QSizePolicy::Policy::Preferred);
       wid->setMaximumWidth(MAXCOLUMWIDHT);
       QVBoxLayout* vlay=new QVBoxLayout;
       wid->setLayout(vlay);
       vlay->addStretch();
       vlay->setAlignment(Qt::AlignLeft);
       ui->horizontalLayout_3->setAlignment(Qt::AlignLeft);
       ui->horizontalLayout_3->addWidget(wid,1);
       m_widgets.append(wid);
    }
    //fillConfig();
    setWindowFlag(Qt::WindowMinMaxButtonsHint);
    ui->panelScrollAera->ensureWidgetVisible(ui->panelAera);
    ui->panelAera->setStyleSheet("background-color:rgb(240,240,240);");
}

PanelDialog::~PanelDialog()
{
    delete ui;
}

void PanelDialog::resizeEvent(QResizeEvent *event)
{
    return QDialog::resizeEvent(event);
}

void PanelDialog::UpdateSigValue(quint32 msgId, const QString &sigName, const QString &sigValue)
{
    qDebug() << QString("msgId:%1,sigName:%2,sigValue:%3").arg(msgId).arg(sigName).arg(sigValue);

    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_channel.name);
    if(!network) return;
    auto sig = network->findSignalByName(sigName);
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
        sig->getValueDescriptionValue(sigValue,rawValue);
    }

    for(const auto &pmsg : PeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getId() == msgId)
        {
            sig->encode((uint8_t*)pmsg->getDataRef().data(),rawValue);
        }
    }
}

void PanelDialog::onNeedDelete(const QString &name)
{
    auto psf = m_formTable[name];
    m_formTable.remove(name);
    psf->deleteLater();
}

void PanelDialog::addItem(PanelSignalForm *item)
{
    int column=0;
    QVBoxLayout* firstlay=dynamic_cast<QVBoxLayout*>(m_widgets.first()->layout());
    int count=firstlay->count();
    for (int i=0;i<m_widgets.size();i++) {
      QVBoxLayout* lay=dynamic_cast<QVBoxLayout*>(m_widgets.at(i)->layout());
      if(count>lay->count())
      {
         count=lay->count();
         column=i;
      }
    }
    QVBoxLayout* lay=dynamic_cast<QVBoxLayout*>(m_widgets.at(column)->layout());
    int pos=lay->count()-1;
    lay->insertWidget(pos,item);
}

void PanelDialog::on_addSignalButton_clicked()
{
    Q_ASSERT(m_channel.type == Channel::CanChannel);
    if(!m_dbcSigSelDialog)
    {
        m_dbcSigSelDialog = new DbcSignalSelectDialog(m_channel,this);
    }
    if(!m_dbcSigSelDialog->customExec()) return;

    QStringList sigNameList;
    QList<quint32> msgdbcKeyList;
    if(!m_dbcSigSelDialog->getSelectSignal(sigNameList, msgdbcKeyList)) return;
    if(sigNameList.empty()) return;

    for(int i =0;i<sigNameList.size();++i)
    {
        if(m_formTable.contains(sigNameList[i]))
        {
            QMessageBox::warning(this, tr("Exist Already"), tr("Signal Has Already Existed In The Panel!!!"));
            return;
        }
    }

    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_channel.name);
    Q_ASSERT(network);
                                           //value,text
    QList<std::tuple<SignalInfo,double,QString>> selectInfos;
    for(int i =0;i<sigNameList.size();++i)
    {
        SignalInfo sigInfo;
        double defaultValue;
        QString defaultText;
        auto sig = network->findSignalByName(sigNameList.at(i));
        if(!sig) continue;

        sigInfo.m_msgId = msgdbcKeyList[i];
        sigInfo.m_sigName = sigNameList[i];
        sigInfo.m_valueList = sig->getValueDescriptionTextAll();
        sigInfo.m_unit = sig->unit;
        sigInfo.m_minPhyValue = sig->minimumPhysicalValue;
        sigInfo.m_maxPhyValue = sig->maximumPhysicalValue;

        defaultValue = sig->rawToPhysicalValue(0);
        if(sigInfo.m_valueList.empty())
        {
            sigInfo.m_valueList.append(QString("%1").arg(QString::number(defaultValue, 'f', 6)));
        }
        else
        {
            defaultText = sig->getValueDescriptionText(defaultValue);
        }
        selectInfos.push_back(std::make_tuple(sigInfo,defaultValue,defaultText));
    }


    //添加控件
    PanelSignalForm *sigForm = nullptr;
    for (int i = 0; i < selectInfos.size(); i++)
    {
        auto aaaa = std::get<0>(selectInfos[i]);
        qDebug() << aaaa.m_minPhyValue << "," << aaaa.m_maxPhyValue;
        if (std::get<0>(selectInfos[i]).m_valueList.size() == 1)
        {
            sigForm = new PanelSignalForm(SignalContinuous, std::get<0>(selectInfos[i]), nullptr, "", QString("%1").arg(QString::number(std::get<1>(selectInfos[i]), 'f', 6)));
        }
        else
        {
            sigForm = new PanelSignalForm(SignalDiscrete, std::get<0>(selectInfos[i]), nullptr, "", QString("%1").arg(std::get<2>(selectInfos[i])), std::get<2>(selectInfos[i]));
        }

        addItem(sigForm);
        // where to delete TODO
        m_formTable.insert(sigNameList[i], sigForm);
        connect(sigForm, &PanelSignalForm::sigValueChanged, this, &PanelDialog::UpdateSigValue);
        connect(sigForm, &PanelSignalForm::needDelete,this,&PanelDialog::onNeedDelete);
    }
}

void PanelDialog::on_DeleteAllButton_clicked()
{
    m_formTable.clear(); // crash?
}
