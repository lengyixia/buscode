#include"PanelWidgetBase.h"
#include"lasaLog.h"
#include"panelsiganaldisplaydialog.h"
#include<QDebug>
#include<QMouseEvent>
#include<QMenu>

PanelWidgetBase::PanelWidgetBase( QWidget *parent)
    :QWidget(parent)
{

}

void PanelWidgetBase::setModuleName(const QString &moduleName)
{
    m_moduleName=moduleName;
}

void PanelWidgetBase::setText(const QString &text)
{
    m_text=text;
}

void PanelWidgetBase::openPanelSiganelSelect()
{
    DbDisplayDialog::ChannelFlag flag;
    flag = DbDisplayDialog::kCanFlag;
    AppSingleton<PanelSiganalDisplayDialog>::instance().showEsPanelSiganelDisDialog(5);
    m_sig = AppSingleton<PanelSiganalDisplayDialog>::instance().getAllSignalInfo(flag);

    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "test";
//    emit sigValueChanged(sigInfo.m_msgId,sigInfo.m_vname,sigInfo.m_sigName,sigInfo.defaultText);
}

void PanelWidgetBase::mouseMoveEvent(QMouseEvent *event)
{
    if(m_isMousePress==true)
    {
        move(mapToParent(event->pos())-m_mousePoint);
    }
    else
    {
        QWidget::mouseMoveEvent(event);
    }
}

void PanelWidgetBase::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = true;
        m_mousePoint = event->pos();
    }
}

void PanelWidgetBase::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
    }
    else
    {
        QWidget::mouseReleaseEvent(event);
    }
}

void PanelWidgetBase::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    editor->setWindowIcon(QIcon(":/ICON/addSignal.png"));
    editor->setWindowTitle(m_text);
    editor->insertSplitLine(tr("BasicSettings"));
    editor->editStr(tr("Module Name"),m_moduleName,true);
    editor->editStr(tr("Signal"),m_signal);
    editor->editStr(tr("Text"),m_text);
    editor->editColor(tr("Text Color"),m_textColor);
    editor->editInt(tr("Width"),width(),10,20);
    editor->editInt(tr("Height"),height(),10,20);
}

