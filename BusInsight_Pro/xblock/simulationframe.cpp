#include "simulationframe.h"
#include "simulationview.h"
//#include "tracewindow.h"
#include "datawindow.h"
//#include "graphicwindow.h"
#include "iproject.h"
#include "framedata.h"
#include "xigblockconfig.h"
#include "fr_xigblockconfig.h"
#include "xcannodeblock.h"
#include "xflexraynodeblock.h"
#include "replaydialog.h"
#include "xdialogobjselect.h"
#include "xdiagnosticblock.h"

#include "xframelogger.h"
#include "utils.h"
#include "paneldialog.h"
#include "mainwindow.h"
#include "scheduletabledialog.h"
#include "lin_xigblockconfig.h"
#include "xlinnodeblock.h"
#include "bscore.h"
#include "appconfig.h"
#include "script/pythonIDE.h"
#include "diagnosticwindow.h"
//#include "shared/utils/misc.h"

#include <QDebug>
#include <QGraphicsScene>
#include <QPainter>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QInputDialog>
#include <QFrame>
#include <QFont>

extern bool isChinese;
const int UpGap = 5, LabelHeight = 15, Label_Height = 50, Gap = 5, PicHeight = 21, PicGap = 5, FontSize = 10, PicY = UpGap + (LabelHeight + Gap) * 2 + PicHeight + Gap;

QRect SimulationFrame::Labels[3] = {{0, UpGap + LabelHeight * 2, SimulationFrame::grawidth, Label_Height},
    {0, UpGap * 2 + LabelHeight * 3, SimulationFrame::grawidth, LabelHeight * 2},
    {(SimulationFrame::grawidth - PicHeight) / 2 + UpGap, UpGap + (LabelHeight + Gap) * 2, PicHeight, PicHeight}};
/// @date: 2023.04.06 change by laiyh
/// @brief:将主节点label重新设置一个参数显示
QRect SimulationFrame::Labels_main[3] = {{0, UpGap + 4, SimulationFrame::grawidth, Label_Height},
    {0, UpGap * 3 + LabelHeight * 2, SimulationFrame::grawidth, LabelHeight},
    {(SimulationFrame::grawidth - PicHeight) / 2, UpGap + (LabelHeight + Gap) * 2, PicHeight, PicHeight}};

QRect SimulationFrame::Buttons[3] = {{SimulationFrame::grawidth / 2 - PicHeight / 2 - PicGap - PicHeight, PicY + Gap, PicHeight, PicHeight},
    {SimulationFrame::grawidth / 2 - PicHeight / 2, PicY + Gap, PicHeight, PicHeight},
    {SimulationFrame::grawidth / 2 + PicHeight / 2 + PicGap, PicY + Gap, PicHeight, PicHeight}};

QString SimulationFrame::ButtonName[3] = {"p1", "p2", "p3"};
QString SimulationFrame::ButtonPic[3] = {":/images/pen.ico", ":/images/compile.ico", ":/images/panel.ico"};
QString SimulationFrame::multi_real = "Unknown";

static QString getNameForMdi(const QString &baseName, int busIndex, int windowIndex)
{
    Q_ASSERT(windowIndex != -1);
    return baseName + "_" + QString::number(busIndex + 1) + "@" + QString::number(windowIndex);
}

SimulationFrame::SimulationFrame(SimulationView *v, XBlock *x, QString l1, FrameType frametype,QString l2, QString l3, ItemType t, QString bg, QWidget *parent)
    :QWidget(parent),
      m_currentLogFormat(FRAMELOG_ASC),
      view(v),
      m_pro(v->getProject()),
      m_xb(x),
      type(t)
      //m_sectionConfig((v->getProject()->getConf(SimulationView::prefix + QString("s")))[SimulationView::prefix + QString::number(v->getIdx() + 1)][l1+"Frame"])
{
    if(frametype==RootFrame)
        resize(grawidth, graheight);
    else
        resize(grawidth, graheight+lineheight);
    setStyleSheet("background-color:transparent");
    backFrame=new BackGraphicFrame(bg,this);
    backFrame->setFrameShape(QFrame::StyledPanel);
    backFrame->setFrameShadow(QFrame::Raised);
    if(frametype==LineDownFrame)
        backFrame->setGeometry(0,lineheight,grawidth,graheight);
    else
        backFrame->setGeometry(0,0,grawidth,graheight);

    QFont font;
    font.setBold(true);
    font.setPixelSize(13);
    QStringList l;
    l<<l1<<l2<<l3;
    for(int i = 0; i < 3; i++) {
        label[i] = new QLabel(backFrame);
        label[i]->setGeometry(Labels[i]);
        /// @date: 2023.04.06 change by laiyh
        /// @brief:颜色字体修改
        label[i]->setFont(font);
        label[i]->setText(l[i]);
        label[i]->setAlignment(Qt::AlignHCenter);
    }

    //画线
    if(frametype!=RootFrame)
    {
        QLabel* lineLabel=new QLabel(this);
        if(frametype==LineDownFrame)
            lineLabel->setGeometry((grawidth-lintWidth)/2,0,lintWidth,lineheight);
        else
            lineLabel->setGeometry((grawidth-lintWidth)/2,graheight,lintWidth,lineheight);

        lineLabel->setFrameShape(QFrame::NoFrame);
        QPixmap pix(lintWidth,lineheight);
        pix.fill(Qt::green);
        pix=pix.scaled(lineLabel->size());
        lineLabel->setPixmap(pix);
    }
//    MainWindow *mw;
	createContextmenu();
    connect(backFrame,&BackGraphicFrame::contextClicked,this,&SimulationFrame::docontextMenuEvent);
    connect(backFrame,&BackGraphicFrame::doubleClicked,this,&SimulationFrame::domouseDoubleClickEvent);
    connect(m_pro->getSapyIDE(), &pythonIDE::saveCurFile, this, &SimulationCanNodeFrame::fileSaved);
}

void SimulationFrame::triggerLogger()
{
	QString logFileName;

    if(!m_isLogging) {

        QString fileName = QFileDialog::getSaveFileName(Q_NULLPTR,
                                                        tr("Save"),
                                                        tr("log_%1").arg(Utils::Base::getDateTimeFormat1()),
                                                        tr("BusInsight Log Files (*.%1);;BusInsight Log Files (*.%2);;BusInsight Log Files (*.%3);;All Files (*.*)").arg(FRAMELOG_BLF).arg(FRAMELOG_ASC).arg(FRAMELOG_BIN));
        if (fileName.isEmpty()) {
            return;
        }

        int maxBackupFiles = (m_pro->getLogMsgFiles() > 0) ? m_pro->getLogMsgFiles() - 1 : 0;
        int maxFileSize = (m_pro->getLogSizePerFile() > 0) ? (m_pro->getLogSizePerFile() * 1024 * 1024) : 0;
#ifndef F_NO_DEBUG
        qDebug() << tr("maxFileSize = %1, maxBackupFiles = %2").arg(maxFileSize).arg(maxBackupFiles);
#endif			
        m_xb->logger()->startLog(fileName, maxFileSize, maxBackupFiles);
		
		pushButton[1]->setIcon(QIcon(":/images/ic_logstop.png"));
        pushButton[1]->setChecked(true);

    } else {
		//emit newLogFile(NULL);
        m_xb->logger()->stopLog();
        pushButton[1]->setIcon(QIcon(":/images/ic_logstart.png"));
        pushButton[1]->setChecked(false);
    }
    m_isLogging = !m_isLogging;
}

const QList<MdiWindow *> &SimulationFrame::getMdiWindowList() const
{
    return mdiWindowList;
}

void SimulationFrame::showMdiWindow(bool show)
{
    for (auto item : mdiWindowList) {
        if (show) {
            item->showWidget();
        } else {
            item->hideWidget();
        }
    }
}

void SimulationFrame::movePosition(QPoint p)
{
    pw->setPos(p - QPoint(SimulationFrame::grawidth / 2, SimulationFrame::graheight / 2));
}

bool SimulationFrame::isActived()
{
    return ((m_xb)?m_xb->isActived():false);
}

static QColor buttonColorGet(QPalette &pal)
{
	QColor buttonColor = pal.button().color();
	int val = qGray(buttonColor.rgb());
	buttonColor = buttonColor.lighter(100 + qMax(1, (180 - val)/6));
	buttonColor.setHsv(buttonColor.hue(), buttonColor.saturation() * 0.75, buttonColor.value());
	return buttonColor;
}

static QColor mergedColors(const QColor &colorA, const QColor &colorB, int factor = 50)
{
	const int maxFactor = 100;
	QColor tmp = colorA;
	tmp.setRed((tmp.red() * factor) / maxFactor + (colorB.red() * (maxFactor - factor)) / maxFactor);
	tmp.setGreen((tmp.green() * factor) / maxFactor + (colorB.green() * (maxFactor - factor)) / maxFactor);
	tmp.setBlue((tmp.blue() * factor) / maxFactor + (colorB.blue() * (maxFactor - factor)) / maxFactor);
	return tmp;
}

enum Direction {
	TopDown,
	FromLeft,
	BottomUp,
	FromRight
};

