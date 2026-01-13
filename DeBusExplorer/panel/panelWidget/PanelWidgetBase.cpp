#include"PanelWidgetBase.h"
#include"lasaLog.h"
#include"panelsiganaldisplaydialog.h"
#include"xmodule.h"
#include"PanelView.h"
#include"appinputdialog.h"
#include"globalconstants.h"
#include"controlgroupbox.h"
#include"SelectVariableDialog.h"
#include"SysVar.h"
#include<QDebug>
#include<QMouseEvent>
#include<QMenu>
#include<QGraphicsScene>
#include<QScreen>
#include<QApplication>
#include<QDesktopWidget>
#include<QtMath>
#include<QRegularExpression>
#include"PanelWindow.h"
#include<QDir>
#include<QSettings>
#include<QMessageBox>
#include "someipmanager.h"
#include "etharxmlserviceinfo.h"
#include "someiphelp.h"
#include "autosararxmlhandle.h"
#include<QTime>

bool PanelWidgetBase::m_isExport;
QString PanelWidgetBase::m_proPath;

QList<PanelWidgetBase*> PanelWidgetBase::m_allPanelWidget;
PanelWidgetBase::PanelWidgetBase( QWidget *parent)
    :QFrame(parent)
{
    this->p_BelongPanelView = dynamic_cast<PanelView*>(parent);
    setMouseTracking(true);
    setContextMenuPolicy(Qt::DefaultContextMenu);
    resize(size());//手动启动resizeEvent

    m_textFont.setFamily("等线");
    m_textFont.setPointSize(12);
    setTextFont(m_textFont);
    QTimer::singleShot(5,this,[&](){
        setFrameWidth(m_leaveBorderWidth);
        setTextColor(m_textColor);
    });
    m_allPanelWidget.append(this);
}

PanelWidgetBase::~PanelWidgetBase()
{
    if( component::Display==m_type&&nullptr!=m_sysVar)
    {
        m_sysVar->m_displayComponentList.removeOne(this);
    }
    m_allPanelWidget.removeOne(this);
}

QString PanelWidgetBase::getSignalGroupName()
{
    if(!m_groupBox.isEmpty())
        return m_groupBox.keys().first();
    else
        return "";
}

QString PanelWidgetBase::getSignalGroupVname()
{
    if(!m_groupBox.isEmpty())
    {
        return m_groupBox.constBegin().value().first().m_vname;
    }
    else
    {
        return "";
    }
}

void PanelWidgetBase::setModuleType(ItemType type,SelectType sigType,component comType)
{
    m_ItemType=type;
    selectSignalType=sigType;
    m_type = comType;
}

void PanelWidgetBase::enterEvent(QEvent *event)
{
    setFrameWidth(m_enterBorderWidth);
    if(!m_isFilterInstalled)
    {
        customInstallFilter(true);
        m_isFilterInstalled=true;
    }
    return QFrame::enterEvent(event);
}

void PanelWidgetBase::leaveEvent(QEvent *event)
{
    setFrameWidth(m_leaveBorderWidth);
    if(m_isFilterInstalled)
    {
        customInstallFilter(false);
        m_isFilterInstalled=false;
    }
    clearFocus();
    return QFrame::leaveEvent(event);
}

void PanelWidgetBase::resizeEvent(QResizeEvent *event)
{
    int width = this->width();
    int height = this->height();
    rectRightBottom = QRectF(width - pointSize, height - pointSize, pointSize, pointSize);
    rectRight = QRectF(width - pointSize, 0, pointSize, height-pointSize);
    rectBottom = QRectF(0, height - pointSize, width-pointSize, pointSize);
    return QFrame::resizeEvent(event);
}

