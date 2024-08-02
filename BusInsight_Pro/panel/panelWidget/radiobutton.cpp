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
    auto name=tr("ButtonGroup")+QString::number(sm_widgetCount);
    setText(name);

    ui->radioButton->setCursor(Qt::ArrowCursor);
    ui->scrollArea->setCursor(Qt::ArrowCursor);
    setModuleName(name);
    setModuleType(ItemType::RadioButton,signalType::signalAll,component::SendData);

    m_buttonGroup=new QButtonGroup(this);
    m_buttonGroup->addButton(ui->radioButton, 0);
    m_radioButtons<<ui->radioButton;


    connect(ui->radioButton,&QRadioButton::clicked,[=](){
        auto value=ui->radioButton->property("value").toInt();
        if(!m_sig.m_sigName.isEmpty())
        {
            emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
            sabug<<value;
        }
    });
}
void RadioButton::setText(const QString &text)
{
    ui->label->setText(text);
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
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}


void RadioButton::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_number=attri->getAttriValue("numberset").toInt();
    SetRadio(m_number);
//    for(int i=0;i<m_number;i++)
//    {

//        QString radioname = QString("RadioButton%1").arg(i + 1);
//        if(radioname=="RadioButton1")
//            radioname="RadioButton";
//        m_radioButtons[i]->setProperty("value",attri->getAttriValue(radioname));
//    }
    auto children=attri->getChildren();
    foreach(auto child,children)
    {
        QString name=child.second->getName();
        QString value=child.second->getAttriValue("value").toString();
        QStringList parts = name.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
        int lastNumber=parts.last().toInt();
        if(lastNumber==0)
            lastNumber=1;
        m_radioButtons[lastNumber-1]->setProperty("value",value);
    }
}

void RadioButton::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("numberset",m_number);
    //    for(auto item:m_radioButtons)
    //    {
    //        attri->setAttribute(item->text(),item->property("value"));
    //    }
    if(m_type==1)
    {
        for(auto item:m_radioButtons)
        {
            auto child=attri->addChild(reRadioMap[item->text()]);
            child->setAttribute("value",item->property("value"));
        }
    }
    else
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
         editor->editStr(reRadioMap[m_radioButtons[i]->text()], m_analog.at(i),true);
    }
    else
    {

       editor->editInt(tr("Number Setting"),m_number,1,1,10);
    for(auto item:m_radioButtons)
    {
        editor->editLineEdit(item->text(),item->property("value").toInt());
    }
}
}

void RadioButton::updateAppearanceBySignal(const signalInfo &signal)
{
    RadioMap.clear();
    number.clear();
    m_type=signal.type;
    sabug<<signal.type;
    m_analog=signal.m_valueList;
    if(signal.type==1)
    {
        SetRadio(m_analog.size());
        for(int i=1;i<=m_analog.size();i++)
        {
            if(i==1)
            {
                m_radioButtons[i-1]->setText(QString("RadioButton"));
            }
            else
            m_radioButtons[i-1]->setText(QString("RadioButton %1").arg(i));
        }
     for(int i=0;i<m_analog.size();i++)
     {
         RadioMap[m_radioButtons[i]->text()]=m_analog.at(i);//radiobutton ->信号中值
         reRadioMap[m_analog.at(i)]=m_radioButtons[i]->text();//双向映射
         m_radioButtons[i]->setText(m_analog.at(i));
     }
     sabug<<"hello im here:"<<RadioMap;
        for (int i=0;i<m_analog.size();++i)
        {       QString item=m_analog.at(i);
            int endIndex = item.indexOf(']');
            if (endIndex != -1) {
                // 提取数字部分（包括'['但不包括']'）
                QString numberPart = item.mid(1, endIndex - 1);
                // 将结果添加到列表中
                number.append(numberPart);
            }
        }
        m_number=m_analog.size();
        for(int i=0;i<m_analog.size();i++)
        {
            m_radioButtons[i]->setProperty("value",number.at(i));
        }
    }
else
       {
        SetRadio(1);
        m_radioButtons[0]->setText(QString("RadioButton"));
        m_radioButtons[0]->setProperty("value",0);
        m_number=0;
        }
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void RadioButton::customInstallFilter(bool install)
{


}

//void RadioButton::DisPlay(const int &displayValue)
//{
//    for (QRadioButton *button : m_radioButtons)
//    {
//        button->setEnabled(displayValue);
//    }
//}

QList<QRadioButton*> RadioButton::SetRadio(const int &number)
{
    QList<QRadioButton*> madd;
    int sz=m_radioButtons.size();
<<<<<<< HEAD
    QWidget *internalWidget = ui->scrollArea->widget();
    QLayout *layout= ui->scrollArea->layout();

//        if (!internalWidget) {
//            internalWidget = new QWidget;
//            QVBoxLayout *layout = new QVBoxLayout(internalWidget);
//            ui->scrollArea->setWidget(internalWidget);
//            ui->scrollArea->setWidgetResizable(true); // 可选，根据需求设置
//        }
=======
    //    QLayout *layout= ui->groupBox->layout();
    QWidget *internalWidget = ui->scrollArea->widget();

    if (!internalWidget) {
        internalWidget = new QWidget;
        QVBoxLayout *layout = new QVBoxLayout(internalWidget);
        ui->scrollArea->setWidget(internalWidget);
        ui->scrollArea->setWidgetResizable(true); // 可选，根据需求设置
    }
>>>>>>> d3b8d38575d289381725d01a1ecee92735184896


    while(sz>number)
    {
        auto p=m_radioButtons.takeLast();
        auto layout = internalWidget->layout();
        layout->removeWidget(p);
        p->deleteLater();
        sz=m_radioButtons.size();
    }

    while(sz<number)
    {
<<<<<<< HEAD
       auto *button = new QRadioButton(QString("RadioButton %1").arg(sz+1)/*, ui->scrollAreaWidgetContents_2*/); // 设置
       auto layout = internalWidget->layout();
//       layout->addWidget(ui->radioButton);
       layout->addWidget(button); // 将按钮添加到布局中
       button->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Preferred);
       m_buttonGroup->addButton(button, sz+1); // 将按钮添加到按钮组中
       m_radioButtons.append(button);
       sz=m_radioButtons.size();
       connect(button,&QRadioButton::clicked,[=]()
       {
              auto value=button->property("value").toInt();
              if(!m_sig.m_sigName.isEmpty())
              {
                  emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
                  sabug<<value;
              }
       });
       madd<<button;
   }
//    ui->scrollAreaWidgetContents_2->layout()->update();
=======
        auto *button = new QRadioButton(QString("RadioButton %1").arg(sz+1), ui->scrollAreaWidgetContents_2); // 设置
        auto layout = internalWidget->layout();
        //       layout->addWidget(ui->radioButton);
        layout->addWidget(button); // 将按钮添加到布局中
        m_buttonGroup->addButton(button, sz+1); // 将按钮添加到按钮组中
        m_radioButtons.append(button);
        sz=m_radioButtons.size();
        connect(button,&QRadioButton::clicked,[=](){
            auto value=button->property("value").toInt();
            if(!m_sig.m_sigName.isEmpty())
            {
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
                sabug<<value;
            }
        });
        madd<<button;
    }
    ui->scrollAreaWidgetContents_2->layout()->update();
>>>>>>> d3b8d38575d289381725d01a1ecee92735184896
    return madd;
}

bool RadioButton::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)
    PanelWidgetBase::event(event);
    return false;
}