static QLinearGradient qt_fusion_gradient(const QRect &rect, const QBrush &baseColor, Direction direction = TopDown)
{
	int x = rect.center().x();
	int y = rect.center().y();
	QLinearGradient gradient;
	switch (direction) {
		case FromLeft:
			gradient = QLinearGradient(rect.left(), y, rect.right(), y);
			break;
		case FromRight:
			gradient = QLinearGradient(rect.right(), y, rect.left(), y);
			break;
		case BottomUp:
			gradient = QLinearGradient(x, rect.bottom(), x, rect.top());
			break;
		case TopDown:
		default:
			gradient = QLinearGradient(x, rect.top(), x, rect.bottom());
			break;
	}
	if (baseColor.gradient())
		gradient.setStops(baseColor.gradient()->stops());
	else {
		QColor gradientLighterColor = baseColor.color().lighter(140);
		QColor gradientDarkerColor = baseColor.color().darker(105);
		QColor gradientMainColor = baseColor.color().lighter(100);

		gradient.setColorAt(0, gradientDarkerColor);
		gradient.setColorAt(0.14, gradientLighterColor);
		gradient.setColorAt(0.22, gradientMainColor);
		gradient.setColorAt(0.8, gradientMainColor);
		gradient.setColorAt(1, gradientDarkerColor);
	}
	return gradient;
}

void SimulationFrame::drawSlFrameBackgroud(
		QStyleOption *option,
		QPainter *painter,
		ItemType type,
		bool isEnabled
		)
{
	QColor highlightedOutline = option->palette.color(QPalette::Highlight);
	if (highlightedOutline.value() > 160)
		highlightedOutline.setHsl(highlightedOutline.hue(), highlightedOutline.saturation(), 160);
	bool isDefault = true;
	QRect &rect = option->rect;
	QRect r;
	int sw = 4; // shadow width
	r = rect.adjusted(0, 1, -sw, -sw);
    QColor outline = option->palette.window().color().darker(140);
	QColor buttonColor = buttonColorGet(option->palette);
	QColor darkOutline = outline;
	if (isDefault) {
		darkOutline = highlightedOutline;
	}

	if (isDefault)
		buttonColor = mergedColors(buttonColor, highlightedOutline.lighter(130), 90);

	painter->setRenderHint(QPainter::Antialiasing, true);
	painter->translate(0.5, -0.5);

	QColor baseColor;
	switch (type) {
		case ItemType::ROOT:
			baseColor = QColor(250, 190, 100);
			break;
		case ItemType::REAL:
		case ItemType::NODE_CAN:
        case ItemType::NODE_LIN:
		case ItemType::IGB_CAN:
        case ItemType::IGB_LIN:
        case ItemType::DIAGNOSTIC:
		case ItemType::REPLAY:
			baseColor = QColor(224, 231, 237);
			break;
		default:
			baseColor = buttonColor;
			break;
	}

	// Shadow
	painter->setPen(Qt::transparent);
	painter->setBrush(QBrush(Qt::gray));
	painter->drawRoundedRect(r.adjusted(sw, sw, sw, sw), 2.0, 2.0);
	painter->setBrush(Qt::NoBrush);

	QLinearGradient gradient = qt_fusion_gradient(rect, baseColor, FromLeft);
	painter->setPen(Qt::transparent);
	painter->setBrush(isEnabled ? gradient : QBrush(buttonColor.darker(110)));
	painter->drawRoundedRect(r, 2.0, 2.0);
	painter->setBrush(Qt::NoBrush);

	// Outline
	painter->setPen(!isEnabled ? QPen(darkOutline.lighter(115)) : QPen(darkOutline));
	painter->drawRoundedRect(r, 2.0, 2.0);

	QColor innerContrastLine = QColor(255, 255, 255, 30);
	painter->setPen(innerContrastLine);
	painter->drawRoundedRect(r.adjusted(1, 1, -1, -1), 2.0, 2.0);
}


SimulationFrame::~SimulationFrame()
{
    for (int i = actionList.size() -1 ; i >= 0; i --) {
        delete actionList.at(i);
        actionList.removeAt(i);
    }
    for (int i = mdiWindowList.size() -1 ; i >= 0; i --) {
        delete mdiWindowList.at(i);
        mdiWindowList.removeAt(i);
    }
}

void SimulationFrame::docontextMenuEvent(QContextMenuEvent* event)
{
	QAction *selectedAction = mainMenu.exec(mapToGlobal(event->pos()));
	if(selectedAction)
		doContext(selectedAction);
}

void SimulationFrame::on_firstButton_clicked()
{
}

void SimulationFrame::on_secondButton_clicked()
{
}

void SimulationFrame::on_thirdButton_clicked()
{
}


void SimulationFrame::on_button_clicked()
{
}

FlatButton::FlatButton(QWidget *parent) :
	QPushButton(parent)
{
#ifdef FRAME_PIC_WRAP
	setFlat(true);
#endif
}
		
#ifndef FRAME_PIC_WRAP
void FlatButton::paintEvent(QPaintEvent *)
{
	QStylePainter p(this);
	QStyleOptionButton option;
	initStyleOption(&option);
	option.features |= QStyleOptionButton::Flat;
	option.state &= ~QStyle::State_On;
	//option.state &= ~QStyle::State_Sunken;
	//option.state |= QStyle::State_Raised;
	//option.state &= ~QStyle::State_Enabled;
	p.drawControl(QStyle::CE_PushButton, option);
}
#endif

void FlatButton::enterEvent(QEvent *e)
{
	if (fattable == 1) {
		setFlat(false);
		QPushButton::enterEvent(e);
	}
}

void FlatButton::leaveEvent(QEvent *e)
{
	if(fattable == 1) {
		setFlat(true);
		QPushButton::leaveEvent(e);
	}
}

/// @date: 2023.04.18 change by mahg
/// @brief:控制节点下方3个按键显示
void SimulationFrame::addButton(int idx)
{
	buttonLayout = new QHBoxLayout();
	mainLayout = new QVBoxLayout();

	for(int i = 0; i < 3; i++) {

		if((idx & (1 << i)) == 0) {
			QSpacerItem *item = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
			buttonLayout->addSpacerItem(item);
			continue;
		}

        pushButton[i] = new QPushButton(this);
		pushButton[i]->setGeometry(Buttons[i]);
		pushButton[i]->setObjectName(ButtonName[i]);
		pushButton[i]->setIcon(QIcon(ButtonPic[i]));
		QSize sz(pushButton[i]->size().width()-1, pushButton[i]->size().height()-1);
		pushButton[i]->setIconSize(sz);
		//pushButton[i]->setIconSize(pushButton[i]->size());
		pushButton[i]->setCheckable(true);
        pushButton[i]->setChecked(false);
		buttonLayout->addWidget(pushButton[i]);

		if(i == 0)
            connect(pushButton[i], SIGNAL(clicked()), this, SLOT(on_firstButton_clicked()));
		else if(i == 1)
            connect(pushButton[i], SIGNAL(clicked()), this, SLOT(on_secondButton_clicked()));
        else if(i == 2)
            connect(pushButton[i], SIGNAL(clicked()), this, SLOT(on_thirdButton_clicked()));
	}

	mainLayout->addWidget(label[0]);
    mainLayout->addWidget(label[1]);
	mainLayout->addWidget(label[2]);
	mainLayout->addLayout(buttonLayout);
	//setLayout(mainLayout);
}

void SimulationFrame::createContextmenu()
{
    QIcon  iconCfg,iconTrace, iconData, iconGraphic;   //

    iconCfg.addFile(QStringLiteral(":/images/tb_configure.png"), QSize(), QIcon::Normal, QIcon::Off);
	iconTrace.addFile(QStringLiteral(":/images/tb_traceWindow.png"), QSize(), QIcon::Normal, QIcon::Off);
	iconData.addFile(QStringLiteral(":/images/tb_dataWindow.png"), QSize(), QIcon::Normal, QIcon::Off);
	iconGraphic.addFile(QStringLiteral(":/images/tb_graphicWindow.png"), QSize(), QIcon::Normal, QIcon::Off);



    /// @date: 2023.05.31 change by mahg
    /// @brief: CAN /LIN 界面子节点右击显示Trace Window DataWindow Graphic window，Flexray 节点不显示

//	traceW = mainMenu.addAction(iconTrace, "Trace Window");

//	dataW = mainMenu.addAction(iconData, "Data Window");

//	graphicW = mainMenu.addAction(iconGraphic, "Graphic Window");
    if (isChinese)
    {
        configurationAction = mainMenu.addAction(iconCfg,  QString("配置"));
        traceW = mainMenu.addAction(iconTrace, QString("跟踪窗口"));
        dataW = mainMenu.addAction(iconData, QString("数据窗口"));
        graphicW = mainMenu.addAction(iconGraphic, QString("图表窗口"));
    }
    else
    {
        configurationAction = mainMenu.addAction(iconCfg, tr("Configuration"));
        traceW = mainMenu.addAction(iconTrace, tr("Trace Window"));
        dataW = mainMenu.addAction(iconData, tr("Data Window"));
        graphicW = mainMenu.addAction(iconGraphic, tr("Graphic Window"));
    }

}

