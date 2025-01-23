#include "radiobutton.h"
#include "ui_radiobutton.h"
#include<QMouseEvent>
#include<QMenu>
#include <QScrollArea>
int RadioButton::sm_widgetCount=-1;
RadioButton::RadioButton(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::RadioButton)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("RadioButton")+QString::number(sm_widgetCount);
    setText(name);

    ui->radioButton->setCursor(Qt::ArrowCursor);
    ui->widget->setCursor(Qt::ArrowCursor);
    setModuleName(name);
    setModuleType(ItemType::RadioButton,signalType::signalAll,component::SendData);

    m_buttonGroup=new QButtonGroup(this);
    m_buttonGroup->addButton(ui->radioButton, 0);
    m_radioButtons<<ui->radioButton;


    connect(ui->radioButton,&QRadioButton::clicked,[=](){
        auto value=ui->radioButton->property("value").toInt();
        if(!m_sig.m_sigName.isEmpty())
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                   if(!network) return;
                   auto sig = network->findSignalByName(m_sig.m_sigName);
                   if(!sig) return;
            auto phyvalue =sig->rawToPhysicalValue(value);
            emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(phyvalue)) ;
            sabug<<value;
        }
    });
}
void RadioButton::setText(const QString &text)
{
    ui->radioButton->setText(text);
    PanelWidgetBase::setText(text);
}

void RadioButton::setTextColor(const QColor &color)
{
//    for (QRadioButton* radioButton : m_radioButtons)
//    {
//            if (radioButton) {
//                PanelWidgetBase::setTextColor(color);
//                auto palette = radioButton->palette();
//                palette.setColor(QPalette::WindowText, color);
//                radioButton->setPalette(palette);
//            }
//    }
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->radioButton->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->radioButton->setPalette(palette);
}


void RadioButton::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_number=attri->getAttriValue("numberset").toInt();
    auto children=attri->getChildren();
    int m=0;
    foreach(auto child,children)
    {
        QString name=child.second->getName();
        QString value=child.second->getAttriValue("value").toString();
        m_radioButtons[m]->setText(name);
        m_radioButtons[m]->setProperty("value",value);
        m++;
    }
}

void RadioButton::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("numberset",m_number);
        for(auto item:m_radioButtons)
        {
            auto child=attri->addChild(item->text());
            child->setAttribute("value",item->property("value"));
        }
}

void RadioButton::setRValue(int index, const QString &value)
{

    if(index>m_radioButtons.size())
        return;
    sabug<<"hang hao:"<<index;
    sabug<<"zz"<<value;
    m_radioButtons[index-1]->setProperty("value",value);
}

RadioButton::~RadioButton()
{
    delete ui;
}



void RadioButton::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
//    editor->editBool(tr("Display Only"),ui->radioButton->isEnabled(),"false","true");
    sabug<<"m_radioButtons.length():"<<m_radioButtons.length();
    if(m_type==1)
    {

        for(int i=0;i<m_analog.size();i++)
            editor->editLineEdit2(reRadioMap[m_analog.at(i)],reRadioMap[m_analog.at(i)], m_radioButtons[i]->text());
    }
    else
    {
        editor->editInt("Number Setting",tr("Number Setting"),m_number,1,1,10);
        for(auto item:m_radioButtons)
        {
            editor->editLineEdit(item->text(),item->text(),item->property("value").toInt());
        }
    }
}

void RadioButton::updateAppearanceBySignal(const signalInfo &signal)
{
    RadioMap.clear();
    number.clear();
    m_type=signal.type;
    m_analog=signal.m_valueList;
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void RadioButton::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

bool RadioButton::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)
    PanelWidgetBase::event(event);
    return false;
}



