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
    setModuleType(ItemType::LCD,signalType::signalAll,component::Display);
    //ui->groupBox->setTitle(getText());
    ui->lcdNumber->setDigitCount(9);
}

void Lcd::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

Lcd::~Lcd()
{
    sabug<<"~Lcd()";
    delete ui;
}


void Lcd::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Settings"));
    editor->editInt(tr("Decimal Place"),m_decimalPlace,1,0,6);
//    editor->insertSplitLine(tr("Symbol"));
//    editor->editStr(tr("symbol"),"1");

}

void Lcd::setvalue(const SigValueInfo &value)
{
    m_pi=value.phyValue;
    sabug<<m_pi;
    numbershow(m_decimalPlace);
}

void Lcd::numbershow(const int &place)
{
    ui->lcdNumber->display(QString::number(m_pi, 'f', place).toDouble());
//    QString formattedString = QString::number(m_pi, 'f', place);
//    double roundedValue = qRound(m_pi * qPow(10.0, place));
//    if (roundedValue < INT_MAX && roundedValue > INT_MIN)
//    { // 确保值在int范围内
//        ui->lcdNumber->display(static_cast<int>(roundedValue)/ qPow(10.0, place));
//    }
//    else
//    {
//        QMessageBox::warning(nullptr,"waring","超出int范围",QMessageBox::Ok);
//    }
}