void SimulationFrame::doContext(QAction *selectedAction)
{
    enum MdiWindowType type = eMWT_INVALID;

    if(selectedAction == configurationAction)
        doConfigWindow();
    if(selectedAction == traceW)
        type = eMWT_TRACE;
	else if(selectedAction == dataW)
        type = eMWT_DATA;
	else if(selectedAction == graphicW)
        type = eMWT_GRAPHIC;

    if(type == eMWT_INVALID)
		return;

    if(mdi[type] == NULL)
        mdi[type] = NewMdiWindow(type);
	else
        mdi[type]->showWidget();
}

MdiWindow* SimulationFrame::NewMdiWindow(enum MdiWindowType wType, QString prename)
{
    MdiWindow *w = NULL;
    QString baseName(label[0]->text());
    if (type == ItemType::ROOT) {
        baseName = view->getRootNodeName();
    }
    int index = -1;
    switch(wType) {
        case(eMWT_TRACE):
            if(prename.isEmpty()) {
                prename = getNameForMdi(baseName, view->getIdx(), 0);
            }
    #ifndef F_NO_DEBUG
            qDebug()<<prename;
    #endif
            w = new TraceWindow(m_pro, view->getIdx(), prename);
            break;
        case(eMWT_DATA):
            if(prename.isEmpty()) {
                if (type == ItemType::ROOT) {
                    index = DataWindow::m_indexAllocater.getAvailableIndex();
                    prename = getNameForMdi("DataWindow", view->getIdx(), index);
                }
                else
                    prename=baseName+"_DataWindow";

            }
            w = new DataWindow(m_pro, view->getIdx(), prename);
            w->setMyIndex(index);
            break;
        case(eMWT_GRAPHIC):
        {
            if(prename.isEmpty()) {

                // Only ROOT Node has multi graphic windows which need to be indexed.
                if (type == ItemType::ROOT) {
                    index = GraphicWindow::m_indexAllocater.getAvailableIndex();
                    prename = getNameForMdi("GraphicWindow", view->getIdx(), index);
                }
                else
                {
                    prename=baseName+"_GraphicWindow";
                }

            } else {
                index = prename.back().digitValue();
                GraphicWindow::m_indexAllocater.setIndex(index);
            }

            w = new GraphicWindow(m_pro, view->getIdx(), prename);
            w->setMyIndex(index);
            break;
        }
        default:
            break;
    }

    if(w) {
        w->show();
        addWindowList(w);
        qInfo()<<"m_xbptr:"<<m_xb;
        connect(m_xb, &XBlock::recvFrame, w, &MdiWindow::appendFrame, Qt::QueuedConnection);
    }

    return w;
}

void SimulationFrame::addWindowList(MdiWindow *w)
{
    if (w == nullptr) return;
    subWindowAction *newAction = new subWindowAction(w->getWindowType());

    newAction->setText(w->windowTitle());
    connect(newAction, SIGNAL(triggered()), w, SLOT(showWidget()));
    actionList << newAction;
    mdiWindowList << w;
//    emit opAction(newAction, 0);
}

void SimulationFrame::delFromWindowList(MdiWindow *w)
{
    if (w == nullptr) return;
    for (auto &item : actionList) {
        if (item->text() == w->windowTitle()) {
            actionList.removeOne(item);
//            emit opAction(item, 1);
            break;
        }
    }
    for (auto &item : mdiWindowList) {
        if (item->windowTitle() == w->windowTitle()) {
            mdiWindowList.removeOne(item);
            break;
        }
    }
}


void SimulationFrame::domouseDoubleClickEvent(QMouseEvent *)
{
    doConfigWindow();
}

bool SimulationFrame::isSimulator()
{
    if(type >= ItemType::NODE_START)
        return true;
    else
        return false;
}

void SimulationFrame::Del()
{
    if(QMessageBox::question(NULL,
                             tr("Remove Node"),
                             tr("Remove node \"%1\"? This cannot be undone.").arg(m_xb->getName()),
                             QMessageBox::Yes | QMessageBox::No,
                             QMessageBox::Yes)
            == QMessageBox::Yes) {
        QCustomEvent *e = new QCustomEvent(QEvent::Type(SimulationView::DEL_ITEM_EVENT));
        e->data = m_xb;
        QApplication::sendEvent(view, e);
    }
}

SimulationRealFrame::SimulationRealFrame(SimulationView *v, XBlock *x, QString l1, int m, QString l2, QWidget *parent)
    :SimulationFrame(v, x, l1,LineDownFrame, l2, "", ItemType::REAL, ":images/frame_real.jpg", parent) , maybe(m)
{
    qInfo()<<"build real frame 1";
    ButtonPic[1] = QString(":/images/ic_logstart.png");
//    addButton(0x2);

	createContextmenu();

	if(maybe == 1) {

		QIcon icon;
		icon.addFile(QStringLiteral(":/images/tb_clear.png"), QSize(), QIcon::Normal, QIcon::Off);
        mainMenu.addAction(icon, tr("Remove"));
	}
}

void SimulationRealFrame::setOtherActions(QStringList ls)
{
	for(int i = 0; i < ls.size(); i++) {
		QIcon icon;
		icon.addFile(QStringLiteral(":/images/node.png"), QSize(), QIcon::Normal, QIcon::Off);
		QAction *o = mainMenu.addAction(icon, ls[i]);
		otherActions << o;
	}
}

SimulationRealFrame::SimulationRealFrame(SimulationView *v, XBlock *x, QStringList ls, QString l2, QWidget *parent)
    :SimulationFrame(v, x, multi_real,LineDownFrame, l2, "", ItemType::REAL, ":images/multi.jpg", parent)
{
    qInfo()<<"build real frame 2";
	mainMenu.clear();
	configurationAction = NULL;
	traceW = NULL;
	dataW = NULL;
	graphicW = NULL;
	pause = NULL;
	otherActions.clear();
	setOtherActions(ls);
}

void SimulationRealFrame::createContextmenu()
{
    mainMenu.removeAction(configurationAction);
	iconEn.addFile(QStringLiteral(":/images/tb_controlStart.png"), QSize(), QIcon::Normal, QIcon::Off);
	iconDis.addFile(QStringLiteral(":/images/tb_controlPause.png"), QSize(), QIcon::Normal, QIcon::Off);
	pause = mainMenu.addAction(iconDis, "Pause");
}

void SimulationRealFrame::doContext(QAction *selectedAction)
{
	if(selectedAction == NULL)
		return;

	SimulationFrame::doContext(selectedAction);

	if(selectedAction == pause) {
		isPaused = 1 - isPaused;
		pause->setIcon((isPaused == 1 ) ? (iconEn): (iconDis));
		pause->setText((isPaused == 1 ) ? ("Continue"): ("Pause"));
	}
	else if(selectedAction->text() == "Remove") {
		QStringList ls;
        ls << label[0]->text();
		container->setOtherActions(ls);
		Del();
	}
	else if(otherActions.size() > 0){
		XBlock *xb = view->newItem(ItemType::REAL, selectedAction->text(), 1);

		((SimulationRealFrame *)xb->getFrame())->container = this;
		otherActions.removeOne(selectedAction);
		mainMenu.removeAction(selectedAction);
	}
}

void SimulationRealFrame::on_firstButton_clicked()
{
#ifndef F_NO_DEBUG
	qDebug()<<"1real";
#endif
}

void SimulationRealFrame::on_secondButton_clicked()
{
	triggerLogger();
}

void SimulationRealFrame::on_thirdButton_clicked()
{
#ifndef F_NO_DEBUG
	qDebug()<<"3real";
#endif
}

