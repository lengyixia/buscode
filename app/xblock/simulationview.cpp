#include "iproject.h"
//#include "simulationwindow.h"
#include "simulationview.h"
#include "xblock.h"
#include "xcanigblock.h"
#include "xcannodeblock.h"
#include "xdialogobjselect.h"
#include "xfrigblock.h"
#include "xflexraynodeblock.h"
#include "xpanelblock.h"
#include "xscheduletableblock.h"
#include "xlinnodeblock.h"
#include "bscore.h"
#include "databasemanager.h"
#include "simulationadd.h"
#include "QMessageBox"
#include "settingsmanager.h"
#include "xdiagnosticblock.h"

#include <QtGui>
#include <QEvent>
#include <QMenu>


extern bool isChinese;
const char *SimulationView::prefix = "Simulation";
extern bool isChinese;
namespace  {
    const QString NODENAME_PREFIX_ROOT      = QStringLiteral("Item");
    const QString NODENAME_PREFIX_REAL      = QStringLiteral("Real");
    const QString NODENAME_PREFIX_NODE      = QStringLiteral("Node");
    const QString NODENAME_PREFIX_IGB       = QStringLiteral("IGB");
    const QString NODENAME_PREFIX_IGBFR     = QStringLiteral("IGBFR");
    const QString NODENAME_PREFIX_REPLAY    = QStringLiteral("Replay");
    const QString NODENAME_PREFIX_UDS       = QStringLiteral("UDS");
    const QString NODENAME_PREFIX_PANEL     = QStringLiteral("Panel");
    const QString NODENAME_PREFIX_SCHEDULE  = QStringLiteral("Schedule");

    const QString KEY_NODE_TYPE             = QStringLiteral("type");

    const QMap<ItemType, QString> s_itemTypeNameMapping = QMap<ItemType, QString> {
        {ItemType::ROOT,                NODENAME_PREFIX_ROOT},
        {ItemType::REAL,                NODENAME_PREFIX_REAL},
        {ItemType::NODE_CAN,            NODENAME_PREFIX_NODE},
        {ItemType::NODE_LIN,            NODENAME_PREFIX_NODE},
        {ItemType::NODE_FLEXRAY,        NODENAME_PREFIX_NODE},
        {ItemType::IGB_CAN,             NODENAME_PREFIX_IGB},
        {ItemType::IGB_LIN,             NODENAME_PREFIX_IGB},
        {ItemType::IGB_FlEXYRAY,        NODENAME_PREFIX_IGB},
        {ItemType::REPLAY,              NODENAME_PREFIX_REPLAY},
        {ItemType::DIAGNOSTIC,          NODENAME_PREFIX_UDS},
    };

    inline const QString itemNamePrefix(ItemType t)
    {
        return s_itemTypeNameMapping.value(t);
    }

    ItemType getNodeType(int bus)
    {
        if (IS_BUS_LIN(bus)) {
            return ItemType::NODE_LIN;
        } else if (IS_BUS_FLEXRAY(bus)) {
            return ItemType::NODE_FLEXRAY;
        }

        return ItemType::NODE_CAN;
    }

    ItemType getIGBType(int bus)
    {
        if (IS_BUS_LIN(bus)) {
            return ItemType::IGB_LIN;
        } else if (IS_BUS_FLEXRAY(bus)) {
            return ItemType::IGB_FlEXYRAY;
        }

        return ItemType::IGB_CAN;
    }

    ItemType itemTypeByPrefix(const QString &name, int bus)
    {
        ItemType t = ItemType::NULLITEM;
        if (name.startsWith(NODENAME_PREFIX_ROOT)) {
            t = ItemType::ROOT;
        } else if (name.startsWith(NODENAME_PREFIX_REAL)) {
            t = ItemType::REAL;
        } else if (name.startsWith(NODENAME_PREFIX_NODE)) {
            t = getNodeType(bus);
        } else if (name.startsWith(NODENAME_PREFIX_IGB)) {
            t = getIGBType(bus);
        } else if (name.startsWith(NODENAME_PREFIX_REPLAY)) {
            t = ItemType::REPLAY;
        } else if (name.startsWith(NODENAME_PREFIX_UDS)) {
            t = ItemType::DIAGNOSTIC;
        } else if (name.startsWith(NODENAME_PREFIX_PANEL)) {
            t = ItemType::PANEL;
        } else if (name.startsWith(NODENAME_PREFIX_SCHEDULE)) {
            t = ItemType::SCHEDULETABLE;
        }

        return t;
    }
}