void PanelWidgetBase::contextMenuEvent(QContextMenuEvent *event)
{
    Q_UNUSED(event);
    if(m_isUserMode)
        return;
    m_contextMenuPos=event->pos();
    QMenu menu;
    menu.addAction(QIcon(":/resource/images/monitorpage/setting.png"),tr("Configure"),[&]()
    {
        if(m_editor==nullptr)
        {
            m_editor=new PanelPropertyEditorDialog(this);
            m_editor->setWindowIcon(QIcon(":/resource/mainwindow/bs_setting.png"));
            connect(m_editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            connect(m_editor, &PanelPropertyEditorDialog::refresh,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::refreshEdit); //快捷刷新属性编辑框（jyq）
            connect(m_editor, &PanelPropertyEditorDialog::colorChanged,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::colorChanged); //快捷刷新属性编辑框（jyq）
        }

        addPropToEditor(m_editor);
        resizeEditor(m_editor);
        m_editor->show();
        m_editor->activateWindow();
    });
    if(this->getItemType() == ItemType::ControlGroupBox)
    {
        menu.addAction(QIcon(":/resource/images/panelIcon/breakup.svg"),tr("Break up the GroupBox"),[&]()
        {
            ButtonNames btnNames;
            btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
            auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will Break up the groupbox. Please operate with caution."),btnNames);
            if(ret == ButtonValue::Yes){
                auto groupbox = qobject_cast<ControlGroupBox*>(this);
                if (groupbox)
                {
                    groupbox->removeAllModule();
                    emit sigRemoveItem(this);
                    this->deleteLater();
                }
            }
        });
        auto verticalAction = menu.addAction(QIcon(":/resource/images/panelIcon/svg_horizontal.svg"),tr("Add Vertical Layout"),[&]()
        {
            setGroupboxLayoutType(1);
        });
        verticalAction->setCheckable(true);
        verticalAction->setChecked(getGroupboxLayoutType() == 1);
        auto horizonlayoutAction = menu.addAction(QIcon(":/resource/images/panelIcon/svg_vertical.svg"),tr("Add Horizontal Layout"),[&]()
        {
            setGroupboxLayoutType(2);
        });
        horizonlayoutAction->setCheckable(true);
        horizonlayoutAction->setChecked(getGroupboxLayoutType() == 2);
    }
    else
    {
        menu.addAction(QIcon(":/resource/images/mainwindow/deletewindow.png"),tr("Delete"),[&]()
        {
            ButtonNames btnNames;
            btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
            auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete the selected module. Please operate with caution."),btnNames);
            if(ret == ButtonValue::Yes){
                if(this->getItemType() == ItemType::ControlGroupBox)
                {
                    auto groupbox = qobject_cast<ControlGroupBox*>(this);
                    if (groupbox)
                    {
                        groupbox->removeAllModule();
                        emit sigRemoveItem(this);
                        this->deleteLater();
                    }
                }
                else
                {
                    auto groupbox = qobject_cast<ControlGroupBox*>(this->getBelongingGb());
                    if (groupbox && groupbox->getGroupboxLayoutType() != 0)
                        groupbox->removeModule(this);
                    emit sigRemoveItem(this);
                    this->deleteLater();
                }

            }
        });
    }
    if(this->getItemType() == ItemType::ControlGroupBox)
    {
        QAction *act = menu.addAction(QIcon(":/resource/images/mainwindow/deletewindow.png"),"Delete All");
        connect(act, &QAction::triggered, [=](){
            ButtonNames btnNames;
            btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
            auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete the group box and all the controls it contains. Please operate with caution."),btnNames);
            if(ret == ButtonValue::Yes){
                for(auto& panel : this->m_PanelList)
                {
                    emit sigRemoveItem(dynamic_cast<PanelWidgetBase*>(panel));
                    panel->deleteLater();
                }
                emit sigRemoveItem(this);
                this->deleteLater();
            }
        });
    }
    /// @date: 2024.07.25 change by mahg
    /// @brief:mahg添加多个组件重叠时选择组件
    // PanelView* view=qobject_cast<PanelView*>(parent());
    QPoint globalPoint = QCursor::pos();
    auto list=this->p_BelongPanelView->getModuleUnderCursor(globalPoint);
    if(!list.isEmpty())
        menu.addSeparator();
    int maxZValue{m_zValue};
    int minZValue{0};
    for(auto &moduleItem:this->p_BelongPanelView->getAllModule())
    {
        auto panelModule = qobject_cast<ControlGroupBox*>(moduleItem->getBelongingGb());
        if (panelModule)
        {
            continue;
        }
        auto curItemZValue{moduleItem->zValue()};
        if(curItemZValue>maxZValue)
        {
            maxZValue=curItemZValue;
        }
        if(curItemZValue<minZValue)
        {
            minZValue=curItemZValue;
        }
    }

    for(auto& item:list)
    {
        auto panelModule = qobject_cast<ControlGroupBox*>(item->getBelongingGb());
        if (panelModule)
        {
            continue;
        }
        if(item->zValue()>maxZValue)
        {
            maxZValue=item->zValue();
        }
        QString actionText=tr("Put %1 To Front").arg(item->getText());
        menu.addAction(QIcon(":/resource/images/panelIcon/Put_up_24.svg"),actionText,[=]()
        {
            item->raise();
            item->setZValue(maxZValue+1);
        });

    }

    for(auto& item:list)
    {
        auto panelModule = qobject_cast<ControlGroupBox*>(item->getBelongingGb());
        if (panelModule)
        {
            continue;
        }
        if(item->zValue()<maxZValue)
        {
            maxZValue=item->zValue();
        }
        QString actionText=tr("Put %1 To Back").arg(item->getText());
        menu.addAction(QIcon(":/resource/images/panelIcon/Put_down_24.svg"),actionText,[=]()
        {
            item->lower();
            item->setZValue(minZValue-1);
        });
    }
    //=========================
    QAction* act = new QAction(QIcon(":/resource/images/panelIcon/copy.svg"),"Copy");
    menu.addAction(act);
    connect(act, &QAction::triggered, [=](){
        p_BelongPanelView->addCopyControls(this);
    });
    menu.addAction(QIcon(":/resource/images/panelIcon/add_to_component.svg"),tr("Add to My Components List"),[&]()
    {
        QString name;
        bool isTheNameExist{false};
        do{
            isTheNameExist=false;
            bool ok{false};
            name = AppInputDialog::getText(this,
                                           tr("Custom Component Name"),
                                           tr("Please enter a name of the component."),
                                           tr("Component%1").arg(PanelWindow::sm_componentNameList.length()),
                                           &ok);
            if(!ok)
            {
                return;
            }

            if(PanelWindow::sm_componentNameList.contains(name))
            {
                isTheNameExist=true;
                QMessageBox::information(this,tr("Information"),tr("There are already a same name exists."));
                break;
            }
            else
            {
                saveCustomComponentPara(name, "");
                emit sigReloadCustomComponent();
            }
        }while (isTheNameExist);

    });
    menu.exec(globalPoint);
}

void PanelWidgetBase::hideEvent(QHideEvent *event)
{
    if(m_editor!=nullptr)
    {
        m_editor->close();
    }
    return QFrame::hideEvent(event);
}

bool PanelWidgetBase::event(QEvent *event)
{
    if(event->type()==QEvent::WindowActivate)
    {
        if(m_editor!=nullptr)
        {
            if(!m_editor->isActiveWindow())
            {
                m_editor->activateWindow();
            }
        }
    }
    return QFrame::event(event);
}

void PanelWidgetBase::addControlToGroupBox(const QList<QFrame*>& list)
{
    this->m_PanelList = list;
}

void PanelWidgetBase::copyControl(PanelWidgetBase *control)
{
    this->setWidth(control->getWidth());
    this->setHeight(control->getHeight());
    //    this->setModuleName(control->getModuleName());
    this->setEnterBorderWidth(control->m_enterBorderWidth);
    this->setLeaveBorderWidth(control->m_leaveBorderWidth);
}

void PanelWidgetBase::extendPanelList(PanelWidgetBase *panel)
{
    if(this->m_PanelList.contains(panel))
    {
        return;
    }
    this->m_PanelList.append(panel);
    this->m_PanelLoc.append(panel->pos() - this->pos());
}

void PanelWidgetBase::deletePanelList(PanelWidgetBase *panel)
{
    for(int i = 0; i < m_PanelList.size(); i++)
    {
        if(m_PanelList[i] == panel)
        {
            m_PanelList.removeAt(i);
            m_PanelLoc.removeAt(i);
            return;
        }
    }
}

void PanelWidgetBase::getAllOverlappingControls(QList<PanelWidgetBase *>& overlappingControls)
{
    QPoint globalPoint = QCursor::pos();
    overlappingControls = this->p_BelongPanelView->getModuleUnderCursor(globalPoint);
}

//void PanelWidgetBase::moveEvent(QMoveEvent *event)
//{
//    if(this->getItemType() == ItemType::ControlGroupBox)
//    {
//        if(m_PanelList.size() != 0)
//        {
//            for(int i = 0; i < m_PanelList.size(); i++)
//            {
//                m_PanelList[i]->move(m_PanelList[i]->pos() + (event->pos()-event->oldPos()));
//            }
//        }
//    }
//    QFrame::moveEvent(event);
//}

PanelWidgetBase *PanelWidgetBase::getBelongingGb()
{
    //    PanelWidgetBase* tmpPanelWidgetBase = this->p_BelongingGb;
    //    this->p_BelongingGb = nullptr;
    //    return tmpPanelWidgetBase;
    return this->p_BelongingGb;
}

void PanelWidgetBase::setBelongingGb(PanelWidgetBase *belongingGb)
{
    this->p_BelongingGb = belongingGb;
}

void PanelWidgetBase::setModuleName(const QString &moduleName)
{
    setObjectName(moduleName);
    m_moduleName=moduleName;
}

void PanelWidgetBase::setText(const QString &text)
{
    m_text=text;
}

void PanelWidgetBase::setBackgroundColor(const QColor &backgroundColor)
{
    m_backgroundColor=backgroundColor;
    setFrameWidth(m_leaveBorderWidth);
}

void PanelWidgetBase::setTextFont(const QFont &font)
{
    m_textFont=font;
}

void PanelWidgetBase::setRunningMode(bool mode)
{
    m_isRunningMode=mode;
}

void PanelWidgetBase::setUserMode(bool mode)
{
    m_isUserMode=mode;
}

void PanelWidgetBase::setEnterBorderWidth(int enterBorderWidth)
{
    m_enterBorderWidth = enterBorderWidth;
    setFrameWidth(enterBorderWidth);
}

void PanelWidgetBase::setLeaveBorderWidth(int leaveBorderWidth)
{
    m_leaveBorderWidth = leaveBorderWidth;
    setFrameWidth(leaveBorderWidth);
}


bool PanelWidgetBase::operator==(const PanelWidgetBase &item)
{
    return this->m_moduleName==item.m_moduleName;
}

void PanelWidgetBase::loadCfg(const PAttriArray &attri)
{
    //基本参数
    move(attri->getAttriValue("positionX").toInt(),attri->getAttriValue("positionY").toInt());
    setWidth(attri->getAttriValue("width").toInt());
    setHeight(attri->getAttriValue("height").toInt());
    setModuleName(attri->getName());
    m_textColor.setRgba(attri->getAttriValue("textColor").toInt());
    setTextColor(m_textColor);
    if(attri->getAttriMap().contains("backgroundColor"))
    {
        m_backgroundColor.setRgba(attri->getAttriValue("backgroundColor").toUInt());
        setBackgroundColor(m_backgroundColor);
    }

    if(attri->getAttriMap().contains("textFontPointSize"))
    {
        m_textFont.setPointSize(attri->getAttriValue("textFontPointSize").toInt());
        m_textFont.setBold(attri->getAttriValue("textFontBold").toBool());
        m_textFont.setFamily(attri->getAttriValue("textFontFamily").toString());
    }
    setTextFont(m_textFont);
    setModuleType(ItemType(attri->getAttriValue("itemType").toInt()),SelectType(attri->getAttriValue("signalType").toInt()),
                  component(attri->getAttriValue("comType").toInt()));

    if(m_ItemType != ItemType::GroupBox)
    {
        //信号参数
        if(attri->getAttriMap().contains("sysVarName"))
        {
            auto sysVarName{attri->getAttriValue("sysVarName").toString()};
            QTimer::singleShot(100,[&,sysVarName]()
            {
                for(auto &var:AppSingleton<BsCore>::instance().m_sysVarList)
                {
                    if(var.m_name==sysVarName)
                    {
                        m_sig.reset();
                        //m_symbolType=1;
                        m_sysVar=&var;
                        if(component::Display==m_type||ItemType::RadioButton==m_ItemType)
                        {
                            m_sysVar->m_displayComponentList.append(this);
                        }
                        updateAppearanceBySysVar();
                        break;
                    }
                }
            });
        }
        else if(attri->getAttriMap().contains("bindItemInfo"))
        {
            auto itemInfo{attri->getAttriValue("bindItemInfo").toString()};
            auto fileName{attri->getAttriValue("fileName").toString()};
            auto instanceName=itemInfo.split('.').at(0);
            auto fieldName=itemInfo.split('.').at(1);
            QString propath=attri->getAttriValue("ProPath").toString();
            if(!QFileInfo(fileName).isFile())
            {
                fileName=QString("%1/%2").arg(QFileInfo(propath).path()).arg(QFileInfo(fileName).fileName());
            }
            auto interfacePtr=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
            if(interfacePtr==nullptr) return;
            auto someIpData{attri->getAttriValue("someipData").toString()};
            CharVector tmpData=hexStringToVector(someIpData);
            FieldValue tmpValue;
            QByteArray byteArrayData{tmpData.data(), (int)tmpData.size()};
            tmpValue.len=tmpData.size();
            tmpValue.value=tmpData.data();
            if(fieldName.contains('['))
            {
                auto leftIndex=fieldName.indexOf('[');
                fieldName=fieldName.left(leftIndex);
            }
            if (tmpData.size())
            {
                SomeIpManager::Instance()->modifyFieldInfoByRawData(fileName, fieldName, byteArrayData);
            }
            auto item=AppSingleton<PanelSiganalDisplayDialog>::instance().getSomeipItem(itemInfo);
            if(item!= nullptr)
            {
                AppSingleton<PanelSiganalDisplayDialog>::instance().fillSomeIpFieldInfo(m_sig,item);
                if(!m_sig.m_fieldName.isEmpty())
                {
                    updateAppearanceBySignal(m_sig);
                }
            }
        }
        else
        {
            signalInfo tmp;
            tmp.reset();
            tmp.m_sigName=attri->getAttriValue("bindSignal").toString();
            tmp.m_vname=attri->getAttriValue("chnName").toString();
            tmp.m_msgId=attri->getAttriValue("signalID").toUInt();
            m_sig.reset();

            AppSingleton<PanelSiganalDisplayDialog>::instance().fillSignalInfo(m_sig,tmp.m_vname,tmp.m_sigName,tmp.m_msgId);
            if(!m_sig.m_sigName.isEmpty())
            {
                updateAppearanceBySignal(m_sig);
            }
            else
            {
                sawarn<<"get signal from db failed.";
            }
        }

    }else
    {
        QString groupName = attri->getAttriValue("groupName").toString();
        QString chnName = attri->getAttriValue("groupChnName").toString();
        quint32 id = attri->getAttriValue("groupID").toUInt();
        m_groupBox.clear();
        AppSingleton<PanelSiganalDisplayDialog>::instance().fillsigGroupInfo(m_groupBox,groupName,chnName,id);
        if(!m_groupBox.isEmpty())
        {
            updateAppearanceBySignal(m_sig);
        }
        else{
            qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "fail dbc load";
        }
    }
    setText(attri->getAttriValue("text").toString());
    setEnterBorderWidth(attri->getAttriValue("enterBorderWidth").toInt());
    setLeaveBorderWidth(attri->getAttriValue("leaveBorderWidth").toInt());
    repaint();
}

void PanelWidgetBase::saveCfg(PAttriArray &attri)
{
    //基本参数
    attri->setAttribute("positionX",pos().x());
    attri->setAttribute("positionY",pos().y());
    attri->setAttribute("width",width());
    attri->setAttribute("height",height());
    attri->setName(m_moduleName);
    attri->setAttribute("text",m_text);
    attri->setAttribute("textColor",m_textColor.rgb());
    attri->setAttribute("backgroundColor",m_backgroundColor.rgba());
    attri->setAttribute("itemType",(int)m_ItemType);
    attri->setAttribute("signalType",(int)selectSignalType);
    attri->setAttribute("comType",(int)m_type);
    if(!m_sig.m_fieldName.isEmpty())
    {
        attri->setAttribute("bindItemInfo", m_sig.m_itemInfo);
        if(m_isExport)
        {
            QString name=QFileInfo(m_sig.m_fileName).fileName();
            attri->setAttribute("fileName",m_proPath+"/"+name);
        }
        else
        {
            attri->setAttribute("fileName", m_sig.m_fileName);
        }
        auto roleinNetwork{SomeIpManager::Instance()->getInstanceRole(m_sig.m_fileName, m_sig.m_instanceName)};
        FieldValue tmpValue;
        CharVector tmpData;
        if (roleinNetwork == Server)
        {
            SomeIpManager::Instance()->readServiceFieldValue(m_sig.m_serviceId, m_sig.m_fieldName.toStdString().data(), &tmpValue);
        }
        tmpData.resize(tmpValue.len);
        memcpy(tmpData.data(), tmpValue.value, tmpData.size());
        QString dataStr = vectorToHexString(tmpData);
        attri->setAttribute("someipData", dataStr);
    }
    else if(!m_sig.m_sigName.isEmpty())
    {
        attri->setAttribute("bindSignal",m_sig.m_sigName);
        attri->setAttribute("chnName",m_sig.m_vname);
        attri->setAttribute("signalID",m_sig.m_msgId);
    }
    //信号参数
    if(nullptr!=m_sysVar)
    {
        attri->setAttribute("sysVarName",m_sysVar->m_name);
    }
    //存储groupbox
    if(!m_groupBox.isEmpty())
    {
        attri->setAttribute("groupName",m_groupBox.keys().first());
        attri->setAttribute("groupChnName",m_groupBox.first().first().m_vname);
        attri->setAttribute("groupID",m_groupBox.first().first().m_msgId);
    }
    attri->setAttribute("enterBorderWidth",m_enterBorderWidth);
    attri->setAttribute("leaveBorderWidth",m_leaveBorderWidth);
    attri->setAttribute("textFontPointSize",m_textFont.pointSize());
    attri->setAttribute("textFontBold",m_textFont.bold());
    attri->setAttribute("textFontFamily",m_textFont.family());
}

void PanelWidgetBase::recvSignalValue(const SigValueInfo &signal,const QString &signalName)
{
    SigValueInfo modifiableSignal = signal;
    if(!signalName.isEmpty())
    {
        m_mediaSignalName=signalName;
    }

    //对python注册函数的判断

    if(isRegisterFuc && SapyfuncName != "")
    {
        BsCore &bscore = AppSingleton<BsCore>::instance();
        BsSignalInfo msg1;
        msg1.m_sigInfo = signal;
        auto res = bscore.container()->callByModuleName(m_sig.m_vname, SapyfuncName,  QVariantList() << QVariant::fromValue(&msg1));
        bool ok;
        double ResValue = res.toDouble(&ok);
        if(ok)
        {
            modifiableSignal.phyValue = ResValue;
        }
    }

    setvalue(modifiableSignal);
}

bool PanelWidgetBase::zValueLessThan(const PanelWidgetBase *left, const PanelWidgetBase *right)
{
    return left->zValue()<right->zValue();
}

void PanelWidgetBase::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    PanelWindow::sm_componentNameList.append(customComponentName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (parentModuleName != "")
    {
        settings.beginGroup(parentModuleName);
    }
    settings.setValue("panelComponentList",PanelWindow::sm_componentNameList);
    settings.beginGroup(customComponentName);
    settings.setValue("width",this->width());
    settings.setValue("height",height());
    settings.setValue("text",m_text);
    settings.setValue("textColor",m_textColor.rgb());
    settings.setValue("backgroundColor",m_backgroundColor.rgba());
    settings.setValue("itemType",(int)m_ItemType);
    settings.setValue("enterBorderWidth",m_enterBorderWidth);
    settings.setValue("leaveBorderWidth",m_leaveBorderWidth);
    settings.setValue("textFontPointSize",m_textFont.pointSize());
    settings.setValue("textFontBold",m_textFont.bold());
    settings.setValue("textFontFamily",m_textFont.family());
    settings.endGroup();
    if (parentModuleName != "")
    {
        settings.endGroup();
    }
}

void PanelWidgetBase::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    setWidth(settings.value("width").toInt());
    setHeight(settings.value("height").toInt());
    m_textColor.setRgb(settings.value("textColor").toInt());
    setTextColor(m_textColor);
    m_backgroundColor.setRgba(settings.value("backgroundColor").toInt());
    setBackgroundColor(m_backgroundColor);
    m_textFont.setPointSize(settings.value("textFontPointSize").toInt());
    m_textFont.setBold(settings.value("textFontBold").toBool());
    m_textFont.setFamily(settings.value("textFontFamily").toString());
    setTextFont(m_textFont);
    setText(settings.value("text").toString());
    setEnterBorderWidth(settings.value("enterBorderWidth").toInt());
    setLeaveBorderWidth(settings.value("leaveBorderWidth").toInt());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    repaint();
}