void SimulationRootFrame::setLight(int v)
{
	QPixmap pm;

	if(v == 0)
		pm = QPixmap(":/images/light_on.png");
	else
		pm = QPixmap(":/images/light_off.png");

    label[1]->setPixmap(pm.scaled(PicHeight, PicHeight, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
}

void SimulationRootFrame::readConfig()
{

}

void SimulationRootFrame::saveConfig()
{
    m_sectionConfig.clearBlock();

    int rows = mdiWindowList.size();

    for(int i = 0; i < rows; i++) {
        QString blockName = mdiWindowList.at(i)->objectName();
        mdiWindowList.at(i)->saveConfig();
    }
}

SimulationRootFrame::SimulationRootFrame(SimulationView *v, XBlock *x, QString l1, QString l2, QWidget *parent)
    :SimulationFrame(v, x, l1,RootFrame,l2, "", ItemType::ROOT, ":images/gold.jpg", parent)
{
    iconData.addFile(QStringLiteral(":/images/tb_dataWindow.png"), QSize(), QIcon::Normal, QIcon::Off);
    iconGraphic.addFile(QStringLiteral(":/images/tb_graphicWindow.png"), QSize(), QIcon::Normal, QIcon::Off);

    ButtonPic[1] = QString(":/images/ic_logstart.png");
	setLight(1);
    addButton(0x3);

    // update labels for root frame
    QFont font;
    font.setBold(true);
    font.setPixelSize(15);
    label[0]->setGeometry(Labels_main[0]);
    label[0]->setFont(font);
    label[0]->setText(XBusFrame::getBusTypeDescriptionByIndex(view->getIdx()));

    QTimer::singleShot(50, [&](){
        m_xb->setName(label[0]->text());
    });
    connect(m_pro, &IProject::rootDevNameUpdate, this, &SimulationFrame::handle_rootDevNameUpdate, Qt::QueuedConnection);
    connect(m_pro, &IProject::modifyWinName, this, &SimulationFrame::modifyWinName, Qt::QueuedConnection);
	createContextmenu();
}

void SimulationRootFrame::on_firstButton_clicked()
{
    if (m_pro->getAction() == 1) {
        QMessageBox::information(view, "Information", "Please stop the start button！");
        return;
    }
    BsCore &bscore = AppSingleton<BsCore>::instance();
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString fileName = QFileDialog::getOpenFileName(nullptr, tr("Open Config File"), appconfig.m_pythonFilePath, tr("script files (*.sapy *.py)"));
    if (fileName.isEmpty()) {
        return;
    }
    m_xb->setSapyPath(fileName);

    appconfig.m_pythonFilePath = fileName;
    QVariant v = QVariant::fromValue(m_xb);
    appsk::utils::convertSapyDependentFilesToLogPath(fileName);
    QString pyPath = appsk::utils::convertSapyToPy(fileName, appsk::utils::execPyDir);
    if (pyPath.isEmpty())
        return;
    bscore.addNodeFile(pyPath, v);
    m_pro->getSapyIDE()->setText(fileName);
    m_pro->getSapyIDE()->show();

}

void SimulationRootFrame::on_secondButton_clicked()
{
	triggerLogger();
}

void SimulationRootFrame::on_thirdButton_clicked()
{

}

void SimulationRootFrame::createContextmenu()
{
    mainMenu.removeAction(dataW);
    dataW = NULL;
    mainMenu.removeAction(graphicW);
    graphicW = NULL;
    mainMenu.removeAction(configurationAction);
    configurationAction = NULL;
    if (isChinese)
    {
//        configurationAction->setText(QString("设备设置"));
        if (label[0]->text() == "ALL") {
            mainMenu.addAction(graphicMenu.menuAction());
            graphicMenu.setTitle(QString("图表窗口"));
            graphicMenu.setIcon(iconGraphic);
            newGraphicW = graphicMenu.addAction(iconGraphic, QString("新建图表窗口"));
            graphicMenu.addSeparator();
            graphicMenu.addAction(m_delGraphicMenu.menuAction());
            graphicMenu.addSeparator();

            m_delGraphicMenu.setTitle(QString("删除图表窗口"));
            m_delGraphicMenu.setIcon(iconGraphic);
        } else {
            mainMenu.addAction(dataMenu.menuAction());
            dataMenu.setTitle(QString("数据窗口"));
            dataMenu.setIcon(iconData);
            newDataW = dataMenu.addAction(iconData, QString("新建数据窗口"));
            dataMenu.addAction(m_delDataMenu.menuAction());
            dataMenu.addSeparator();
            m_delDataMenu.setTitle(QString("删除数据窗口"));
            m_delDataMenu.setIcon(iconData);

            mainMenu.addAction(graphicMenu.menuAction());
            graphicMenu.setTitle(QString("图标窗口"));
            graphicMenu.setIcon(iconGraphic);
            newGraphicW = graphicMenu.addAction(iconGraphic, QString("新建图标窗口"));
            graphicMenu.addSeparator();
            graphicMenu.addAction(m_delGraphicMenu.menuAction());
            graphicMenu.addSeparator();

            m_delGraphicMenu.setTitle(QString("删除图表窗口"));
            m_delGraphicMenu.setIcon(iconGraphic);
        }
    }
    else
    {

//    configurationAction->setText("Device Settings");
    if (label[0]->text() == "ALL") {
        mainMenu.addAction(graphicMenu.menuAction());
        graphicMenu.setTitle("Graphic Windows");
        graphicMenu.setIcon(iconGraphic);
        newGraphicW = graphicMenu.addAction(iconGraphic, "New Graphic Window");
        graphicMenu.addSeparator();
        graphicMenu.addAction(m_delGraphicMenu.menuAction());
        graphicMenu.addSeparator();

        m_delGraphicMenu.setTitle("Del Graphic Window");
        m_delGraphicMenu.setIcon(iconGraphic);
    } else {
        mainMenu.addAction(dataMenu.menuAction());
        dataMenu.setTitle("Data Windows");
        dataMenu.setIcon(iconData);
        newDataW = dataMenu.addAction(iconData, "New Data Window");
        dataMenu.addAction(m_delDataMenu.menuAction());
        dataMenu.addSeparator();
        m_delDataMenu.setTitle("Del Data Window");
        m_delDataMenu.setIcon(iconData);

        mainMenu.addAction(graphicMenu.menuAction());
        graphicMenu.setTitle("Graphic Windows");
        graphicMenu.setIcon(iconGraphic);
        newGraphicW = graphicMenu.addAction(iconGraphic, "New Graphic Window");
        graphicMenu.addSeparator();
        graphicMenu.addAction(m_delGraphicMenu.menuAction());
        graphicMenu.addSeparator();

        m_delGraphicMenu.setTitle("Del Graphic Window");
        m_delGraphicMenu.setIcon(iconGraphic);
        }
    }
}

void SimulationRootFrame::preWindow(QMenu *m, QAction *selectedAction, QString name)
{
	QList<QAction *> as = m->actions();
    enum MdiWindowType wType = ((m == &dataMenu) ? eMWT_DATA : eMWT_GRAPHIC);

	for(int i = 0; i < as.size(); i++) {
		if(as[i] != selectedAction)
			continue;

        if(m_actionToMdiWindowMap[selectedAction] == NULL)
            m_actionToMdiWindowMap[selectedAction] = NewMdiWindow(wType, name);
		else
            m_actionToMdiWindowMap[selectedAction]->showWidget();
	}
}

int SimulationRootFrame::modifyWinName(QMenu &m, QString src, QString dst)
{
	QAction *a;

	foreach(a, m.actions()) {
		if(a->text() != src)
			continue;

		if(dst.size() > 0) {
			a->setText(dst);
            if(m_actionToMdiWindowMap[a])
                m_actionToMdiWindowMap[a]->setWindowTitle(dst);
		}
		else {//remove this action and window
            MdiWindow *w = m_actionToMdiWindowMap[a];
            if(w->getWindowType() == eMWT_DATA) {
				dataMenu.removeAction(a);
			}
            else if(w->getWindowType() == eMWT_GRAPHIC) {
				graphicMenu.removeAction(a);
			}
            m_actionToMdiWindowMap.remove(a);
			delete(w);
		}

		return 0;
	}

    return -1;
}

void SimulationRootFrame::handle_rootDevNameUpdate(const QString &devName)
{
    //label[1]->setText(devName);
}

void SimulationRootFrame::modifyWinName(QString src, QString dst)
{
	if(modifyWinName(dataMenu, src, dst) != 0)
		modifyWinName(graphicMenu, src, dst);
}

void SimulationRootFrame::createMdiWindow(MdiWindowType mdiType, QString menuname)
{
    MdiWindow *w = NewMdiWindow(mdiType, menuname);
    fillMenu(w);
}

void SimulationRootFrame::doContext(QAction *selectedAction)
{

	SimulationFrame::doContext(selectedAction);

	if(selectedAction == newDataW) {
        createMdiWindow(eMWT_DATA);
	}
	else if(selectedAction == newGraphicW) {
        createMdiWindow(eMWT_GRAPHIC);
    } else {
		QMenu *m = NULL;

		if(dataMenu.actions().contains(selectedAction)) {
			m = &dataMenu;
		}
		else if(graphicMenu.actions().contains(selectedAction)) {
			m = &graphicMenu;
		}
        qInfo()<<"action"<<selectedAction->text()<<m;

		if(m)
			preWindow(m, selectedAction, selectedAction->iconText());
	}
}

void SimulationRootFrame::doConfigWindow()
{
//    m_pro->showDeviceConfigDialog();
}

void SimulationRootFrame::fillMenu(QString type, QString menuname)
{
	QAction *s;

    int busIndex = -1;
    int windowIndex = -1;
    bool ret = Utils::Helper::extractParmFromMdiIniName(menuname, &busIndex, &windowIndex);
    if (!ret) {
        return;
    }
    if (busIndex != view->getIdx()) {
        return;
    }

	if(type == DataWindow::dataWindow) {
		s = dataMenu.addAction(iconData, menuname);
        m_actionToMdiWindowMap.insert(s, NULL);

    } else if(type == GraphicWindow::graphicWindow) {
		s = graphicMenu.addAction(iconGraphic, menuname);
        m_actionToMdiWindowMap.insert(s, NULL);
	}
}

void SimulationRootFrame::fillMenu(MdiWindow *w)
{
    if (w == nullptr) {
        return;
    }
    QAction *mdiAction = nullptr;
    QAction *delAction = nullptr;
    if(w->getWindowType() == eMWT_DATA) {
        mdiAction = dataMenu.addAction(iconData, w->windowTitle());
        m_actionToMdiWindowMap.insert(mdiAction, w);
        delAction = m_delDataMenu.addAction(w->windowTitle());

    } else if(w->getWindowType() == eMWT_GRAPHIC) {
        mdiAction = graphicMenu.addAction(iconGraphic, w->windowTitle());
        m_actionToMdiWindowMap.insert(mdiAction, w);
        delAction = m_delGraphicMenu.addAction(w->windowTitle());
    }
    if (mdiAction == nullptr || delAction == nullptr) {
        return;
    }
    m_delActionMap.insert(delAction, mdiAction);
    connect(delAction, &QAction::triggered, this, &SimulationRootFrame::removeMdiWindow);
    connect(mdiAction, &QAction::triggered, w, &MdiWindow::showWidget);
}

void SimulationRootFrame::removeMdiWindow(bool checked)
{
    Q_UNUSED(checked);
    QAction *action = qobject_cast<QAction*>(sender());
    if(action == nullptr) return;
    removeMdiWindowHelp(action);
}

void SimulationRootFrame::removeMdiWindowHelp(QAction *action)
{
    if (action == nullptr) return;

    QMenu *mdiMenu = nullptr;
    QMenu *delMenu = nullptr;

    if (action->text().startsWith("DataWindow")) {
        mdiMenu = &dataMenu;
        delMenu = &m_delDataMenu;
    } else if (action->text().startsWith("GraphicWindow")) {
        mdiMenu = &graphicMenu;
        delMenu = &m_delGraphicMenu;
    }
    if (mdiMenu == nullptr) return;

    if (!m_delActionMap.contains(action)) {
        return;
    }

    QAction *mdiWindowAction = m_delActionMap[action];
    if (!m_actionToMdiWindowMap.contains(mdiWindowAction)) {
        return;
    }

    MdiWindow *mdi = m_actionToMdiWindowMap[mdiWindowAction];

    if (mdi == nullptr) {
        return;
    }

    disconnect(m_xb, &XBlock::recvFrame, mdi, &MdiWindow::appendFrame);

    if (mdiWindowList.contains(mdi)) {
        mdiWindowList.removeOne(mdi);
    }

    mdi->returnIndex();
    mdi->clearConfig();
    delete mdi;
    m_delActionMap.remove(action);
    m_actionToMdiWindowMap.remove(mdiWindowAction);
    mdiMenu->removeAction(mdiWindowAction);
    delMenu->removeAction(action);
}

SimulationVirtualFrame::SimulationVirtualFrame(SimulationView *v, XBlock *x, QString l1, QString l2, ItemType t, QWidget *parent)
    :SimulationFrame(v, x, l1,LineUpFrame, l2, "", t, ":images/frame.jpg", parent)
{
    qInfo()<<"build virtual frame";
	createContextmenu();
}

void SimulationVirtualFrame::createContextmenu()
{
	QIcon iconRemove;

	iconRemove.addFile(QStringLiteral(":/images/tb_clear.png"), QSize(), QIcon::Normal, QIcon::Off);
    remove = mainMenu.addAction(iconRemove, tr("Remove"));
}

void SimulationVirtualFrame::doContext(QAction *selectedAction)
{
	SimulationFrame::doContext(selectedAction);

	if(selectedAction == remove) {
		Del();
    } else if (selectedAction == changeName) {
        bool ok;
        QString text = QInputDialog::getText(view, "Rename", "New name:", QLineEdit::Normal, 0, &ok);
        if (ok && !text.isEmpty()) {
            QString sectionName = label[0]->text();
            label[0]->setText(text);
            IniNode &section = (view->getProject()->getConf(SimulationView::prefix + QString("s")))[SimulationView::prefix + QString::number(view->getIdx() + 1)];
            section.reName(sectionName, text);
            emit nameChanged(text);
        }
    }
}

void SimulationVirtualFrame::doConfigWindow()
{
	InputName *in;
	QString pickname;

	do {

		in = new InputName("Item");
		pickname = in->pickName();
        in->deleteLater();
    }while(false);

	if(pickname.size() > 0) {
		label[0]->setText(pickname);
        m_xb->setName(pickname);
        m_isConfigured = 1;
	}
}

SimulationCanNodeFrame::SimulationCanNodeFrame(SimulationView *v, XBlock *x, QString l1, QString l2, QWidget *parent)
	:SimulationVirtualFrame(v, x, l1, l2, ItemType::NODE_CAN, parent)
{
    m_isConfigured = 1;
    ButtonPic[0] = QString(":/images/pen.ico");
    ButtonPic[1] = QString(":/images/compile.ico");
    ButtonPic[2] = QString(":/images/panel.ico");

	addButton(0x1);

    createContextmenu();
}

SimulationCanNodeFrame::~SimulationCanNodeFrame()
{
    delete  igBlockConfig;
}

void SimulationCanNodeFrame::createContextmenu()
{
    QIcon iconCompile, iconPause;
    /// @date: 2023.04.18 change by mahg
    /// @brief:移除 compile 动作
//	iconCompile.addFile(QStringLiteral(":/images/tb_compile.png"), QSize(), QIcon::Normal, QIcon::Off);
//	compile = mainMenu.addAction(iconCompile, "Compile");

	iconPause.addFile(QStringLiteral(":/images/tb_controlStop.png"), QSize(), QIcon::Normal, QIcon::Off);
    if (isChinese)
    {
        status = mainMenu.addAction(iconPause, QString("禁用"));
    }
    else
    {
        status = mainMenu.addAction(iconPause, "Disable");
    }
}

void SimulationCanNodeFrame::doContext(QAction *selectedAction)
{
	QIcon iconPause;

	SimulationVirtualFrame::doContext(selectedAction);

 if(selectedAction == status && isPaused == 0) {

        XCanNodeBlock *block = qobject_cast<XCanNodeBlock *>(m_xb);
		Q_ASSERT(block != NULL);
		block->deActive();

        mainMenu.removeAction(configurationAction);
		mainMenu.removeAction(traceW);
		mainMenu.removeAction(dataW);
		mainMenu.removeAction(graphicW);
		mainMenu.removeAction(remove);
		isPaused = 1;
		iconPause.addFile(QStringLiteral(":/images/tb_controlStart.png"), QSize(), QIcon::Normal, QIcon::Off);
		status->setIcon(iconPause);
		status->setText("Enable");

        /// @date: 2023.06.16 change by mahg
        /// @brief:改变切换背景图片方法
        backFrame->setPixPath(":/images/dis_frame.jpg");
	}
	else if(selectedAction == status && isPaused == 1) {
        XCanNodeBlock *block = qobject_cast<XCanNodeBlock *>(m_xb);
		Q_ASSERT(block != NULL);
		block->active();

		mainMenu.removeAction(status);
        mainMenu.addAction(configurationAction);
		mainMenu.addAction(traceW);
		mainMenu.addAction(dataW);
		mainMenu.addAction(graphicW);
		mainMenu.addAction(remove);
//		mainMenu.addAction(compile);
		mainMenu.addAction(status);
		isPaused = 0;
		iconPause.addFile(QStringLiteral(":/images/tb_controlStop.png"), QSize(), QIcon::Normal, QIcon::Off);
		status->setIcon(iconPause);
        if (isChinese)
        {
            status->setText(QString("禁用"));
        }
        else
        {
            status->setText("Disable");
        }

        backFrame->setPixPath(":/images/frame.jpg");
	}
}

//CAN预定义节点右击配置响应
void SimulationCanNodeFrame::doConfigWindow()
{
    XCanNodeBlock *block = qobject_cast<XCanNodeBlock *>(m_xb);
	Q_ASSERT(block != NULL);

    if(m_isConfigured == 0) {
		QString pickname;

        if (m_pro->m_dbcnodeSelectDialog->exec()) {
            if (!m_pro->m_dbcnodeSelectDialog->getSelectedNode(pickname))
				return;
		} else {
			return;
		}
		label[0]->setText(pickname);
        m_xb->setName(pickname);

        block->attachNode(pickname, DataBaseManager::Instance()->getDbcNetwork(view->getIdx()));
		//block->setTimerState(XBlock::TimerRunning);;

        m_isConfigured = 1;
	}
	else {
        if (igBlockConfig == nullptr) {
            igBlockConfig = new XIGBlockConfig(m_pro, block, m_pro->getMw());
            QString title = block->getDbcNodeReference() ? block->getDbcNodeReference()->name : QStringLiteral("Node Message Config");
            igBlockConfig->setWindowName(title);
        }

        igBlockConfig->showNormal();
	}
}

void SimulationCanNodeFrame::on_firstButton_clicked()
{
    if (m_pro->getAction() == 1) {
        QMessageBox::information(view, "Information", "Please stop the start button！");
        return;
    }
    BsCore &bscore = AppSingleton<BsCore>::instance();
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString filePath = QFileDialog::getOpenFileName(nullptr, tr("Open Config File"), appconfig.m_pythonFilePath, tr("script files (*.sapy *.py)"));
    if (filePath.isEmpty()) {
       return;
    }
    m_xb->setSapyPath(filePath);
    appconfig.m_pythonFilePath = filePath;
    QVariant v = QVariant::fromValue(m_xb);
    appsk::utils::convertSapyDependentFilesToLogPath(filePath);
    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty())
        return;
    bscore.addNodeFile(pyPath, v);
    m_pro->getSapyIDE()->setText(filePath);
    m_pro->getSapyIDE()->show();
}

void SimulationFrame::fileSaved(QString filePath)
{
    if (filePath != m_xb->getSapyPath())
        return;
    BsCore &bscore = AppSingleton<BsCore>::instance();
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    appconfig.m_pythonFilePath = filePath;
    appsk::utils::convertSapyDependentFilesToLogPath(filePath);
    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty())
        return;
    QVariant v = QVariant::fromValue(m_xb);
    bscore.addNodeFile(pyPath, v);
}

