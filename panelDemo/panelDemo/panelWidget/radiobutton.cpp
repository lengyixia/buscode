#include "radiobutton.h"
#include "ui_radiobutton.h"
#include<QMouseEvent>
#include<QMenu>

int RadioButton::sm_widgetCount=-1;
RadioButton::RadioButton(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::RadioButton)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("Group")+QString::number(sm_widgetCount);
    PanelWidgetBase::setText(name);
    ui->groupBox->setTitle(getText());
    m_buttonGroup=new QButtonGroup(this);
    m_buttonGroup->addButton(ui->radioButton, 0);
    m_radioButtons<<ui->radioButton;
}

void RadioButton::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

void RadioButton::setRValue(int index, const QString &value)
{
   if(index>=m_radioButtons.size())
            return;
   sabug<<"hang hao:"<<index;
   sabug<<"zz"<<value;
   m_radioButtons[index]->setProperty("value",value);
}

RadioButton::~RadioButton()
{
    delete ui;
}



void RadioButton::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("General"));
    editor->editStr(tr("Display Only"),"1");
    editor->insertSplitLine(tr("Settings"));
    editor->editInt(tr("Number Setting"),m_number,1,1,10);




}

void RadioButton::DisPlay(const int &displayValue)
{
    for (QRadioButton *button : m_radioButtons)
    {
        button->setEnabled(displayValue);
    }
}

void RadioButton::SetRadio(const int &number)
{
    int sz=m_radioButtons.size();
    QLayout *layout= ui->groupBox->layout();
    while(sz>number)
    {
        auto p=m_radioButtons.takeLast();
        layout->removeWidget(p);
        p->deleteLater();
        sz=m_radioButtons.size();
    }

    while(sz<number)
    {
       auto *button = new QRadioButton(QString("RadioButton %1").arg(sz+1), ui->groupBox); // 设置parent为ui->groupBox
       layout->addWidget(button); // 将按钮添加到ui->groupBox的布局中
       m_buttonGroup->addButton(button, sz+1); // 将按钮添加到按钮组中
       m_radioButtons.append(button);
       sz=m_radioButtons.size();

       connect(button,&QRadioButton::click,this,[&](){
           auto value=button->property("value").toString();
       });

    }
    //---------


//    QList<QAbstractButton*> buttons= m_buttonGroup->buttons();
//    QLayout *layout= ui->groupBox->layout();
//    for (QAbstractButton *button : buttons)
//    {
//        layout->removeWidget(button);
//        m_buttonGroup->removeButton(button);
//        delete button; // 删除按钮以避免内存泄漏
//    }
//    m_radioButtons.clear();
//    for (int i = 1; i <= number; ++i)
//    { // 注意：这里是从1开始，并且包括number
//        auto *button = new QRadioButton(QString("RadioButton %1").arg(i), ui->groupBox); // 设置parent为ui->groupBox
//        layout->addWidget(button); // 将按钮添加到ui->groupBox的布局中
//        m_buttonGroup->addButton(button, i); // 将按钮添加到按钮组中
//        m_radioButtons.append(button);
//    }
}

void RadioButton::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            PanelPropertyEditorDialog editor(this);
            addPropToEditor(&editor);
            editor.move(QCursor::pos());
            editor.resize(300,600);
            editor.exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }

    PanelWidgetBase::mousePressEvent(event);
}