void PanelWidgetBase::destroyPanelWidget()
{
    emit sigRemoveItem(this);
    this->deleteLater();
}

void PanelWidgetBase::setPanelToolTips(const QString &tips)
{
    this->setToolTip(tips);
}

void PanelWidgetBase::setProjectSaveStatus(bool isExport, const QString &path)
{
    m_isExport=isExport;
    m_proPath=path;
}

void PanelWidgetBase::openPanelSiganelSelect()
{
    DbDisplayDialog::ChannelFlag flag{DbDisplayDialog::kCanFlag};
    flag = DbDisplayDialog::kAllFlag;
    auto &selectSymbolDialog{AppSingleton<PanelSiganalDisplayDialog>::instance()};

    switch (selectSignalType)
    {
    case selectContinuous:
    case selectDiscrete:
    case selectString:
    case selectContinuousAndDiscrete:
    case selectAll:
    {
        auto [ret,sig] = selectSymbolDialog.getAllSignalInfo(selectSignalType,flag);
                if(!ret)
                return;
                if(m_ItemType== ItemType::MediaPlayer)
        {
            return;
        }
        if(!sig.m_sigName.isEmpty())//选择了信号
        {
            if(!m_sig.m_sigName.isEmpty() && m_type == component::SendData)
            {
                emit deleSigHasBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);//移除已经绑定的信号
            }
            if(!m_sig.m_itemInfo.isEmpty() && m_type == component::SendData)
            {
                emit someIpdeleSigHasBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
            }
            if(m_sysVar!=nullptr)
            {
                if(component::Display==m_type)
                {
                    m_sysVar->m_displayComponentList.removeAll(this);
                }
                m_sysVar=nullptr;
            }
            m_sig=sig;
            setText(m_sig.m_sigName);
            updateAppearanceBySignal(m_sig);
            addPropToEditor(m_editor);
            resizeEditor(m_editor);
            m_editor->activateWindow();
        }
        else if(!sig.m_sysVarName.isEmpty())//选择了系统变量
        {
            if(!m_sig.m_sigName.isEmpty() && m_type == component::SendData)
            {
                m_sig.m_sigName.clear();
                emit deleSigHasBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);//移除已经绑定的信号
            }
            if(!m_sig.m_itemInfo.isEmpty())
            {
                emit someIpdeleSigHasBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
                m_sig.m_fieldName.clear();
            }
            if(!m_sig.m_sigName.isEmpty())
            {
                m_sig.reset();
            }
            if(m_sysVar!=nullptr)
            {
                if(component::Display==m_type||ItemType::RadioButton==m_ItemType)
                {
                    m_sysVar->m_displayComponentList.removeAll(this);
                }
                m_sysVar=nullptr;
            }
            getSysVarByName(sig.m_sysVarName,m_sysVar);
            if(nullptr==m_sysVar)
            {
                return;
            }
            if(component::Display==m_type||ItemType::RadioButton==m_ItemType)
            {
                m_sysVar->m_displayComponentList.append(this);
            }
            updateAppearanceBySysVar();
            addPropToEditor(m_editor);
            resizeEditor(m_editor);
            m_editor->activateWindow();
        }
        else if(!sig.m_itemInfo.isEmpty()) //选择了someip
        {
            if(!m_sig.m_sigName.isEmpty() && m_type == component::SendData)
            {
                emit deleSigHasBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);//移除已经绑定的信号
            }
            if(!m_sig.m_itemInfo.isEmpty())
            {
                emit someIpdeleSigHasBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
            }
            if(m_sysVar!=nullptr)
            {
                if(component::Display==m_type)
                {
                    m_sysVar->m_displayComponentList.removeAll(this);
                }
                m_sysVar=nullptr;
            }

            m_sig=sig;
            setText(m_sig.m_itemInfo);
            setPanelToolTips(m_sig.m_itemInfo);
            updateAppearanceBySignal(m_sig);
            addPropToEditor(m_editor);
            resizeEditor(m_editor);
            m_editor->activateWindow();
        }
    }
    break;

    case selectSignalGroup:
    {
        if(!m_groupBox.isEmpty())
        {
            emit deleSigHasBand(m_groupBox.constBegin().value().first().m_vname,m_groupBox.constBegin().value().first().m_msgId,m_groupBox.keys().first());
        }
        auto [ret,group] = AppSingleton<PanelSiganalDisplayDialog>::instance().getSignalGroupInfo(flag);
                if(!ret)
                return;
                m_groupBox.swap(group);
                if(!m_groupBox.isEmpty())
        {
            setText(m_groupBox.keys().first());
            addPropToEditor((PanelPropertyEditorDialog *)sender());
        }
    }
    break;
    default:
        break;
    }
}