void SimulationCanNodeFrame::on_secondButton_clicked()
{

}

void SimulationCanNodeFrame::on_thirdButton_clicked()
{

}

SimulationLinNodeFrame::SimulationLinNodeFrame(SimulationView *view, XBlock *block, QString label1, QString label2, QWidget *parent)
    :SimulationVirtualFrame(view, block, label1, label2, ItemType::NODE_LIN, parent)
{
    m_isConfigured = 1;
    ButtonPic[0] = QString(":/images/pen.ico");
    ButtonPic[1] = QString(":/images/compile.ico");
    ButtonPic[2] = QString(":/images/panel.ico");

    addButton(0x1);

    createContextmenu();
}

SimulationLinNodeFrame::~SimulationLinNodeFrame()
{
    delete igBlockConfig;
}

void SimulationLinNodeFrame::createContextmenu()
{
    QIcon iconCompile, iconPause;
    /// @date: 2023.04.18 change by mahg
    /// @brief:功能未实现
//    iconCompile.addFile(QStringLiteral(":/images/tb_compile.png"), QSize(), QIcon::Normal, QIcon::Off);
//    compile = mainMenu.addAction(iconCompile, "Compile");

    iconPause.addFile(QStringLiteral(":/images/tb_controlStop.png"), QSize(), QIcon::Normal, QIcon::Off);
    if(isChinese)
    {
        status = mainMenu.addAction(iconPause, QString("禁用"));
    }
    else
    {
        status = mainMenu.addAction(iconPause, "Disable");
    }

}