void SimulationView::setupUi()
{        
	setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
	setDragMode(QGraphicsView::RubberBandDrag);
	setObjectName(QStringLiteral("view"));
	setWindowFlags(Qt::FramelessWindowHint);

    bool m_languagesetting;
    QSettings *settings = SettingsManager::settings();
    m_languagesetting = settings->value(QStringLiteral("languagesetting")).toBool();

    if (!IS_BUS_ALL(idx)) {
        if (isChinese)
        {
            m_preDefinedNodeAction = m_rootContexMenu->addAction(QString("新建ECU仿真节点"));
        }
        else
        {
            m_preDefinedNodeAction = m_rootContexMenu->addAction(QObject::tr("New Pre-defined Node"));
        }

        m_preDefinedNodeAction->setIcon(QIcon(QStringLiteral(":/images/N.png")));
    }

    if (!IS_BUS_ALL(idx)) {
        if (isChinese)
        {
            m_igbNodeAction = m_rootContexMenu->addAction(QString("新建自定义节点"));
        }
        else
        {
            m_igbNodeAction = m_rootContexMenu->addAction(QObject::tr("New Customized Node"));
        }

        m_igbNodeAction->setIcon(QIcon(QStringLiteral(":/images/I.png")));
    }

    // ALL device support replay node only for now
    if (!IS_BUS_LIN(idx)) {
        if (isChinese)
        {
            m_replayNodeAction = m_rootContexMenu->addAction(QString("新建回放节点"));
        }
        else
        {
            m_replayNodeAction = m_rootContexMenu->addAction(QString(QObject::tr("New Replay Node")));
        }

        m_replayNodeAction->setIcon(QIcon(QStringLiteral(":/images/R.png")));
    }

    /// @date: 2023.03.13 change by laiyh
    /// @brief:can节点右击增加panel选项
    if (IS_BUS_CAN(idx)) {
        if (isChinese)
        {
            m_panelNodeAction = m_rootContexMenu->addAction(QString("新建仿真面板"));
        }
        else
        {
            m_panelNodeAction = m_rootContexMenu->addAction(QString(QObject::tr("New Panel Node")));
        }

        m_panelNodeAction->setIcon(QIcon(QStringLiteral(":/images/D.png")));
    }

    if (IS_BUS_FLEXRAY(idx)) {
        if (isChinese)
        {
            m_panelNodeAction = m_rootContexMenu->addAction(QString("新建仿真面板"));
        }
        else
        {
            m_panelNodeAction = m_rootContexMenu->addAction(QString(QObject::tr("New Panel Node")));
        }
//        m_panelNodeAction = m_rootContexMenu->addAction(QString(QObject::tr("New Panel Node")));
        m_panelNodeAction->setIcon(QIcon(QStringLiteral(":/images/D.png")));
    }

    if (IS_BUS_LIN(idx)) {
        if (isChinese)
        {
            m_scheduleTableAction = m_rootContexMenu->addAction(QString("新建调度表"));
        }
        else
        {
            m_scheduleTableAction = m_rootContexMenu->addAction(QString(QObject::tr("New Schedule Table Node")));
        }

        m_scheduleTableAction->setIcon(QIcon(QStringLiteral(":/images/D.png")));
    }

    if (!IS_BUS_ALL(idx)) {
        if (isChinese)
        {
            m_udsNodeCanAction = m_rootContexMenu->addAction(QString("新建诊断节点"));
        }
        else
        {
            m_udsNodeCanAction = m_rootContexMenu->addAction(QObject::tr("New Diagnose Node"));
        }

        m_udsNodeCanAction->setIcon(QIcon(QStringLiteral(":/images/D.png")));
    }
}