void PanelWidgetBase:: setFrameWidth(int width)
{
    if(m_isUserMode)
    {
        width=m_leaveBorderWidth;
    }
    setStyleSheet(QString("#")+m_moduleName+tr("{border:%1px ").arg(width)+tr(" solid ")+color2rgb(DYColor,"rgb")+";background-color:"+color2rgb(m_backgroundColor,"rgba")+";}");
}

void PanelWidgetBase::resizeEditor(PanelPropertyEditorDialog *editor)
{
    if(editor->getTableRowCount()<20)
    {
        editor->resize(300,editor->getTableRowCount()*26+100);
    }
    else
    {
        editor->resize(300,20*26+100);
    }
    QPoint editorPos{mapToGlobal(QPoint(width(),height()))};
    editorPos.ry()=editorPos.y()-editor->height();
    if(editorPos.y()<0)
    {
        editorPos.setY(0);
    }
    int curScreenWidth{0};
    auto curScreen{QApplication::screenAt(QCursor::pos())};
    auto screenList{QApplication::screens()};
    for(auto const &screenItem:screenList)
    {
        curScreenWidth+=screenItem->availableSize().width();
        if(screenItem==curScreen)
        {
            break;
        }
    }
    if((editorPos.x()+editor->width())>curScreenWidth)
    {
        editorPos.setX(editorPos.x()-editor->width()-width());
    }

    editor->move(editorPos);
}

void PanelWidgetBase::getSysVarByName(const QString &sysVarName, SysVar *&targetSysVar)
{
    auto &sysVarList{AppSingleton<BsCore>::instance().m_sysVarList};
    for(auto &sysVar: sysVarList)
    {
        if(sysVar.m_name==sysVarName)
        {
            targetSysVar=&sysVar;
            return;
        }
    }
    targetSysVar=nullptr;
}