void SimulationLinNodeFrame::doContext(QAction *selectedAction)
{
    QIcon iconPause;

    SimulationVirtualFrame::doContext(selectedAction);

    if(selectedAction == compile) {
        printf("compile\n");
    } else if(selectedAction == status && isPaused == 0) {

        XLinNodeBlock *block = qobject_cast<XLinNodeBlock *>(m_xb);
        Q_ASSERT(block != NULL);
        block->deActive();

        mainMenu.removeAction(configurationAction);
        mainMenu.removeAction(traceW);
        mainMenu.removeAction(dataW);
        mainMenu.removeAction(graphicW);
        mainMenu.removeAction(remove);
        mainMenu.removeAction(compile);
        isPaused = 1;
        iconPause.addFile(QStringLiteral(":/images/tb_controlStart.png"), QSize(), QIcon::Normal, QIcon::Off);
        status->setIcon(iconPause);
        if (isChinese)
        {
            status->setText(QString("启用"));
        }
        else
        {
            status->setText("Enable");
        }


        backFrame->setPixPath(":/images/dis_frame.jpg");

    } else if(selectedAction == status && isPaused == 1) {
        XLinNodeBlock *block = qobject_cast<XLinNodeBlock *>(m_xb);
        Q_ASSERT(block != NULL);
        block->active();

        mainMenu.removeAction(status);
        mainMenu.addAction(configurationAction);
        mainMenu.addAction(traceW);
        mainMenu.addAction(dataW);
        mainMenu.addAction(graphicW);
        mainMenu.addAction(remove);
        mainMenu.addAction(compile);
        mainMenu.addAction(status);
        isPaused = 0;
        iconPause.addFile(QStringLiteral(":/images/tb_controlStop.png"), QSize(), QIcon::Normal, QIcon::Off);
        status->setIcon(iconPause);
        if (isChinese)
        {
            status->setText(QString("禁用"));
        }
        else
        {
            status->setText("Disable");
        }

        backFrame->setPixPath(":/images/frame.jpg");
    }
}

void SimulationLinNodeFrame::doConfigWindow()
{
    XLinNodeBlock *block = qobject_cast<XLinNodeBlock *>(m_xb);
    Q_ASSERT(block != NULL);

    if(m_isConfigured == 0) {
        QString pickname;

        if (m_pro->m_ldfNodeSelectDialog->exec()) {
            if (!m_pro->m_ldfNodeSelectDialog->getSelectedNode(pickname))
                return;
        } else {
            return;
        }
        label[0]->setText(pickname);
        m_xb->setName(pickname);

        m_isConfigured = 1;
    }
    else {
        if (igBlockConfig == nullptr) {
            igBlockConfig = new Lin_XIGBlockConfig(m_pro, block, m_pro->getMw());
            QString title = block->getLinNodeReference() ? block->getLinNodeReference()->name() : QStringLiteral("Node Message Config");
            igBlockConfig->setWindowName(title);
        }
        igBlockConfig->showNormal();
    }
}

SimulationFRNodeFrame::SimulationFRNodeFrame(SimulationView *v, XBlock *x, QString l1, QString l2, QWidget *parent)
    :SimulationVirtualFrame(v, x, l1, l2, ItemType::NODE_FLEXRAY, parent)
{
    m_isConfigured = 1;
    ButtonPic[0] = QString(":/images/pen.ico");
    ButtonPic[1] = QString(":/images/compile.ico");
    ButtonPic[2] = QString(":/images/panel.ico");

    /// @date: 2023.04.18 change by mahg
    /// @brief:只显示一个 按键，其他2个按键功能未实现
    addButton(0x1);

    createContextmenu();
}

SimulationFRNodeFrame::~SimulationFRNodeFrame()
{
    delete igBlockConfig;
}

void SimulationFRNodeFrame::createContextmenu()
{
    QIcon iconCompile, iconPause;

//    iconCompile.addFile(QStringLiteral(":/images/tb_compile.png"), QSize(), QIcon::Normal, QIcon::Off);
//    compile = mainMenu.addAction(iconCompile, "Compile");
    /// @date: 2023.05.31 change by mahg
    /// @brief:添加：flexray子节点的 trace data 和graphic无用
    mainMenu.removeAction(dataW);
    dataW = NULL;
    mainMenu.removeAction(graphicW);
    graphicW = NULL;
    mainMenu.removeAction(traceW);
    traceW=nullptr;
    iconPause.addFile(QStringLiteral(":/images/tb_controlStop.png"), QSize(), QIcon::Normal, QIcon::Off);
    if (isChinese)
    {
        status = mainMenu.addAction(iconPause, QString("禁用"));
    }
    else
    {
        status = mainMenu.addAction(iconPause, "Disable");
    }

}

void SimulationFRNodeFrame::doContext(QAction *selectedAction)
{
    QIcon iconPause;

    SimulationVirtualFrame::doContext(selectedAction);

    if(selectedAction == compile) {
        printf("compile\n");
    } else if(selectedAction == status && isPaused == 0) {
        XFlexRayNodeBlock *block = qobject_cast<XFlexRayNodeBlock *>(m_xb);
        Q_ASSERT(block != NULL);
        block->deActive();
        mainMenu.removeAction(configurationAction);
//        mainMenu.removeAction(traceW);
//        mainMenu.removeAction(dataW);
//        mainMenu.removeAction(graphicW);
        mainMenu.removeAction(remove);
//        mainMenu.removeAction(compile);
        isPaused = 1;
        iconPause.addFile(QStringLiteral(":/images/tb_controlStart.png"), QSize(), QIcon::Normal, QIcon::Off);
        status->setIcon(iconPause);
        if (isChinese)
        {
            status->setText(QString("启用"));
        }
        else
        {
            status->setText("Enable");
        }

        /// @date: 2023.06.16 change by mahg
        /// @brief:改变切换背景图片方法
        backFrame->setPixPath(":/images/dis_frame.jpg");
    } else if(selectedAction == status && isPaused == 1) {
        XFlexRayNodeBlock *block = qobject_cast<XFlexRayNodeBlock *>(m_xb);
        Q_ASSERT(block != NULL);
        block->active();

        mainMenu.removeAction(status);
        mainMenu.addAction(configurationAction);
//        mainMenu.addAction(traceW);
//        mainMenu.addAction(dataW);
//        mainMenu.addAction(graphicW);
        mainMenu.addAction(remove);
//        mainMenu.addAction(compile);
        mainMenu.addAction(status);
        isPaused = 0;
        iconPause.addFile(QStringLiteral(":/images/tb_controlStop.png"), QSize(), QIcon::Normal, QIcon::Off);
        status->setIcon(iconPause);
        if(isChinese)
        {
            status->setText(QString("禁用"));
        }
        else
        {
            status->setText("Disable");
        }

        backFrame->setPixPath(":/images/frame.jpg");
//        m_backGround = ":/images/frame.jpg";
//        QTimer::singleShot(200, this, [=](){update();});
        //update();
    }
}