SimulationView::SimulationView(IProject *p, int i, QWidget *parent)
    : QGraphicsView(parent),
      m_rootNodeName(QString("ICITS_" + QString::number(i))),
      m_mainScene(new QGraphicsScene),
      idx(i),
      pro(p),
      m_rootContexMenu(new QMenu()),
      m_iniNodeSetting(p->getConf(prefix + QString("s"))[prefix + QString::number(i + 1)]),
      m_simulationWindow(static_cast<SimulationWindow*>(parent)),
      SiaddButton(new SimulationAdd)
{
    QSize parentWidgetSize = parentWidget()->size();

    setGeometry(0, 0, parentWidgetSize.width() - 8, parentWidgetSize.height() - 10);
	setupUi();

    adjustScene(parentWidgetSize);
    setScene(m_mainScene);
    connect(SiaddButton,&SimulationAdd::addNodeClicked,this,[&]()
            {
        QRect viewport_rect(0,0,this->viewport()->width(),this->viewport()->height());
        QRectF visable_scene = this->mapToScene(viewport_rect).boundingRect();      //可以获取到当前的scene左上角坐标以及大小

        QPoint p=SiaddButton->pos();
        auto pp=QWidget::mapToGlobal(p);
        pp.rx()-=visable_scene.x();  //按键相对于当前可视区域的坐标
        doContextMenu(m_rootContexMenu->exec(pp));
    });

#ifdef SUPPORT_GVMOVE
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setSceneRect(INT_MIN / 2, INT_MIN / 2, INT_MAX, INT_MAX);
    centerOn(0, 0);
#endif

	initLayout();
    readConfig();
}

XBlock* SimulationView::newRootItem(const QString& n)
{
	XBlock *xb = newItem(ItemType::ROOT, n);
	return xb;
}

void SimulationView::readConfig()
{
    IniNode &blockSimulationRoot = m_iniNodeSetting[m_rootNodeName];
	QStringList attr;
	XBlock *xb;

    m_iniNodeSetting.getChildName(attr);
    attr.removeOne(m_rootNodeName);

	xb = newRootItem(blockSimulationRoot.name());
    xb->readConfig();

	for(int i = 0; i < attr.size(); i++) {

        IniNode &blockSimulationVir = m_iniNodeSetting[attr[i]];
        QString itemTypeStr = blockSimulationVir.data();
        if(!itemTypeStr.isEmpty()) {
            ItemType type = static_cast<ItemType>(itemTypeStr.toInt());

            if (type == ItemType::REAL) {

                // The value of blockSimulationVir is used as ENABLE(1) and
                // DISABLE(NULL) in old config file format, while as ItemType
                // in new config file format.
                //
                // When the config file is r/w as the new format, 1 means
                // ItemType::REAL. But since there MUST NOT exist a real node
                // in the config file. We can use the value to distinguish
                // between old and new formats.
                //

                QString bname = blockSimulationVir.name();
                QStringList names = bname.split("_");
                QString nodeName = names.at(0).toUpper();

                type = itemTypeByPrefix(nodeName, idx);
            }

            xb = newItemFromConfigFile(type, blockSimulationVir.name());
            if (nullptr == xb) {
                continue;
            }

			xb->isConfigNamed(1);
		}
	}
    repainWindow();
}

void SimulationView::saveConfig()
{
    for(int i = 0; i < xbs.size(); i++)
        xbs[i]->saveConfig();
    m_iniNodeSetting.dump();
}

SimulationView::~SimulationView()
{    
    for (int i = xbs.size() - 1; i >= 0; i--) {
        del(xbs.at(i));
    }

    xbs.clear();
//    m_mainScene->clear();
    delete m_mainScene;
}

void SimulationView::adjustScene(QSize & newSize)
{
    m_initSceneSize = QSize(newSize.width() - 12, newSize.height() - 12);
    m_mainScene->setSceneRect(0, 0, m_initSceneSize.width(), m_initSceneSize.height());
}

void SimulationView::initLayout()
{
	const int Root_BASE_X = 300;
	const int BASE_X = Root_BASE_X - 150;
	int dynamic_BASE_Y;
}

XBlock* SimulationView::newRealItem(QStringList nameList)
{
    XBlock *xb = nullptr;
	QStringList nl;

	nl = nameList;
	xb = new XRealBlock(this, nameList);
    auto proxy=m_mainScene->addWidget(xb->getFrame());
    xb->getFrame()->setPw(proxy);
    realBlockList[proxy]=xb;
    repainWindow();
	return xb;
}

