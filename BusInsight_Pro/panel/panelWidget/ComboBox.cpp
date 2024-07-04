#include"ComboBox.h"
#include"ui_ComboBox.h"
#include"lasaLog.h"
#include<QMouseEvent>
#include<QMenu>
#include<QComboBox>
int ComboBox::cm_widgetCount=-1;
//QString currentindex;
ComboBox::ComboBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ComboBox)
{
    ui->setupUi(this);
    ++cm_widgetCount;
    auto name=tr("ComboBox")+QString::number(cm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::ComboBox,signalType::signalDiscrete);
    ui->groupBox->setTitle(getText());
    connect(ui->comboBox,&QComboBox::textActivated,this,&ComboBox::onComboBoxTextChanged);
}

void ComboBox::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

ComboBox::~ComboBox()
{
    sabug<<"~ComboBox()";
    delete ui;
}

void ComboBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Gear"));
    QStringList gearValues = str;
    QStringList gearNames =number;
    ui->comboBox->clear();
    gearMap.clear();
    for (int i = 0; i<gearValues.size(); ++i)
    {
        gearMap[gearNames.at(i)] = gearValues.at(i);
        editor->editStr(gearNames.at(i), gearValues.at(i),true);
        ui->comboBox->addItem(gearNames.at(i));
    }
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId);
    sabug<<gearMap;
}

void ComboBox::updateAppearanceBySignal(const signalInfo &signal)
{
    number.clear();
    str.clear();
    maplist=signal.m_valueList;
    sabug<<maplist;
    for (int i=0;i<maplist.size();++i)
    {       QString item=maplist.at(i);
        int endIndex = item.indexOf(']');
        if (endIndex != -1) {
            // 提取数字部分（包括'['但不包括']'）
            QString numberPart = item.mid(1, endIndex - 1);
            // 提取字符串部分（']'之后的部分）
            QString stringPart = item.mid(endIndex + 1);
            // 将结果添加到列表中
            number.append(numberPart);
            str.append(stringPart);
        }
    }

}

void ComboBox::onComboBoxTextChanged()
{
    if(!m_sig.m_sigName.isEmpty())
    {
       emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,gearMap[ui->comboBox->currentText()]) ;
    }
}