void SimulationFRNodeFrame::doConfigWindow()
{
    qDebug()<<"start do configwindow";
    XFlexRayNodeBlock *block = qobject_cast<XFlexRayNodeBlock *>(m_xb);
    Q_ASSERT(block != NULL);

    if(m_isConfigured == 0) {
        QString pickname;

        if (m_pro->m_fibexNodeSelectDialog->exec()) {
            if (!m_pro->m_fibexNodeSelectDialog->getSelectedNode(pickname))
                return;
        } else {
            return;
        }
        label[0]->setText(pickname);
        m_xb->setName(pickname);

        block->attachNode(pickname, DataBaseManager::Instance()->getFibexNetwork(view->getIdx()));
        //block->setTimerState(XBlock::TimerRunning);;

        m_isConfigured = 1;
    }
    else {
        if (igBlockConfig == nullptr) {
            igBlockConfig = new FR_XIGBlockConfig(m_pro, block, m_pro->getMw());
            QString title = block->attachedDbNodePtr()
                    ? block->attachedDbNodePtr()->name()
                    : QStringLiteral("Node Message Config");
            igBlockConfig->setWindowName(title);
        }
        igBlockConfig->showNormal();
    }
}

void SimulationFRNodeFrame::on_firstButton_clicked()
{
    if (m_pro->getAction() == 1) {
        QMessageBox::information(view, "Information", "Please stop the start button！");
        return;
    }
    BsCore &bscore = AppSingleton<BsCore>::instance();
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString filePath = QFileDialog::getOpenFileName(nullptr, tr("Open Config File"), appconfig.m_pythonFilePath, tr("script files (*.sapy *.py)"));
    if (filePath.isEmpty()) {
       return;
    }
    m_xb->setSapyPath(filePath);
    appconfig.m_pythonFilePath = filePath;
    QVariant v = QVariant::fromValue(m_xb);
    appsk::utils::convertSapyDependentFilesToLogPath(filePath);
    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty())
        return;
    bscore.addNodeFile(pyPath, v);
    m_pro->getSapyIDE()->setText(filePath);
    m_pro->getSapyIDE()->show();
}

SimulationCanIgbFrame::SimulationCanIgbFrame(SimulationView *v, XBlock *x, QString l1, QString l2, QWidget *parent)
	:SimulationVirtualFrame(v, x, l1, l2, ItemType::IGB_CAN, parent)
{
    qInfo()<<"build can igb frame";
	createContextmenu();
}

SimulationCanIgbFrame::~SimulationCanIgbFrame()
{
    delete igBlockConfig;
}

void SimulationCanIgbFrame::doConfigWindow()
{
    XIGBlock *block = qobject_cast<XIGBlock *>(m_xb);
	Q_ASSERT(block != NULL);

    if(m_isConfigured == 0)
		return SimulationVirtualFrame::doConfigWindow();

    if (!igBlockConfig)
    {
        igBlockConfig = new XIGBlockConfig(m_pro, block, m_pro->getMw());
    }
    igBlockConfig->showNormal();
}

void SimulationCanIgbFrame::createContextmenu()
{
	mainMenu.removeAction(traceW);
	mainMenu.removeAction(dataW);
	mainMenu.removeAction(graphicW);
	traceW = NULL;
    dataW = NULL;
    graphicW = NULL;
}

SimulationFRIgbFrame::SimulationFRIgbFrame(SimulationView *v, XBlock *x, QString l1, QString l2, QWidget *parent)
    : SimulationVirtualFrame(v, x, l1, l2, ItemType::IGB_CAN, parent)
{
    createContextmenu();
}

SimulationFRIgbFrame::~SimulationFRIgbFrame()
{
    delete m_configDialog;
}

void SimulationFRIgbFrame::doConfigWindow()
{
    XIGBlock *block = qobject_cast<XIGBlock *>(m_xb);
    Q_ASSERT(block != NULL);
    if(m_isConfigured == 0)
        return SimulationVirtualFrame::doConfigWindow();
    if (!m_configDialog)
        m_configDialog = new FR_XIGBlockConfig(m_pro, block, m_pro->getMw());

    m_configDialog->showNormal();
}

void SimulationFRIgbFrame::createContextmenu()
{
    mainMenu.removeAction(traceW);
    mainMenu.removeAction(dataW);
    mainMenu.removeAction(graphicW);
    traceW = NULL;
    dataW = NULL;
    graphicW = NULL;
}


SimulationReplayFrame::SimulationReplayFrame(SimulationView *v, XBlock *x, QString l1, QString l2, QWidget *parent)
    :SimulationVirtualFrame(v, x, l1, l2, ItemType::REPLAY, parent)

{
    createReplayControlButtons(0x7);

    m_replayDialog = new ReplayDialog(m_pro, v->getIdx(), this);

    createContextmenu();

}


SimulationReplayFrame::~SimulationReplayFrame()
{
    qInfo()<<"close replay simu";
}

void SimulationReplayFrame::createReplayControlButtons(int idx)
{
    ButtonPic[0] = QString(":/images/ic_replayStart.png");
    ButtonPic[1] = QString(":/images/ic_replayPause.png");
    ButtonPic[2] = QString(":/images/ic_replayStop.png");

    buttonLayout = new QHBoxLayout();
    mainLayout = new QVBoxLayout();

    for(int i = 0; i < 3; i++) {

        if((idx & (1 << i)) == 0) {
            QSpacerItem *item = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
            buttonLayout->addSpacerItem(item);
            continue;
        }

        m_replayButton[i] = new QPushButton(this);
        m_replayButton[i]->setGeometry(Buttons[i]);
        m_replayButton[i]->setObjectName(ButtonName[i]);
        m_replayButton[i]->setIcon(QIcon(ButtonPic[i]));
        QSize sz(m_replayButton[i]->size().width()-1, m_replayButton[i]->size().height()-1);
        m_replayButton[i]->setIconSize(sz);
        buttonLayout->addWidget(m_replayButton[i]);

        if(i == 0){
            connect(m_replayButton[i], SIGNAL(clicked()), this, SLOT(on_firstButton_clicked()));
        } else if(i == 1) {
            connect(m_replayButton[i], SIGNAL(clicked()), this, SLOT(on_secondButton_clicked()));
        } else if(i == 2) {
            connect(m_replayButton[i], SIGNAL(clicked()), this, SLOT(on_thirdButton_clicked()));
        }
        mainLayout->addWidget(label[i]);
    }
    setButtonEnable(0);
    mainLayout->addLayout(buttonLayout);
}


void SimulationReplayFrame::createContextmenu()
{
	mainMenu.removeAction(traceW);
	mainMenu.removeAction(dataW);
	mainMenu.removeAction(graphicW);
	traceW = NULL;
	dataW = NULL;
	graphicW = NULL;
}

void SimulationReplayFrame::doConfigWindow()
{
    if(m_isConfigured == 0)
		return SimulationVirtualFrame::doConfigWindow();

    m_replayDialog->setModal(false);
    m_replayDialog->showNormal();
    //d->exec();
}

void SimulationReplayFrame::mouseDoubleClickEvent(QMouseEvent *e)
{
    SimulationFrame::mouseDoubleClickEvent(e);
}

void SimulationReplayFrame::on_firstButton_clicked()
{
    setButtonDisable(0);
    XReplayBlock *replayBlock = static_cast<XReplayBlock *>(m_xb);
    replayBlock->startReplay();
}

//<<<<<<< HEAD

//=======
//void SimulationReplayFrame::on_firstButton()
//{
//    setButtonDisable(0);
//    XReplayBlock *replayBlock = static_cast<XReplayBlock *>(m_xb);
//    replayBlock->startReplay();
//}
//>>>>>>> 1ca8c8aaff59bc79faf0f552e99a612b020d700a
void SimulationReplayFrame::on_secondButton_clicked()
{
    setButtonDisable(1);
    XReplayBlock *replayBlock = static_cast<XReplayBlock *>(m_xb);
    replayBlock->pauseReplay();
}
void SimulationReplayFrame::on_thirdButton_clicked()
{
    XReplayBlock *replayBlock = static_cast<XReplayBlock *>(m_xb);
    replayBlock->stopReplay();
}

void SimulationReplayFrame::replayStartFail()
{
    setButtonEnable(0);
    QMessageBox::information(this, "Information", "Please add a log in the replay node!");

}

void SimulationReplayFrame::setButtonStatus(ReplayState s) {
    qInfo()<<"state:"<<s;
    if (s == ReplayStop)
        setButtonEnable(0);
    else if (s == ReplayRunning)
        setButtonDisable(0);
    else if(s==ReplayPause)
        setButtonDisable(1);
}

void SimulationReplayFrame::setButtonDisable(int index)
{
    for (int i = 0; i < 3; i++) {
        if (i != index) {
            m_replayButton[i]->setEnabled(true);
        } else {
            m_replayButton[i]->setEnabled(false);
        }
    }
}