void PanelWidgetBase::sendSomeIpValue(double phyvalue)
{
    if (!m_sig.m_cpp)
        return;
    m_sig.m_cpp->setPhyValueNum(phyvalue);
    PanelNeedPara para;
    para.sigName = m_sig.m_itemInfo;
    para.chnName = m_sig.m_vname;
    para.msgId = m_sig.m_msgId;
    para.someipRawvalue = m_sig.m_cpp->getRawValue();
    para.pPanelControl = this;
    QVariant invalue=QVariant::fromValue(&para);
    emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl, invalue);
    auto roleinNetwork{SomeIpManager::Instance()->getInstanceRole(m_sig.m_fileName, m_sig.m_instanceName)};
    if (roleinNetwork == Server) emit SomeIpManager::Instance()->sigUpDateFieldData(m_sig.m_serviceId, 0, m_sig.m_fieldName,0);
    emit sigSomeIpValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_fieldName, m_sig.m_instanceName);
}

double PanelWidgetBase::calculatePhysicalValueFromRawvalue(const unsigned long long rawvalue)
{
    double phyvalue{(double)rawvalue};
    if (!m_sig.m_sigName.isEmpty())
    {
        if(m_sig.m_vname.contains("CAN"))
        {
            auto isloadArxml{AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,m_sig.m_vname))};
            if (isloadArxml)
            {
                auto handle{AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(m_sig.m_vname)};
                if (!handle) return phyvalue;
                auto signal{handle->getCanSignalByName(m_sig.m_sigName.toUtf8().data())};
                if (!signal) return phyvalue;
                phyvalue = signal->convertRawToPhysical(rawvalue);
            }
            else
            {
                auto network{AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname)};
                if (!network) return phyvalue;
                auto signal{network->findSignalByName(m_sig.m_sigName)};
                if (!signal) return phyvalue;
                phyvalue = signal->rawToPhysicalValue(rawvalue);
            }
        }
        else if(m_sig.m_vname.contains("FlexRay"))
        {
            auto isloadArxml{AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,m_sig.m_vname))};
            if (isloadArxml)
            {
                auto handle{AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(m_sig.m_vname)};
                if (!handle) return phyvalue;
                auto signal{handle->getFlexraySignalByName(m_sig.m_sigName.toUtf8().data())};
                if (!signal) return phyvalue;
                phyvalue = signal->convertRawToPhysical(rawvalue);
            }
            else
            {
                auto network{AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname)};
                if (!network) return phyvalue;
                auto signal{network->findSignalByName(m_sig.m_sigName)};
                if (!signal) return phyvalue;
                phyvalue = signal->rawToPhysicalValue(phyvalue);
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return phyvalue;
        }
    }
    return phyvalue;
}

