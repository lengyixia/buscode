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
    auto flagSave=AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags();
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags()|Qt::WindowStaysOnTopHint);
    AppSingleton<PanelSiganalDisplayDialog>::instance().showEsPanelSiganelDisDialog(ModuleType::Picture);
    m_sig = AppSingleton<PanelSiganalDisplayDialog>::instance().getAllSignalInfo(flag);
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(flagSave);
    printSignalInfo(m_sig);
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "test";

//    emit sigValueChanged(sigInfo.m_msgId,sigInfo.m_vname,sigInfo.m_sigName,sigInfo.defaultText);
}

void PanelWidgetBase::printSignalInfo(const signalInfo &signal)
{
    sabug<<"m_msgId:"<<signal.m_msgId<<"m_vname:"<<signal.m_vname
        <<"m_sigName:"<<signal.m_sigName<<"m_valueList:"<<signal.m_valueList
       <<"m_unit:"<<signal.m_unit<<"m_minPhyValue:"<<signal.m_minPhyValue
      <<"m_maxPhyValue:"<<signal.m_maxPhyValue<<"defaultValue:"<<signal.defaultValue
     <<"defaultText:"<<signal.defaultText;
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
        return event->accept();
    }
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
            editor->show();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    //return QWidget::mousePressEvent(event);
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
    //editor->clearContent();
    editor->setWindowIcon(QIcon(":/ICON/addSignal.png"));
    editor->setWindowTitle(m_text);
    editor->insertSplitLine(tr("BasicSettings"));
    editor->editStr(tr("Module Name"),m_moduleName,true);
    editor->editStr(tr("Signal"),"door");
    editor->editStr(tr("Text"),m_text);
    editor->editColor(tr("Text Color"),m_textColor);
    editor->editInt(tr("Width"),width(),10,20);
    editor->editInt(tr("Height"),height(),10,20);
}

