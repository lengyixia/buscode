#include "lcd.h"
#include "ui_lcd.h"
#include<QMouseEvent>
#include<QMenu>
#include<QLCDNumber>
#include<QtMath>
#include<QDebug>
#include<QMessageBox>
#include<lasaLog.h>
int Lcd::sm_widgetCount=-1;
Lcd::Lcd(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Lcd)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("LCD")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::LCD,SelectType::selectContinuous,component::Display);

    ui->lcdNumber->setDigitCount(9);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->lcdNumber->setCursor(Qt::ArrowCursor);
    ui->lcdNumber->setStyleSheet("QLCDNumber { padding: 12px; }");
}

void Lcd::setText(const QString &text)
{
    ui->label->setText(text+" "+m_un);
    PanelWidgetBase::setText(text/*+" "+m_un*/);
}

void Lcd::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void Lcd::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

double Lcd::getpi()
{
    return m_pi;
}

void Lcd::setpi(double pi)
{
    m_pi=pi;
}

Lcd::~Lcd()
{
    delete ui;
}

void Lcd::copyControl(PanelWidgetBase *control)
{
    this->setDecimal(dynamic_cast<Lcd*>(control)->getDecimal());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<Lcd*>(control)->getText());
    this->setTextColor(dynamic_cast<Lcd*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<Lcd*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<Lcd*>(control)->getBackgroundColor());
    this->setpi(dynamic_cast<Lcd*>(control)->getpi());
    PanelWidgetBase::copyControl(control);
}

void Lcd::refreshSomeIpData()
{
    m_pi = m_sig.m_cpp->getPhyValue().getValueNum();
    numbershow(m_decimalPlace);
}


void Lcd::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
   editor->insertSplitLine(tr("Module Setting"));
    editor->editInt("Effective decimal places",tr("Effective decimal places"),m_decimalPlace,1,0,6);

}

void Lcd::setvalue(const SigValueInfo &value)
{
    m_pi=value.phyValue;
    numbershow(m_decimalPlace);
}

void Lcd::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void Lcd::numbershow(const int &place)
{
//    ui->lcdNumber->setDigitCount(place);
    ui->lcdNumber->display(QString::number(m_pi, 'f', place).toDouble());
}

void Lcd::updateAppearanceBySignal(const signalInfo &signal)
{
    if(signal.m_unit=="")
        m_un=signal.m_unit;
    else
        m_un="("+signal.m_unit+")";
    if(!m_sig.m_fieldName.isEmpty())
    {
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
}

void Lcd::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    m_pi=m_sysVar->value().toDouble();
    numbershow(m_decimalPlace);
}

void Lcd::refreshBySysVar()
{
    m_pi=m_sysVar->value().toDouble();
    numbershow(m_decimalPlace);
}
