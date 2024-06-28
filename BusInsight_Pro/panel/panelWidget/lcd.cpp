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
    PanelWidgetBase::setModuleName(tr("LCD"));
    PanelWidgetBase::setText(tr("Lcd")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
    ui->lcdNumber->display(static_cast<int>(qRound(m_pi * qPow(10.0, m_decimalPlace)))/ qPow(10.0, m_decimalPlace));
}

void Lcd::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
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
    editor->editInt(tr("Decimal Place"),m_decimalPlace,1,0,8);
//    editor->editInt(tr("Number of Digits"),m_digitnumber,1,1,6);
    editor->insertSplitLine(tr("Symbol"));
    editor->editStr(tr("symbol"),"1");

}

void Lcd::numbershow(const int &place)
{
    //    ui->lcdNumber->display(qRound( m_pi* qPow(10.0, place)) / qPow(10.0, place));

    ui->lcdNumber->setDigitCount(place+2);
    QString formattedString = QString::number(m_pi, 'f', place);
    double roundedValue = qRound(m_pi * qPow(10.0, place));
    if (roundedValue < INT_MAX && roundedValue > INT_MIN)
    { // 确保值在int范围内
        ui->lcdNumber->display(static_cast<int>(roundedValue)/ qPow(10.0, place));
    }
    else
    {
        QMessageBox::warning(nullptr,"waring","超出int范围",QMessageBox::Ok);
    }
}




void Lcd::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            connect(editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            addPropToEditor(editor);
            editor->move(QCursor::pos());
            editor->resize(300,600);
            editor->exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    PanelWidgetBase::mousePressEvent(event);
}