void PanelWidgetBase::mouseMoveEvent(QMouseEvent *event)
{
    if(!m_isFilterInstalled)
    {
        customInstallFilter(true);
        m_isFilterInstalled=true;
    }
    if(m_isUserMode)//编辑模式
        return;
    QPoint pos = event->pos();
    //计算当前鼠标位置是否在某个区域内,自动更新鼠标形状
    if(rectRight.contains(pos))
    {
        if(cursor()!=Qt::SizeHorCursor)
        {
            setCursor(Qt::SizeHorCursor);
            update();
        }
    }
    else if (rectBottom.contains(pos))
    {
        if(cursor()!=Qt::SizeVerCursor)
        {
            setCursor(Qt::SizeVerCursor);
            update();
        }
    }
    else if (rectRightBottom.contains(pos))
    {
        if(cursor()!=Qt::SizeFDiagCursor)
        {
            setCursor(Qt::SizeFDiagCursor);
        }
    }
    else
    {
        if(cursor()!=Qt::ArrowCursor)
        {
            setCursor(Qt::ArrowCursor);
        }
    }

    if(lastPos==QPoint(0,0)||pos==QPoint(0,0))//偶发异常跳变会引起崩溃，过滤掉
    {
        return;
    }
    int dx = pos.x() - lastPos.x();
    int dy = pos.y() - lastPos.y();

    if (pressedRightBottom)
    {
        int resizeW = rectW + dx;
        int resizeH = rectH + dy;
        this->setGeometry(this->x(), this->y(), resizeW, resizeH);
    }
    else if (pressedRight)
    {
        this->setGeometry(rectX, rectY, rectW + dx, rectH);
    }
    else if (pressedBottom)
    {
        this->setGeometry(rectX, rectY, rectW, rectH + dy);
    }
    else if(m_isMousePress)
    {
        if(this->getItemType() != ItemType::ControlGroupBox)
        {
            if (m_needRemove)
            {
                auto controlbox = qobject_cast<ControlGroupBox *>(this->getBelongingGb());
                if (controlbox)
                {
                    // 先强制重新捕获鼠标（防止removeModule释放捕获）
                    this->grabMouse();
                    // 执行移除操
                    controlbox->removeModule(this);
                    // 确保控件可见
                    this->show();
                }
                m_needRemove = false;
            }
            QList<PanelWidgetBase*> panelList;
            getAllOverlappingControls(panelList);
            bool flag = false;
            for(auto panel : panelList)
            {
                if(panel->getItemType() == ItemType::ControlGroupBox)
                {
                    if(this->getBelongingGb() != nullptr)
                    {
                        this->getBelongingGb()->deletePanelList(this);
                        this->setBelongingGb(nullptr);
                    }
                    QRect mainRect = p_BelongPanelView->getControlWidgetRect(panel);
                    if(mainRect.contains(this->geometry()))
                    {
                        this->setBelongingGb(panel);
                        panel->extendPanelList(this);
                        int minZValue{0};
                        for(auto &moduleItem:panel->m_PanelList)
                        {
                            auto curItemZValue{dynamic_cast<PanelWidgetBase*>(moduleItem)->zValue()};
                            if(curItemZValue<minZValue)
                            {
                                minZValue=curItemZValue;
                            }
                        }
                        panel->setZValue(minZValue - 1);
                        panel->lower();
                        flag = true;
                        break;
                    }
                    //                    panel->setZValue(minZValue - 1);
                    //                    panel->lower();
                    //                    flag = true;
                }
            }
            if(!flag)
            {
                if(this->getBelongingGb() != nullptr)
                {
                    this->getBelongingGb()->deletePanelList(this);
                }
                this->setBelongingGb(nullptr);
            }
        }
        if(this->getItemType() == ItemType::ControlGroupBox)
        {
            if (this->getGroupboxLayoutType() == 0)
            {
                if(m_PanelList.size() != 0)
                {
                    for(int i = 0; i < m_PanelList.size(); i++)
                    {
                        qDebug() << m_PanelLoc[i];
                        m_PanelList[i]->move(m_PanelLoc[i] + mapToParent(pos)-lastPos);
                    }
                }
            }
        }
        move(mapToParent(mapFromGlobal(QCursor::pos()))-lastPos);
        this->show();
        //防止按钮移出父窗口
        if(this->mapToParent(this->rect().topLeft()).x() <= 0){
            if(this->getItemType() == ItemType::ControlGroupBox)
            {
                if (this->getGroupboxLayoutType() == 0)
                {
                    if(m_PanelList.size() != 0)
                    {
                        for(int i = 0; i < m_PanelList.size(); i++)
                        {
                            m_PanelList[i]->move(m_PanelLoc[i] + QPoint(0, this->pos().y()));
                        }
                    }
                }
            }
            this->move(0, this->pos().y());
        }
        if(this->mapToParent(this->rect().bottomRight()).x() >= this->parentWidget()->rect().width()){
            if(this->getItemType() == ItemType::ControlGroupBox)
            {
                if (this->getGroupboxLayoutType() == 0)
                {
                    if(m_PanelList.size() != 0)
                    {
                        for(int i = 0; i < m_PanelList.size(); i++)
                        {
                            m_PanelList[i]->move(m_PanelLoc[i] + QPoint(this->parentWidget()->rect().width() - this->width(), this->pos().y()));
                        }
                    }
                }
            }
            this->move(this->parentWidget()->rect().width() - this->width(), this->pos().y());
        }
        if(this->mapToParent(this->rect().topLeft()).y() <= 0){
            if(this->getItemType() == ItemType::ControlGroupBox)
            {
                if (this->getGroupboxLayoutType() == 0)
                {
                    if(m_PanelList.size() != 0)
                    {
                        for(int i = 0; i < m_PanelList.size(); i++)
                        {
                            m_PanelList[i]->move(m_PanelLoc[i] + QPoint(this->pos().x(), 0));
                        }
                    }
                }
            }
            this->move(this->pos().x(), 0);
        }
        if(this->mapToParent(this->rect().bottomRight()).y() >= this->parentWidget()->rect().height()){
            if(this->getItemType() == ItemType::ControlGroupBox)
            {
                if (this->getGroupboxLayoutType() == 0)
                {
                    if(m_PanelList.size() != 0)
                    {
                        for(int i = 0; i < m_PanelList.size(); i++)
                        {
                            m_PanelList[i]->move(m_PanelLoc[i] + QPoint(this->pos().x(), this->parentWidget()->rect().height() - this->height()));
                        }
                    }
                }
            }
            this->move(this->pos().x(), this->parentWidget()->rect().height() - this->height());
        }
    }
    auto view{dynamic_cast<PanelView*>(this->parentWidget())};
    if(view!=nullptr)
    {
        //对齐在ControlGroupBox内的组件
        if(p_BelongingGb!=nullptr)
        {
            QList<PanelWidgetBase*> childComponentList;
            auto controlBox{dynamic_cast<ControlGroupBox*>(p_BelongingGb)};
            controlBox->getPanelList(childComponentList);

            if(childComponentList.length()>1&&(pressedRightBottom||pressedRight||pressedBottom))
            {
                controlBox->clearAlignmentLine();
                for(auto module:childComponentList)
                {
                    if(module==this)
                    {
                        continue;
                    }
                    auto x{module->pos().x()+module->width()};
                    auto y{module->pos().y()+module->height()};
                    int newX{this->pos().x()+this->width()};
                    int newY{this->pos().y()+this->height()};
                    if(qAbs(x-newX)<5)
                    {
                        newX=x;
                        this->setGeometry(this->x(), this->y(), newX-this->x(), newY-this->y());
                        QList yValueList{module->geometry().topRight().y(),module->geometry().bottomRight().y(),this->geometry().topRight().y(),this->geometry().bottomRight().y()};
                        std::sort(yValueList.begin(),yValueList.end());
                        auto maxY{yValueList.back()};
                        auto minY{yValueList.front()};

                        if(y==newY)
                        {

                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            controlBox->addAlignmentLine(QPoint{x,y-longesHeight-15},QPoint{x,y+15});
                            controlBox->addAlignmentLine(QPoint{x+15,y},QPoint{x-longesWidth-15,y});
                        }
                        else
                        {
                            controlBox->addAlignmentLine(QPoint{x,minY-15},QPoint{x,maxY+15});
                        }
                    }
                    if(qAbs(y-newY)<5)
                    {
                        newY=y;
                        QList xValueList{module->geometry().bottomLeft().x(),module->geometry().bottomRight().x(),this->geometry().bottomLeft().x(),this->geometry().bottomRight().x()};
                        std::sort(xValueList.begin(),xValueList.end());
                        auto maxX{xValueList.back()};
                        auto minX{xValueList.front()};

                        this->setGeometry(this->x(), this->y(), newX-this->x(), newY-this->y());
                        if(x==newX)
                        {
                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            controlBox->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                            controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                        }
                        else
                        {
                            controlBox->addAlignmentLine(QPoint{minX-15,y},QPoint{maxX+15,y});
                        }
                    }

                }
            }
            else if(childComponentList.length()>1&&m_isMousePress)
            {
                controlBox->clearAlignmentLine();
                for(auto module:childComponentList)
                {
                    if(module==this)
                    {
                        continue;
                    }
                    //中间对齐
                    auto x{module->x()+module->width()/2};
                    auto y{module->y()+module->height()/2};
                    auto newX{this->x()+this->width()/2};
                    auto newY{this->y()+this->height()/2};
                    if(qAbs(x-newX)<5)
                    {
                        newX=x;
                        this->move(newX-this->width()/2,newY-this->height()/2);
                        controlBox->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                    }
                    if(qAbs(y-newY)<5)
                    {
                        newY=y;
                        this->move(newX-this->width()/2,newY-this->height()/2);
                        controlBox->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                    }

                    //右对齐
                    x=module->x()+module->width();
                    y=module->y();
                    newX=this->x()+this->width();
                    newY=this->y();
                    if(qAbs(x-newX)<5)
                    {
                        newX=x;
                        this->move(newX-this->width(),newY);
                        if(y>newY)
                        {
                            controlBox->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                        }
                        else if(y<newY)
                        {
                            controlBox->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+this->height()+15});
                        }
                        else if(y==newY)
                        {
                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            controlBox->addAlignmentLine(QPoint{x,y-15},QPoint{x,y+longesHeight+15});
                            controlBox->addAlignmentLine(QPoint{x-longesWidth-15,y},QPoint{x+15,y});
                        }
                    }
                    //右下角对齐
                    x=module->x()+module->width();
                    y=module->y()+module->height();
                    newX=this->x()+this->width();
                    newY=this->y()+this->height();
                    if(qAbs(y-newY)<5)
                    {
                        newY=y;
                        this->move(newX-this->width(),newY-this->height());
                        if(x>newX)
                        {
                            controlBox->addAlignmentLine(QPoint{x+15,y},QPoint{newX-15-this->width(),newY});
                        }
                        else if(x<newX)
                        {
                            controlBox->addAlignmentLine(QPoint{x-15-module->width(),y},QPoint{newX+15,newY});
                        }
                        else if(y==newY)
                        {
                            controlBox->addAlignmentLine(QPoint{x,y-module->height()-15},QPoint{x,y+15});
                            controlBox->addAlignmentLine(QPoint{x+15,y},QPoint{x-module->width()-15,y});
                        }
                    }

                    //左上角对齐
                    x=module->x();
                    y=module->y();
                    newX=this->x();
                    newY=this->y();
                    if(qAbs(x-this->x())<6)
                    {
                        newX=x;
                        this->move(newX,newY);
                        if(y>newY)
                        {
                            controlBox->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                        }
                        else if(y<newY)
                        {
                            controlBox->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+this->height()+15});
                        }
                        else if(y==newY)
                        {
                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            controlBox->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                            controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                        }
                    }
                    if(qAbs(y-this->y())<6)
                    {
                        newY=y;
                        this->move(newX,newY);
                        if(x>newX)
                        {
                            controlBox->addAlignmentLine(QPoint{x+module->width()+15,y},QPoint{newX-15,newY});
                        }
                        else if(x<newX)
                        {
                            controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{newX+this->width()+15,newY});
                        }
                        else if(y==newY)
                        {
                            controlBox->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{x,y-15});
                            controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{x+module->width()+15,y});
                        }
                    }
                }
            }

        }
        else//对齐不在ControlGroupBox内的组件
        {
            auto allModules{view->getAllModule()};
            if(allModules.length()>1&&(pressedRightBottom||pressedRight||pressedBottom))//拉伸
            {
                view->clearAlignmentLine();
                for(auto module:allModules)
                {
                    if(module->getBelongingGb()!=nullptr||module==this)
                    {
                        continue;
                    }
                    auto x{module->pos().x()+module->width()};
                    auto y{module->pos().y()+module->height()};
                    int newX{this->pos().x()+this->width()};
                    int newY{this->pos().y()+this->height()};
                    if(qAbs(x-newX)<5)
                    {
                        newX=x;
                        this->setGeometry(this->x(), this->y(), newX-this->x(), this->height());
                        QList yValueList{module->geometry().topRight().y(),module->geometry().bottomRight().y(),this->geometry().topRight().y(),this->geometry().bottomRight().y()};
                        std::sort(yValueList.begin(),yValueList.end());
                        auto maxY{yValueList.back()};
                        auto minY{yValueList.front()};

                        if(y==newY)
                        {

                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            view->addAlignmentLine(QPoint{x,y-longesHeight-15},QPoint{x,y+15});
                            view->addAlignmentLine(QPoint{x+15,y},QPoint{x-longesWidth-15,y});
                        }
                        else
                        {
                            view->addAlignmentLine(QPoint{x,minY-15},QPoint{x,maxY+15});
                        }
                    }
                    if(qAbs(y-newY)<5)
                    {
                        newY=y;
                        QList xValueList{module->geometry().bottomLeft().x(),module->geometry().bottomRight().x(),this->geometry().bottomLeft().x(),this->geometry().bottomRight().x()};
                        std::sort(xValueList.begin(),xValueList.end());
                        auto maxX{xValueList.back()};
                        auto minX{xValueList.front()};

                        this->setGeometry(this->x(), this->y(), this->width(), newY-this->y());
                        if(x==newX)
                        {
                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            view->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                            view->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                        }
                        else
                        {
                            view->addAlignmentLine(QPoint{minX-15,y},QPoint{maxX+15,y});
                        }
                    }

                }
            }
            else if(allModules.length()>1&&m_isMousePress)//移动
            {
                view->clearAlignmentLine();
                for(auto module:allModules)
                {
                    if(module->getBelongingGb()!=nullptr||module==this)
                    {
                        continue;
                    }
                    //中间对齐
                    auto x{module->x()+module->width()/2};
                    auto y{module->y()+module->height()/2};
                    auto newX{this->x()+this->width()/2};
                    auto newY{this->y()+this->height()/2};
                    if(qAbs(x-newX)<5)
                    {
                        newX=x;
                        this->move(newX-this->width()/2,newY-this->height()/2);
                        view->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                    }
                    if(qAbs(y-newY)<5)
                    {
                        newY=y;
                        this->move(newX-this->width()/2,newY-this->height()/2);
                        view->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                    }

                    //右对齐
                    x=module->x()+module->width();
                    y=module->y();
                    newX=this->x()+this->width();
                    newY=this->y();
                    if(qAbs(x-newX)<5)
                    {
                        newX=x;
                        this->move(newX-this->width(),newY);
                        if(y>newY)
                        {
                            view->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                        }
                        else if(y<newY)
                        {
                            view->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+this->height()+15});
                        }
                        else if(y==newY)
                        {
                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            view->addAlignmentLine(QPoint{x,y-15},QPoint{x,y+longesHeight+15});
                            view->addAlignmentLine(QPoint{x-longesWidth-15,y},QPoint{x+15,y});
                        }
                    }
                    //右下角对齐
                    x=module->x()+module->width();
                    y=module->y()+module->height();
                    newX=this->x()+this->width();
                    newY=this->y()+this->height();
                    if(qAbs(y-newY)<5)
                    {
                        newY=y;
                        this->move(newX-this->width(),newY-this->height());
                        if(x>newX)
                        {
                            view->addAlignmentLine(QPoint{x+15,y},QPoint{newX-15-this->width(),newY});
                        }
                        else if(x<newX)
                        {
                            view->addAlignmentLine(QPoint{x-15-module->width(),y},QPoint{newX+15,newY});
                        }
                        else if(y==newY)
                        {
                            view->addAlignmentLine(QPoint{x,y-module->height()-15},QPoint{x,y+15});
                            view->addAlignmentLine(QPoint{x+15,y},QPoint{x-module->width()-15,y});
                        }
                    }

                    //左上角对齐
                    x=module->x();
                    y=module->y();
                    newX=this->x();
                    newY=this->y();
                    if(qAbs(x-this->x())<6)
                    {
                        newX=x;
                        this->move(newX,newY);
                        if(y>newY)
                        {
                            view->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                        }
                        else if(y<newY)
                        {
                            view->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+this->height()+15});
                        }
                        else if(y==newY)
                        {
                            int longesWidth=module->width()>this->width()?module->width():this->width();
                            int longesHeight=module->height()>this->height()?module->height():this->height();
                            view->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                            view->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                        }
                    }
                    if(qAbs(y-this->y())<6)
                    {
                        newY=y;
                        this->move(newX,newY);
                        if(x>newX)
                        {
                            view->addAlignmentLine(QPoint{x+module->width()+15,y},QPoint{newX-15,newY});
                        }
                        else if(x<newX)
                        {
                            view->addAlignmentLine(QPoint{x-15,y},QPoint{newX+this->width()+15,newY});
                        }
                        else if(y==newY)
                        {
                            view->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{x,y-15});
                            view->addAlignmentLine(QPoint{x-15,y},QPoint{x+module->width()+15,y});
                        }
                    }
                }
            }

        }
    }
    parentWidget()->repaint();
    event->accept();
    QFrame::mouseMoveEvent(event);
}