QString SimulationView::configVirName(ItemType type, QString pickname)
{
    if(type == ItemType::NODE_CAN) {
		if (pro->m_dbcnodeSelectDialog->exec()) {
			if (!pro->m_dbcnodeSelectDialog->getSelectedNode(pickname))
                return nullptr;
		} else {
            return nullptr;
		}
    } else if(type == ItemType::NODE_FLEXRAY) {
        if (pro->m_fibexNodeSelectDialog->exec()) {
            if (!pro->m_fibexNodeSelectDialog->getSelectedNode(pickname))
                return nullptr;
        } else {
            return nullptr;
        }
    } else if(type == ItemType::NODE_LIN) {
        if (pro->m_ldfNodeSelectDialog->exec()) {
            if (!pro->m_ldfNodeSelectDialog->getSelectedNode(pickname)) {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else if((pickname == "Unnamed")
            && (IS_ITEM_IGB(type)
                || IS_ITEM_REPLAY(type)
                || IS_ITEM_DIGNOSTIC(type))) {
		InputName *in;
		do {
			in = new InputName("Item");
			pickname = in->pickName();
            in->deleteLater();
            } while(false);
	}
	return pickname;
}

XBlock* SimulationView::newVirtualItem(ItemType type, QString itemName)
{
    QString pickname = itemName;

    if(IS_ITEM_VNODE(type)) {
		pickname = configVirName(type, pickname);
    }

    if(pickname.isEmpty() != true) {
        return newItem(type, pickname);
    }

    return nullptr;
}

XBlock* SimulationView::newItemFromConfigFile(ItemType itemType, QString blockName, int maybe)
{
    XBlock *xb = nullptr;


    int id = -1;

    if(blockName.isEmpty() || blockName == "Unnamed") {
        return xb;
    }

    id = blockName.right(4).toInt();

    xb = createXBlock(itemType, blockName, maybe,true);

    if(xb) {
        xb->setSequenceNumber(id);
        if (id >= m_seqNumber) {
            m_seqNumber = id + 1;
        }
        auto proxy=m_mainScene->addWidget(xb->getFrame());
        xb->getFrame()->setPw(proxy);
        virtualBlockList.append(proxy);
    }
    return xb;
}

XBlock* SimulationView::createXBlock(ItemType itemType, QString blockName, int maybe, bool fromConfig)
{
    XBlock *xb = nullptr;
    switch(itemType) {
        case ItemType::ROOT:
            xb = new XRootBlock(this, blockName);
            break;

        case(ItemType::REAL):
            if(!alreadyHasRealnode(blockName))
                xb = new XRealBlock(this, blockName, maybe);
            else
                return nullptr;
            break;

        case(ItemType::NODE_CAN):
            xb = new XCanNodeBlock(this, blockName, DataBaseManager::Instance()->getDbcNetwork(idx));
            break;

        case(ItemType::NODE_LIN):
            xb = new XLinNodeBlock(this, blockName, DataBaseManager::Instance()->getLdfNetwork(idx));
            break;
			
        case ItemType::NODE_FLEXRAY:
            xb = new XFlexRayNodeBlock(this, blockName, DataBaseManager::Instance()->getFibexNetwork(idx),fromConfig);
            break;
			
        case(ItemType::IGB_CAN):
            xb = new XCanIGBlock(this, blockName);
            break;

        case(ItemType::IGB_LIN):
            xb = new XCanIGBlock(this, blockName);
            break;

        case ItemType::IGB_FlEXYRAY:
            xb = new XFlexRayIGBlock(this, blockName);

            break;
			
        case(ItemType::REPLAY):
            xb = new XReplayBlock(this, blockName);
            break;
//#ifdef DIAGNOSTICS_SUPPORT
        case(ItemType::DIAGNOSTIC):
            xb = new XDiagnosticBlock(this, blockName);
            break;
//#endif
        case(ItemType::PANEL):
            xb = new XPanelBlock(this, blockName);
            break;
        case(ItemType::SCHEDULETABLE):
        {
            xb = new XScheduleTableBlock(this, blockName);
            m_scheduleTableAction->setEnabled(false);
            break;
        }
        default:
            //xb = new XBlock(this, blockName);
            break;
    }

    return xb;
}

XBlock* SimulationView::newItem(ItemType itemType, QString blockName, int maybe)
{
    XBlock *xb = nullptr;

    if (blockName.isEmpty() || blockName == "Unnamed") {
        switch (itemType) {
            case ItemType::ROOT:
                blockName = QString("Item_%1").arg(m_seqNumber);
                break;
            case ItemType::NODE_CAN:
            case ItemType::NODE_LIN:
            case ItemType::NODE_FLEXRAY:
                blockName = QString("Node_%1").arg(m_seqNumber);
                break;
            case ItemType::IGB_CAN:
            case ItemType::IGB_LIN:
            case ItemType::IGB_FlEXYRAY:
                blockName = QString("IGB%1_%2").\
                        arg(idx + 1).arg(m_seqNumber, 4, 10, QChar('0'));
                break;
            case ItemType::REPLAY:
                blockName = QString("Replay%1_%2").\
                        arg(idx + 1).arg(m_seqNumber, 4, 10, QChar('0'));
                break;
            case ItemType::DIAGNOSTIC:
                blockName = QString("UDS%1_%2").\
                        arg(idx + 1).arg(m_seqNumber, 4, 10, QChar('0'));
                break;
            case ItemType::PANEL:
                blockName = QString("Panel%1_%2").\
                        arg(idx + 1).arg(m_seqNumber, 4, 10, QChar('0'));
                break;
            case ItemType::SCHEDULETABLE:
                blockName = QString("Schedule%1_%2").\
                        arg(idx + 1).arg(m_seqNumber, 4, 10, QChar('0'));
                break;
            default:
                break;
        }
    }

    xb = createXBlock(itemType, blockName, maybe,false);

    if (xb) {
        if (itemType == ItemType::ROOT) {
            m_rootBlock=xb;
            return xb;
        }
        xb->setSequenceNumber(m_seqNumber);
        /// @date: 2023.06.13 change by mahg
        /// @brief:需要修改
        m_seqNumber++;

        auto proxy=m_mainScene->addWidget(xb->getFrame());
        xb->getFrame()->setPw(proxy);
        if(itemType==ItemType::REAL)
            realBlockList[proxy]=xb;
        else
            virtualBlockList.append(proxy);

        repainWindow();
	}

	return xb;
}

void SimulationView::del(XBlock *xb)
{
	SimulationFrame *frame = xb->getFrame();
    qInfo()<<"frame->getPw():"<<frame->getPw();
    if(frame->getPw() != nullptr) {
        virtualBlockList.removeOne(frame->getPw());
        delete frame->getPw();
        repainWindow();
    }
    pro->freeXbId(xb->getId());

	QString n = xb->getName();
    m_iniNodeSetting.clearBlock(&n);
    xbs.removeOne(xb);
    xb->removeNodeMessage();
    delete xb;
}

const QList<XBlock *> &SimulationView::getXbs() const
{
    return xbs;
}

void SimulationView::resizeEvent(QResizeEvent *)
{
    QSize parentWidgetSize = parentWidget()->size();
    adjustScene(parentWidgetSize);
    repainWindow();
}

//自定义信号,有 SimulationFrame发出
void SimulationView::customEvent(QEvent* event)
{
    if(event->type() == DEL_ITEM_EVENT) {
        XBlock *block = static_cast<XBlock *>(((QCustomEvent *)event)->data);

        if (block->type() == XBlock::BlockType::ScheduleTable) {
            m_scheduleTableAction->setEnabled(true);
        }

        BsCore &bscore = AppSingleton<BsCore>::instance();
        bscore.deleteModule(block->getName());
        del(block);
    }
}


void SimulationView::repainWindow()
{
    qInfo()<<"start repain";
    //1.画线
    int lengnum=(virtualBlockList.size()+1/*1为add图标宽度*/)>realBlockList.size()?(virtualBlockList.size()+1):realBlockList.size();
    int baselineLeng=baseLineInitLeng+(lengnum*baseLineLengPerItem);
    PainBaseLine(QPoint(baseLineStartX,baseLineStartY),baselineLeng);
    //2.画root节点
    if(!rootNode)
        rootNode=m_mainScene->addWidget(m_rootBlock->getFrame());
    rootNode->setPos(BasicLine->line().p2().x(),BasicLine->line().p2().y()-m_rootBlock->getFrame()->height()/2);

    //3.调整画布大小
    int curw=baselineLeng+m_rootBlock->getFrame()->width();
    if(baselineLeng+m_rootBlock->getFrame()->width()+100>m_mainScene->width())
        m_mainScene->setSceneRect(0,0,curw+200,m_mainScene->height());

    //4.画线上方的节点
    auto sp=BasicLine->line().p1();
    int startX=sp.x()+30;
    qInfo()<<"num:"<<virtualBlockList.size();
    for(auto i=0;i<virtualBlockList.size();i++)
    {
        if(i)
            startX+=baseLineLengPerItem;
        virtualBlockList[i]->setPos(startX,sp.y()-virtualBlockList[i]->widget()->height()-baseLineWidth/2);
    }

    //5.画线下方的节点
    startX=sp.x()+30;
    auto list=realBlockList.keys();
    for(auto i=0;i<list.size();i++)
    {
        if(i)
            startX+=baseLineLengPerItem;
        list[i]->setPos(startX,sp.y()+baseLineWidth/2);
    }

    //6.画 add 图标
   startX=sp.x()+30+virtualBlockList.size()*baseLineLengPerItem;
   if(!addItem)
        addItem=m_mainScene->addWidget(SiaddButton);
    addItem->setPos(startX,sp.y()-SiaddButton->height());
}

SimulationWindow *SimulationView::simulationWindow() const
{
    return m_simulationWindow;
}

void SimulationView::PainBaseLine(QPoint start, int lineLeng)
{
    QPen pen;
    pen.setColor(Qt::blue);
    pen.setWidth(baseLineWidth);
    if(!BasicLine)
        BasicLine=m_mainScene->addLine(start.x(),start.y(),start.x()+lineLeng,start.y(),pen);
    else
        BasicLine->setLine(start.x(),start.y(),start.x()+lineLeng,start.y());
}

QSize SimulationView::getInitSize() const
{
    return m_initSceneSize;
}

void SimulationView::setInitSize(const QSize &value)
{
    m_initSceneSize = value;
}

void SimulationView::doContextMenu(QAction *selectedAction)
{

    bool m_languagesetting;
    QSettings *settings = SettingsManager::settings();
    m_languagesetting = settings->value(QStringLiteral("languagesetting")).toBool();

    ItemType type = ItemType::NULLITEM;

    switch (idx) {
        case BUS_CAN1:
        case BUS_CAN2:
        {
            if (selectedAction == m_preDefinedNodeAction) {
            if(DataBaseManager::Instance()->getDbcNetwork(idx)==nullptr)
            {
                QMessageBox msgbox(QMessageBox::Question,tr("tips"),
                                         tr("No DBC file loaded,\
                                            do you want to load a DBC file?")
                                          );
                msgbox.setStandardButtons (QMessageBox::Yes | QMessageBox::No );
                if(isChinese){
                    msgbox.button(QMessageBox::Yes)->setText(tr("确认"));
                    msgbox.button(QMessageBox::No)->setText(tr("取消"));
                }
                auto ret = msgbox.exec();
                if(ret==QMessageBox::Yes)
                {
                    pro->showConf();
                }
                return;
            }
                type = ItemType::NODE_CAN;
            } else if(selectedAction == m_igbNodeAction) {
                type = ItemType::IGB_CAN;
            } else if(selectedAction == m_udsNodeCanAction) {
                type = ItemType::DIAGNOSTIC;
            } else if (selectedAction == m_panelNodeAction) {
                type = ItemType::PANEL;
            }
            break;
        }
	    case BUS_LIN1:
        case BUS_LIN2:
        {
            if (selectedAction == m_preDefinedNodeAction) {
            if(DataBaseManager::Instance()->getLdfNetwork(idx)==nullptr)
            {
                QMessageBox msgbox(QMessageBox::Question,tr("tips"),
                                         tr("No LDF file loaded,\
                                            do you want to load a LDF file?")
                                          );
                msgbox.setStandardButtons (QMessageBox::Yes | QMessageBox::No );
                if(isChinese){
                    msgbox.button(QMessageBox::Yes)->setText(tr("确认"));
                    msgbox.button(QMessageBox::No)->setText(tr("取消"));
                }
                auto ret = msgbox.exec();
                if(ret==QMessageBox::Yes)
                {
                    pro->showConf();
                }
                return;
            }
                type = ItemType::NODE_LIN;
            } else if (selectedAction == m_igbNodeAction) {
                type = ItemType::IGB_LIN;
            } else if (selectedAction == m_scheduleTableAction) {
                type = ItemType::SCHEDULETABLE;
            }
			break;
        }
        case BUS_FLEXRAY1: {
            if (selectedAction == m_preDefinedNodeAction) {
                /// @date: 2023.06.16 change by mahg
                /// @brief:添加是否加载数据库交互
            if(DataBaseManager::Instance()->getFibexNetwork(idx)==nullptr)
            {
                QMessageBox msgbox(QMessageBox::Information,tr("tips"),
                                         tr("No XML file loaded,\
                                            do you want to load a XML file?")
                                          );
                msgbox.setStandardButtons (QMessageBox::Yes | QMessageBox::No );
                if(isChinese){
                    msgbox.button(QMessageBox::Yes)->setText(tr("确认"));
                    msgbox.button(QMessageBox::No)->setText(tr("取消"));
                }
                auto ret = msgbox.exec();
                if(ret==QMessageBox::Yes)
                {
                    pro->showConf();
                }
                return;
            }
                type = ItemType::NODE_FLEXRAY;
            } else if (selectedAction == m_igbNodeAction) {
                type = ItemType::IGB_FlEXYRAY;
            } else if (selectedAction == m_panelNodeAction) {
                type = ItemType::PANEL;
            }
			break;
        }
        default:
            break;
    }

    if (selectedAction == m_replayNodeAction) {
        type = ItemType::REPLAY;
    }
    if(selectedAction && (type != ItemType::NULLITEM)) {
        XBlock *xb = newVirtualItem(type);
		if(xb) {
			QString vnode = xb->getName();
            m_iniNodeSetting[vnode] = QString::number(static_cast<int>(type));

        }
    }
}

bool SimulationView::isNearBaseline(const QPoint &pos)
{
    qInfo()<<pos<<BasicLine->line().p1()<<BasicLine->line().p2();
    return (pos.x()> BasicLine->line().p1().x()&&pos.x()<BasicLine->line().p2().x())
           &&(pos.y()<BasicLine->line().p1().y()+10)&&(pos.y()>BasicLine->line().p1().y()-10);
}

void SimulationView::contextMenuEvent(QContextMenuEvent* event)
{
    if(isNearBaseline(event->pos()))
    {
        doContextMenu(m_rootContexMenu->exec(QWidget::mapToGlobal(event->pos())));
        return;
    }
    QGraphicsView::contextMenuEvent(event);
}

void SimulationView::mouseDoubleClickEvent(QMouseEvent *e)
{
#if 1
	QGraphicsView::mouseDoubleClickEvent(e);
#else
	feedbackConfig();
#endif
}

bool SimulationView::alreadyHasRealnode(const QString& realNode)
{
    QStringList lr;
    foreach(auto block,realBlockList)
    {
        XRealBlock * rb=dynamic_cast<XRealBlock*> (block);
        if(!rb)
            continue;
        lr.append(rb->getNames());
    }
    return lr.contains(realNode);
}


#ifdef SUPPORT_GVMOVE
#define VIEW_CENTER viewport()->rect().center()
#define VIEW_WIDTH  viewport()->rect().width()
#define VIEW_HEIGHT viewport()->rect().height()

void SimulationView::wheelEvent(QWheelEvent *event)
{
    int scrollAmount = event->delta();
    scrollAmount > 0 ? zoomIn() : zoomOut();
}

void SimulationView::zoomIn()
{
    zoom(1 + m_zoomDelta);
}

void SimulationView::zoomOut()
{
    zoom(1 - m_zoomDelta);
}

void SimulationView::zoom(float scaleFactor)
{
    qreal factor = transform().scale(scaleFactor, scaleFactor).mapRect(QRectF(0, 0, 1, 1)).width();
    if (factor < 0.07 || factor > 100) {
        return;
    }

    scale(scaleFactor, scaleFactor);
    m_scale *= scaleFactor;
}

void SimulationView::translate(QPointF delta)
{
    delta *= m_scale;
    delta *= m_translateSpeed;

    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    QPoint newCenter(VIEW_WIDTH / 2 - delta.x(),  VIEW_HEIGHT / 2 - delta.y());
    centerOn(mapToScene(newCenter));

    setTransformationAnchor(QGraphicsView::AnchorViewCenter);
}

void SimulationView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_bMouseTranslate) {
        QPointF mouseDelta = mapToScene(event->pos()) - mapToScene(m_lastMousePos);
        translate(mouseDelta);
    }

    m_lastMousePos = event->pos();

    QGraphicsView::mouseMoveEvent(event);
}

void SimulationView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == m_translateButton) {
        QPointF point = mapToScene(event->pos());
        QGraphicsScene *sc = QGraphicsView::scene();
        if (sc->itemAt(point, transform()) == nullptr)  {
            m_bMouseTranslate = true;
            m_lastMousePos = event->pos();
        }
    }

    QGraphicsView::mousePressEvent(event);
}

void SimulationView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == m_translateButton) {
        m_bMouseTranslate = false;
    }

    QGraphicsView::mouseReleaseEvent(event);
}
#endif