void SimulationReplayFrame::setButtonEnable(int index)
{
    for (int i = 0; i < 3; i++) {
        if (i == index) {
            m_replayButton[i]->setEnabled(true);
        } else {
            m_replayButton[i]->setEnabled(false);
        }
    }
}

void SimulationReplayFrame::setAllButtonDisable()
{
    for (int i = 0; i < 3; i++) {
        m_replayButton[i]->setEnabled(false);
    }
}

#ifdef DIAGNOSTICS_SUPPORT

SimulationDiagnosticFrame::SimulationDiagnosticFrame(SimulationView *view, XBlock *x, QString name, QString l2, QWidget *parent)
    : SimulationVirtualFrame(view, x, name, l2, ItemType::DIAGNOSTIC, parent),
      m_sectionConfig((view->getProject()->getConf(SimulationView::prefix + QString("s")))[SimulationView::prefix + QString::number(view->getIdx() + 1)][name])
{
    creatediagnoseControlButton(0x7);
//    m_udsDialog = new DiagnosticDialog(name, m_sectionConfig, m_pro, view->getIdx(), m_pro->getMw());
//    m_udsDialog = new DiagnosticWindow(name, m_sectionConfig, m_pro, view->getIdx(), m_pro->getMw());
    m_udsDialog = new DiagnosticWindow(name, m_sectionConfig, m_pro,10,parent, UDSTPType::UDSOverCan);
    createContextmenu();
}

void SimulationDiagnosticFrame::creatediagnoseControlButton(int idx)
{
    ButtonPic[0] = QString(":/images/ic_replayStart.png");


    buttonLayout = new QHBoxLayout();
    mainLayout = new QVBoxLayout();

    for(int i = 0; i < 1; i++) {

        if((idx & (1 << i)) == 0) {
            QSpacerItem *item = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
            buttonLayout->addSpacerItem(item);
            continue;
        }

        m_diagnoseButton[i] = new QPushButton(this);
        m_diagnoseButton[i]->setGeometry(Buttons[i]);
        m_diagnoseButton[i]->setObjectName(ButtonName[i]);
        m_diagnoseButton[i]->setIcon(QIcon(ButtonPic[i]));
        QSize sz(m_diagnoseButton[i]->size().width()-1, m_diagnoseButton[i]->size().height()-1);
        m_diagnoseButton[i]->setIconSize(sz);
        buttonLayout->addWidget(m_diagnoseButton[i]);

        if(i == 0){
            connect(m_diagnoseButton[i], SIGNAL(clicked()), this, SLOT(on_firstButton_clicked()));
        }
//        else if(i == 1) {
//            connect(m_replayButton[i], SIGNAL(clicked()), this, SLOT(on_secondButton_clicked()));
//        } else if(i == 2) {
//            connect(m_replayButton[i], SIGNAL(clicked()), this, SLOT(on_thirdButton_clicked()));
//        }
        mainLayout->addWidget(label[i]);
    }
    setButtonEnable(0);
    mainLayout->addLayout(buttonLayout);
}

void SimulationDiagnosticFrame::setButtonEnable(int index)
{
    for (int i = 0; i < 1; i++) {
        if (i == index) {
            m_diagnoseButton[i]->setEnabled(true);
        } else {
            m_diagnoseButton[i]->setEnabled(false);
        }
    }
}

void SimulationDiagnosticFrame::setButtonDisable(int index)
{

}

void SimulationDiagnosticFrame::on_firstButton_clicked()
{
    setButtonDisable(0);
//    XDiagnosticBlock *diagnosticBlock = qobject_cast<XDiagnosticBlock *>(m_xb);
//    diagnosticBlock->startplay();
    emit m_udsDialog->m_play();

}

SimulationDiagnosticFrame::~SimulationDiagnosticFrame()
{
    delete m_udsDialog;
}
void SimulationDiagnosticFrame::fillConfig()
{
    m_udsDialog->fillConfig();
}

void SimulationDiagnosticFrame::feedbackConfig(int idx, int seqNumber)
{
    m_udsDialog->feedbackConfig(idx, seqNumber);
}

void SimulationDiagnosticFrame::doConfigWindow()
{
    if(m_isConfigured == 0)
        return SimulationVirtualFrame::doConfigWindow();
    m_udsDialog->showNormal();
}

void SimulationDiagnosticFrame::mouseDoubleClickEvent(QMouseEvent *e)
{
    SimulationFrame::mouseDoubleClickEvent(e);
}

void SimulationDiagnosticFrame::createContextmenu()
{
    mainMenu.removeAction(traceW);
    mainMenu.removeAction(dataW);
    mainMenu.removeAction(graphicW);
    traceW = NULL;
    dataW = NULL;
    graphicW = NULL;
}

#endif

SimulationPanelFrame::SimulationPanelFrame(SimulationView *view, XBlock *x, QString name, QString l2, QWidget *parent)
    : SimulationVirtualFrame(view, x, name, l2, ItemType::PANEL, parent),
      m_sectionConfig((view->getProject()->getConf(SimulationView::prefix + QString("s")))[SimulationView::prefix + QString::number(view->getIdx() + 1)][name])
{
    m_panelDialog = new PanelDialog(name, m_sectionConfig, m_pro, view->getIdx(), m_pro->getMw());
    m_panelDialog->setWindowTitle(name);
    createContextmenu();

    connect(this, &SimulationVirtualFrame::nameChanged, this, &SimulationPanelFrame::ChangeDialogName);
}

SimulationPanelFrame::~SimulationPanelFrame()
{
    delete m_panelDialog;
}

void SimulationPanelFrame::fillConfig()
{

}

void SimulationPanelFrame::feedbackConfig(int idx, int seqNumber)
{
    m_panelDialog->feedbackConfig(idx, seqNumber);
}

void SimulationPanelFrame::doConfigWindow()
{
    if(m_isConfigured == 0)
        return SimulationVirtualFrame::doConfigWindow();
    m_panelDialog->showNormal();
}

void SimulationPanelFrame::mouseDoubleClickEvent(QMouseEvent *e)
{
    SimulationFrame::mouseDoubleClickEvent(e);
}

void SimulationPanelFrame::createContextmenu()
{
    mainMenu.removeAction(traceW);
    mainMenu.removeAction(dataW);
    mainMenu.removeAction(graphicW);
    traceW = NULL;
    dataW = NULL;
    graphicW = NULL;

    changeName = mainMenu.addAction("Rename");
    changeName->setIcon(QIcon(QStringLiteral(":/images/R.png")));
}

void SimulationPanelFrame::ChangeDialogName(QString newName)
{
    m_panelDialog->setWindowTitle(newName);
}

SimulationScheduleFrame::SimulationScheduleFrame(SimulationView *view, XBlock *block, QString name,
                                                 QString label2, QWidget *parent)
    : SimulationVirtualFrame(view, block, name, label2, ItemType::SCHEDULETABLE, parent),
      m_sectionConfig((view->getProject()->getConf(SimulationView::prefix + QString("s")))[SimulationView::prefix + QString::number(view->getIdx() + 1)][name])
{
    qInfo()<<"build Schedule frame";
    m_scheduleDialog = new ScheduleTableDialog(name, m_sectionConfig, m_pro, view->getIdx(), m_pro->getMw());
    m_scheduleDialog->setWindowTitle(name);
    createContextmenu();
}

SimulationScheduleFrame::~SimulationScheduleFrame()
{
    m_scheduleDialog->stopSchedule();
    Sleep(100);
    delete m_scheduleDialog;
}

void SimulationScheduleFrame::fillConfig()
{

}

void SimulationScheduleFrame::feedbackConfig(int idx, int seqNumber)
{
    m_scheduleDialog->feedbackConfig(idx, seqNumber);
}

void SimulationScheduleFrame::doConfigWindow()
{
    if(m_isConfigured == 0)
        return SimulationVirtualFrame::doConfigWindow();
    m_scheduleDialog->showNormal();
}

void SimulationScheduleFrame::mouseDoubleClickEvent(QMouseEvent *event)
{
    SimulationFrame::mouseDoubleClickEvent(event);
}

void SimulationScheduleFrame::createContextmenu()
{
    mainMenu.removeAction(traceW);
    mainMenu.removeAction(dataW);
    mainMenu.removeAction(graphicW);
    traceW = NULL;
    dataW = NULL;
    graphicW = NULL;

    changeName = mainMenu.addAction("Rename");
    changeName->setIcon(QIcon(QStringLiteral(":/images/R.png")));
}

BackGraphicFrame::BackGraphicFrame(const QString &path, QWidget *parent)
    :QFrame(parent),graphicPath(path)
{

}

void BackGraphicFrame::setPixPath(const QString &path)
{
    graphicPath=path;
    update();
}

void BackGraphicFrame::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QStyleOptionFrame opt;
    initStyleOption(&opt);
    painter.drawPixmap(0, 0, this->size().width(), this->size().height(), QPixmap(graphicPath));
}

void BackGraphicFrame::contextMenuEvent(QContextMenuEvent *event)
{
    emit contextClicked(event);
}

void BackGraphicFrame::mouseDoubleClickEvent(QMouseEvent *event)
{
    emit doubleClicked(event);
}