void PanelWidgetBase::mousePressEvent(QMouseEvent *event)
{

    if(m_isUserMode)
        return;
//    raise();//被点击的部件在在上层
    if (event->button() == Qt::LeftButton)
    {
        p_BelongPanelView->setLastClickControl(this);
        //记住当前控件坐标和宽高以及鼠标按下的坐标
        rectX = this->x();
        rectY = this->y();
        rectW = this->width();
        rectH = this->height();
        lastPos = event->pos();
        //判断按下的手柄的区域位置

        if(rectRightBottom.contains(lastPos))
        {
            pressedRightBottom = true;
        }
        else if (rectRight.contains(lastPos))
        {
            pressedRight = true;
        }
        else if (rectBottom.contains(lastPos))
        {
            pressedBottom = true;
        }
        else
        {
            m_isMousePress = true;
            if(this->getItemType() == ItemType::ControlGroupBox)
            {
                if (this->getGroupboxLayoutType() == 0) // 当GroupBox内没有布局时，Press事件获取坐标，move时间根据获取的坐标差值对子部件进行移动
                {
                    m_PanelLoc.clear();
                    for(auto panel:this->m_PanelList)
                    {
                        m_PanelLoc.append(mapToGlobal(panel->pos()) - mapToGlobal(this->pos()));
                    }
                }
            }
            else
            {
                auto groupbox = qobject_cast<ControlGroupBox*>(getBelongingGb());
                if (groupbox)
                {
                    if (groupbox->getGroupboxLayoutType() == 0)
                        return;
                    m_needRemove = true;
                }
            }
        }
    }

//    return QFrame::mousePressEvent(event);//不能写
}

void PanelWidgetBase::mouseReleaseEvent(QMouseEvent *event)
{
    if(m_isUserMode)
        return;
    if (event->button() == Qt::LeftButton)
    {
        m_needRemove = false;
        this->releaseMouse();
        m_isMousePress = false;
        pressedRightBottom = false;
        pressedBottom = false;
        pressedRight = false;
        if(this->getItemType() == ItemType::ControlGroupBox)
        {
            if (this->getGroupboxLayoutType() == 0)
            {
                m_PanelLoc.clear();
                m_PanelList.clear();
                p_BelongPanelView->getFollowersInsideGroupBox(this);
                if(this->m_PanelList.size() == 0)
                {
                    return;
                }
                for(auto panel:this->m_PanelList)
                {
                    m_PanelLoc.append(mapToGlobal(panel->pos()) - mapToGlobal(this->pos()));
                }
                int minZValue{0};
                for(auto &moduleItem:this->m_PanelList)
                {
                    auto curItemZValue{dynamic_cast<PanelWidgetBase*>(moduleItem)->zValue()};
                    if(curItemZValue<minZValue)
                    {
                        minZValue=curItemZValue;
                    }
                }
                this->setZValue(minZValue - 1);
                this->lower();
            }
            else
            {
                p_BelongPanelView->getFollowersInsideGroupBox(this);
                auto controlBox = qobject_cast<ControlGroupBox*>(this);
                for(auto panel:this->m_PanelList)
                {
                    auto widgetbase = qobject_cast<PanelWidgetBase*>(panel);
                    if (widgetbase && widgetbase->getItemType() != ItemType::ControlGroupBox)
                    {
                        controlBox->addModule(panel->mapToGlobal(QPoint(0, 0)), qobject_cast<PanelWidgetBase*>(panel));
                    }
                }
            }
        }
        else
        {
            QList<PanelWidgetBase *> overlappingControls;
            getAllOverlappingControls(overlappingControls);
            for (auto control: overlappingControls)
            {
                if (control != this && control->getItemType() == ItemType::ControlGroupBox)
                {
                    auto groupbox = qobject_cast<ControlGroupBox*>(control);
                    if (groupbox)
                    {
                        groupbox->addModule(this->mapToGlobal(QPoint(0, 0)), this);
                    }
                }
            }
        }
    }
    auto view{dynamic_cast<PanelView*>(this->parentWidget())};
    if (view)
    {
        view->clearAlignmentLine();
    }

    if(p_BelongingGb!=nullptr)
    {
        auto controlBox{dynamic_cast<ControlGroupBox*>(p_BelongingGb)};
        controlBox->clearAlignmentLine();
    }
    QFrame::mouseReleaseEvent(event);
}

void PanelWidgetBase::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    editor->setWindowTitle(m_text);
    editor->clearContent();
    //basic
    editor->insertSplitLine(tr("Basic Settings"));
    editor->editStr("ModuleName",tr("Module Name"),m_moduleName,true);
    editor->editInt("Width",tr("Width"),width(),10,20,p_BelongPanelView->width() - this->pos().x());
    editor->editInt("Height",tr("Height"),height(),10,20,p_BelongPanelView->height() - this->pos().y());
    editor->editInt("LeaveBorderWidth",tr("Default Border Width"),m_leaveBorderWidth,1,0,10);
    editor->editInt("EnterBorderWidth",tr("Hover Border Width"),m_enterBorderWidth,1,0,10);
    editor->editColor("BackgroundColor",tr("Background Color"),m_backgroundColor);
    editor->editStr("Text",tr("Text"),m_text);
    editor->editColor("TextColor",tr("Text Color"),m_textColor);
    editor->editFont("TextFont",tr("Text Font"),m_textFont);

    if(selectSignalType == SelectType::selectInvalid)
        return;
    //signal
    if(selectSignalType != SelectType::selectSignalGroup)
    {

        if(m_ItemType!= ItemType::TextEditor
                &&m_ItemType!= ItemType::Picture
                &&m_ItemType!= ItemType::MediaPlayer
                &&m_ItemType!= ItemType::Clock
                &&m_ItemType!= ItemType::ControlGroupBox)
        {
            editor->insertSplitLine(tr("Symbol Setting"));
            if(nullptr!=m_sysVar)
            {
                editor->editStrByChoose("Symbol",tr("Symbol"),m_sysVar->m_name,true,false);
            }
            else if(!m_sig.m_sigName.isEmpty())
            {
                editor->editStrByChoose("Symbol",tr("Symbol"),m_sig.m_sigName,true,false);
            }
            else if(!m_sig.m_fieldName.isEmpty())
            {
                editor->editStrByChoose("Symbol",tr("Symbol"), m_sig.m_itemInfo, true, false);
            }
            else
            {
                editor->editStrByChoose("Symbol",tr("Symbol"),"",true,false);
            }
        }
        if(m_ItemType== ItemType::TextEditor)
        {
            editor->insertSplitLine(tr("Symbol Setting"));
            if(nullptr==m_sysVar)
            {
                editor->editStrByChoose("Symbol",tr("Symbol"),"",true,false);
            }
            else
            {
                editor->editStrByChoose("Symbol",tr("Symbol"),m_sysVar->m_name,true,false);
            }
        }
        if(!m_sig.m_sigName.isEmpty())
        {
            editor->editStr("Channel",tr("Channel"),m_sig.m_vname,true);
            if(m_sig.type == ItemOfSignalType::signalDiscrete)
            {
                if(!m_sig.m_valueList.isEmpty())
                {
                    bool ok;
                    m_sig.m_valueList[0].toUInt(&ok);
                    if(!ok)
                    {
                        editor->showStrList("ValueList",tr("Value List"),m_sig.m_valueList.at(0),m_sig.m_valueList);
                        auto splitted{splitSignalValueList(m_sig.m_valueList)};
                        editor->editStr("Default",tr("Default"),splitted->value(qRound(m_sig.defaultValue)),true);
                    }

                }
                else
                {
                    QStringList tmpList;
                    for(int i=m_sig.m_minPhyValue;i<=m_sig.m_maxPhyValue;i++)
                    {
                        tmpList<<QString::number(i);
                    }
                    if(!tmpList.isEmpty())
                        editor->showStrList("ValueList",tr("Value List"),tmpList.at(0),tmpList);
                    editor->editStr("Default",tr("Default"),QString::number(m_sig.defaultValue),true);
                }
            }
            if(m_sig.type == ItemOfSignalType::signalContinuous)
            {
                editor->editStr("Unit",tr("Unit"),m_sig.m_unit,true);
                editor->editStr("Minimum",tr("Minimum"),QString::number(m_sig.m_minPhyValue,'f',6),true);
                editor->editStr("Maximum",tr("Maximum"),QString::number(m_sig.m_maxPhyValue,'f',6),true);
                editor->editStr("Default",tr("Default"),QString::number(m_sig.defaultValue,'f',6),true);
            }

        }
        else if(!m_sig.m_fieldName.isEmpty())
        {
            editor->editStr("Channel",tr("Channel"),m_sig.m_vname,true);
            if(m_sig.type == ItemOfSignalType::signalDiscrete&&(!m_sig.m_valueList.isEmpty()))
            {
                editor->showStrList("ValueList",tr("Value List"),m_sig.m_valueList.at(0),m_sig.m_valueList);
                auto splitted{splitSignalValueList(m_sig.m_valueList)};
                editor->editStr("Default",tr("Default"),splitted->value(qRound(m_sig.defaultValue)),true);
            }
            if(m_sig.type == ItemOfSignalType::signalContinuous)
            {
                editor->editStr("Unit",tr("Unit"),m_sig.m_unit,true);
                editor->editStr("Minimum",tr("Minimum"),QString::number(m_sig.m_minPhyValue,'f',6),true);
                editor->editStr("Maximum",tr("Maximum"),QString::number(m_sig.m_maxPhyValue,'f',6),true);
                editor->editStr("Default",tr("Default"),QString::number(m_sig.defaultValue,'f',6),true);
            }

        }
        else if(m_sysVar!=nullptr)
        {
            editor->editStr("Type",tr("Type"),m_sysVar->typeStr(),true);
            if(m_ItemType!= ItemType::TextEditor)
            {
                editor->editStr("Minimum",tr("Minimum"),SysVar::varValueStr(m_sysVar->m_min),true);
                editor->editStr("Maximum",tr("Maximum"),SysVar::varValueStr(m_sysVar->m_max),true);
            }
            editor->editStr("Default",tr("Default"),SysVar::varValueStr(m_sysVar->initialValue()),true);
            editor->editStr("Location",tr("Location"),m_sysVar->m_location,true);
        }
    }else  //signal group
    {
        editor->insertSplitLine(tr("Signal Group Setting"));
        QString signalGroupName = m_groupBox.isEmpty() ? "" : m_groupBox.keys().first();
        editor->editStrByChoose("Signal Group",tr("Signal Group"),signalGroupName,true,false);
    }
}


int PanelWidgetBase::getEnterBorderWidth() const
{
    return m_enterBorderWidth;
}

int PanelWidgetBase::getLeaveBorderWidth() const
{
    return m_leaveBorderWidth;
}
