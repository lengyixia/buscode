#include "sscreenconfigdialog.h"
#include "ui_sscreenconfigdialog.h"
#include "sscreenitemdialog.h"
#include "sscreenmntitemdialog.h"
#include "iproject.h"
#include "xcmdframe.h"
#include "utils.h"
//#include "log.h"
#include "databasemanager.h"

#include <QMessageBox>
#include <QDesktopWidget>
#include <QKeyEvent>
#include <QDebug>
#include <QSignalMapper>
#include <QTimer>

#define F_NO_DEBUG
// since we have not finished the implementation, temporary disable it
#define TEMP_DISABLE_MONITOR

SScreenConfigDialog::SScreenConfigDialog(/*IProject *pro,*/ QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SScreenConfigDialog)
//    m_pro(pro)
{
    ui->setupUi(this);
#ifdef TEMP_DISABLE_MONITOR
    ui->tabWidget->removeTab(3);
#endif
    QSignalMapper *signalMapper = new QSignalMapper(this);
    connect(signalMapper, static_cast<void (QSignalMapper::*)(int) >(&QSignalMapper::mapped),
            this, &SScreenConfigDialog::screenWidgetClicked);

    /// @date: 2023.04.10 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    QList<QPushButton *> pbList = ui->wdHotkey->findChildren<QPushButton *>();
    m_hotkeyMap.clear();
    foreach (auto pb, pbList) {
        QStringList sl = pb->objectName().split("_");
        if (sl.size() != 2)
            continue;
        int id = sl.at(1).toInt() - 1;
#ifndef F_NO_DEBUG
        qDebug() << tr("widget %1: %2").arg(pb->objectName()).arg(id);
#endif
        m_hotkeyMap.insert(id, pb);

        int param = (SScreenItemDialog::SSWidgetHotkey << 8)|id ;
        signalMapper->setMapping(pb, param);
        connect(pb, &QPushButton::clicked, signalMapper, static_cast<void (QSignalMapper::*)() >(&QSignalMapper::map));
    }

    pbList = ui->wdChkbox->findChildren<QPushButton *>();
    m_chkboxMap.clear();
    foreach (auto pb, pbList) {
        QStringList sl = pb->objectName().split("_");
        if (sl.size() != 2)
            continue;
        int id = sl.at(1).toInt() - 1;
#ifndef F_NO_DEBUG
        qDebug() << tr("widget %1: %2").arg(pb->objectName()).arg(id);
#endif
        m_chkboxMap.insert(id, pb);

        int param = (SScreenItemDialog::SSWidgetCheckBox << 8)|id ;
        signalMapper->setMapping(pb, param);
        connect(pb, &QPushButton::clicked, signalMapper, static_cast<void (QSignalMapper::*)() >(&QSignalMapper::map));
    }

    pbList = ui->wdSlider->findChildren<QPushButton *>();
    m_sliderMap.clear();
    foreach (auto pb, pbList) {
        QStringList sl = pb->objectName().split("_");
        if (sl.size() != 2)
            continue;
        int id = sl.at(1).toInt() - 1;
#ifndef F_NO_DEBUG
        qDebug() << tr("widget %1: %2").arg(pb->objectName()).arg(id);
#endif
        m_sliderMap.insert(id, pb);

        int param = (SScreenItemDialog::SSWidgetSlider << 8)|id ;
        signalMapper->setMapping(pb, param);
        connect(pb, &QPushButton::clicked, signalMapper, static_cast<void (QSignalMapper::*)() >(&QSignalMapper::map));
    }

    initMonitorTable();

    QObject::connect(m_pro, &IProject::halCmdFrameResponse, this, &SScreenConfigDialog::handleCmdResponse);

}

SScreenConfigDialog::~SScreenConfigDialog()
{
    delete ui;
}

void SScreenConfigDialog::initAndShow(QueryFlags flags)
{
#ifdef TEMP_DISABLE_MONITOR
    quint8 f = (quint8)flags;
    f &= (~(quint8)eQuerySSMonitor);
    flags = (QueryFlags)f;
#endif

    if (flags & eQuerySSWidgets) {
        initSScreenWidgets();
    }
    if (flags & eQuerySSMonitor) {
        initSScreenMonitor();
    }

    querySScreenConfig(flags);

    show();
}

void SScreenConfigDialog::initSScreenWidgets()
{
    m_hotkeys.clear();
    m_chkboxs.clear();
    m_sliders.clear();
    m_signals.clear();
    m_messages.clear();

    m_hotkeys.resize(SSWIDGET_HOTKEY_MAXNUM);
    m_chkboxs.resize(SSWIDGET_CHKBOX_MAXNUM);
    m_sliders.resize(SSWIDGET_SLIDER_MAXNUM);
    m_signals.resize(SSSIGNAL_MAXNUM);
    m_messages.resize(SSMESSAGE_MAXNUM);

    foreach (auto w, m_hotkeyMap) {
        w->setText("");
    }
    foreach (auto w, m_chkboxMap) {
        w->setText("");
    }
    foreach (auto w, m_sliderMap) {
        w->setText("");
    }
}

void SScreenConfigDialog::initSScreenMonitor()
{
    m_monitorSignals.clear();
    m_monitorSignals.resize(SSMONITOR_ITEM_MAXNUM);

    resetMonitorTable();
}

void SScreenConfigDialog::initMonitorTable()
{
    QStringList tblHeader;
    tblHeader << "En" << "Name" << "MSGID" << "INF" << "";
    ui->tblMonitor->setColumnCount(ScMonitorItem::COL_COUNT);
    ui->tblMonitor->setHorizontalHeaderLabels(tblHeader);
    ui->tblMonitor->setColumnWidth(ScMonitorItem::COL_ENABLE, 30);
    ui->tblMonitor->setColumnWidth(ScMonitorItem::COL_NAME, 160);
    ui->tblMonitor->setColumnWidth(ScMonitorItem::COL_ID, 60);
    ui->tblMonitor->setColumnWidth(ScMonitorItem::COL_INF, 60);

    fillMonitorTable();
}

void SScreenConfigDialog::resetMonitorTable()
{
    //ui->tblMonitor->setRowCount(0);
    ui->tblMonitor->clearContents();
    /*
       for (int row = 0; row < PERIOD_MSG_NUM; row++) {
       resetPMSGTblRow(row);
       }
     */
}

static void addRow(QTableWidget *tableWidget, int colCount)
{
    int row = tableWidget->rowCount();
    tableWidget->insertRow(row);

#define TBL_ADDITEM(r, c, n) \
    QTableWidgetItem *item##n = new QTableWidgetItem;\
    item##n->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);\
    tableWidget->setItem(r, c, item##n);

    for (int col = 0; col < colCount; col++) {
        TBL_ADDITEM(row, col, col);
        //tableWidget->item(row, col)->setBackground(QColor(227,235,242));
    }

    tableWidget->setCurrentItem(tableWidget->item(0, 0));
}

void SScreenConfigDialog::fillMonitorTable()
{
    for (int row = 0; row < SSMONITOR_ITEM_MAXNUM; row++) {
        addRow(ui->tblMonitor, ScMonitorItem::COL_COUNT);
        ScMonitorItem item;
        ui->tblMonitor->item(row, ScMonitorItem::COL_ENABLE)->setCheckState(item.enable?Qt::Checked:Qt::Unchecked);
        ui->tblMonitor->item(row, ScMonitorItem::COL_NAME)->setText(item.alias);
        //ui->tblMonitor->item(row, ScMonitorItem::COL_ID)->setText(Utils::Base::formatHexNum(item.id));
        ui->tblMonitor->item(row, ScMonitorItem::COL_INF)->setText(XCmdFrame::getBusTypeDescriptionByIndex(item.bus));
    }
}

void SScreenConfigDialog::querySScreenMonitorConfig()
{

}

void SScreenConfigDialog::updateMonitorItems()
{
    m_monitorSignals.clear();
    querySScreenMonitorConfig();
}

static inline QByteArray buildCfgCmdGetScMessageAll()
{
    return QByteArrayLiteral("\x08\xF0\x02\xFF");
}

static inline QByteArray buildCfgCmdGetScSignalAll()
{
    return QByteArrayLiteral("\x08\xF0\x12\xFF");
}

static inline QByteArray buildCfgCmdGetScHotkeyAll()
{
    return QByteArrayLiteral("\x08\xF0\x22\xFF");
}

static inline QByteArray buildCfgCmdGetScChkboxAll()
{
    return QByteArrayLiteral("\x08\xF0\x32\xFF");
}

static inline QByteArray buildCfgCmdGetScSliderAll()
{
    return QByteArrayLiteral("\x08\xF0\x42\xFF");
}

static inline QByteArray buildCfgCmdGetScMonitorAll()
{
    return QByteArrayLiteral("\x08\xF0\x82\xFF");
}

void SScreenConfigDialog::querySScreenConfig(QueryFlags flags)
{
    QByteArray raw;

    m_isQueryResponseTimeout = false;

    if (flags & eQuerySSWidgets) {
        raw = buildCfgCmdGetScMessageAll();
        m_pro->sendMsgRaw(raw);
        raw = buildCfgCmdGetScSignalAll();
        m_pro->sendMsgRaw(raw);
        raw = buildCfgCmdGetScHotkeyAll();
        m_pro->sendMsgRaw(raw);
        raw = buildCfgCmdGetScChkboxAll();
        m_pro->sendMsgRaw(raw);
        raw = buildCfgCmdGetScSliderAll();
        m_pro->sendMsgRaw(raw);
    }

    if (flags & eQuerySSMonitor) {
        raw = buildCfgCmdGetScMonitorAll();
        m_pro->sendMsgRaw(raw);
    }

    QTimer::singleShot(2000, this, [=](){
                m_isQueryResponseTimeout = true;
                });

}

void SScreenConfigDialog::handleCmdResponse(const QByteArray &raw)
{
    if (m_isQueryResponseTimeout) {
        return;
    }

    XCmdFrame frame(raw);

#ifndef F_NO_DEBUG
    qDebug() << QObject::tr("RX CMD[%1, %2] RAW = %3").\
        arg(frame.isProtocolCommandFrame()).\
        arg(frame.getCmdType()).\
        arg(Utils::Base::formatByteArray(&raw));
#endif

    if (!frame.isValid() && (!frame.isCommandFrame())) {
        return;
    }

    XCmdFrame::CommandType type = frame.getCmdType();
    if (frame.isProtocolCommandFrame() ||
            (type != XCmdFrame::CMD_CFG_SSCREEN)) {
        // only command relate to bus settings set with command bit
        return;
    }

    int ssType;
    if (-1 == (ssType = frame.parseCmdResponseSScreenType())) {
        return;
    }
    switch ((quint8)ssType) {
    case 0x00: // message
    case 0x02:
//    {
//        int index;
//        quint16 period, delay;
//        quint16 header;
//        QByteArray data;

////        int rc = frame.parseCmdResponseSScreenMsg(&index, &period, &delay, &header, &data);
////        if (rc == -1)
////            break;
//#ifndef F_NO_DEBUG
//        qDebug() << QObject::tr("ssMsg: i=%1, p=%2, d=%3, h=%4, data=%5").\
//                    arg(index).arg(period).arg(delay).arg(header, 0, 16).arg(data.toHex().constData());
//#endif
//        m_messages[index].cycleTime = period;
//        m_messages[index].delayTime = delay;
//        m_messages[index].fullData.clear();
//        m_messages[index].fullData.append(header);   // 50/58
//        m_messages[index].fullData.append(data);     // from msgId ...
//        m_messages[index].bus = XCmdFrame::getBusTypeByProtocolHead(header);
//        if (m_messages[index].bus > BUS_CAN_END) {
//#ifndef F_NO_DEBUG
//            QLOG_ERROR() << tr("A wrong message got with index %1, bus %2").\
//                            arg(index).arg(m_messages[index].bus);
//#endif
//            break;
//        }
//        bool isFD = false;
//        if (IS_BUS_CAN(m_messages[index].bus) && (header & PROTOCOL_ID_BIT_FD)) {
//            isFD = true;
//        }
//        m_messages[index].isFD = isFD;

//        XBusFrame f(m_messages[index].bus, false, false, false, false, data);
//        if (f.isValid()) {
//            m_messages[index].id = f.id();
//            m_messages[index].size = f.dataLen();
//            m_messages[index].data = f.payload();
//        }
//        if (auto pNetwork = DataBaseManager::Instance()->getDbcNetwork(m_messages[index].bus)) {
//            if (pNetwork != NULL) {
//                m_messages[index].pMsg = pNetwork->findMsgByID(m_messages[index].id);
//            }
//        }
//        break;
//    }
    case 0x10: // signal
    case 0x12:
    {
        int index;
        quint8 startBit, bitSize, byteOrder, valueType;
        double factor, offset;
        quint64 minRawValue, maxRawValue;

        int rc = frame.parseCmdResponseSScreenSignal(
                    &index, &startBit, &bitSize, &byteOrder, &valueType,
                    &factor, &offset, &minRawValue, &maxRawValue
                    );
        if (rc == -1)
            break;
#ifndef F_NO_DEBUG
        qDebug() << QObject::tr("ssSig: i=%1, s=%2, z=%3").arg(index).arg(startBit).arg(bitSize);
#endif
        m_signals[index].startBit = startBit;
        m_signals[index].bitSize = bitSize;
        m_signals[index].byteOrder = byteOrder;
        m_signals[index].valueType = valueType;
        m_signals[index].factor = factor;
        m_signals[index].offset = offset;
        m_signals[index].minValue = minRawValue*factor + offset;
        m_signals[index].maxValue = maxRawValue*factor + offset;

        break;
    }
    case 0x20: // hotkey
    case 0x22:
    {
        int index;
        quint8 setDefault, msgIndex, sigIndex, aliasLen;
        QByteArray alias;
        quint64 rawValue;

        int rc = frame.parseCmdResponseSScreenHotkey(
                    &index, &setDefault, &msgIndex, &sigIndex,
                    &aliasLen, &alias, &rawValue
                    );
        if (rc == -1)
            break;
#ifndef F_NO_DEBUG
        qDebug() << QObject::tr("ssHkey: i=%1, msgIndex=%2, sigIndex=%3").\
                    arg(index).arg(msgIndex).arg(sigIndex);
#endif
        m_hotkeys[index].msgIndex = msgIndex;
        m_hotkeys[index].sigIndex = sigIndex;
        m_hotkeys[index].alias = QString::fromStdString(alias.toStdString());
        m_hotkeys[index].rawValue = rawValue;
        m_hotkeys[index].setDefault = setDefault;

        if (m_hotkeyMap.contains(index)) {
            QPushButton *widget = m_hotkeyMap.value(index);
            widget->setText(m_hotkeys[index].alias);
        }

        break;
    }
    case 0x30: // checkbox
    case 0x32:
    {
        int index;
        quint8 setDefault, msgIndex, sigIndex, aliasLen;
        QByteArray alias;
        quint64 rawValueOn, rawValueOff;

        int rc = frame.parseCmdResponseSScreenCheckbox(
                    &index, &setDefault, &msgIndex, &sigIndex,
                    &aliasLen, &alias, &rawValueOn, &rawValueOff
                    );
        if (rc == -1)
            break;
#ifndef F_NO_DEBUG
        qDebug() << QObject::tr("ssCkbox: i=%1, msgIndex=%2, sigIndex=%3").\
                    arg(index).arg(msgIndex).arg(sigIndex);
#endif
        m_chkboxs[index].msgIndex = msgIndex;
        m_chkboxs[index].sigIndex = sigIndex;
        m_chkboxs[index].alias = QString::fromStdString(alias.toStdString());
        m_chkboxs[index].rawValue = rawValueOn;
        m_chkboxs[index].rawValueOff = rawValueOff;
        m_chkboxs[index].setDefault = setDefault;

        if (m_chkboxMap.contains(index)) {
            QPushButton *widget = m_chkboxMap.value(index);
            widget->setText(m_chkboxs[index].alias);
        }
        break;
    }
    case 0x40: // slider
    case 0x42:
    {
        int index;
        quint8 setDefault, msgIndex, sigIndex, aliasLen, scale;
        QByteArray alias;
        quint64 rawValue;

        int rc = frame.parseCmdResponseSScreenSlider(
                    &index, &setDefault, &msgIndex, &sigIndex,
                    &aliasLen, &alias, &scale, &rawValue
                    );
        if (rc == -1)
            break;
#ifndef F_NO_DEBUG
        qDebug() << QObject::tr("ssSler: i=%1, msgIndex=%2, sigIndex=%3").\
                    arg(index).arg(msgIndex).arg(sigIndex);
#endif
        m_sliders[index].msgIndex = msgIndex;
        m_sliders[index].sigIndex = sigIndex;
        m_sliders[index].alias = QString::fromStdString(alias.toStdString());
        m_sliders[index].rawValue = rawValue;
        m_sliders[index].setDefault = setDefault;

        if (m_sliderMap.contains(index)) {
            QPushButton *widget = m_sliderMap.value(index);
            widget->setText(m_sliders[index].alias);
        }
        break;
    }

    case 0x80: // monitor signals
    case 0x82:
    {
        int index;
        quint8 enable, startBit, bitSize, byteOrder, valueType, aliasLen, bus;
        double factor, offset;
        quint32 msgId;
        QByteArray alias;

        int rc = frame.parseCmdResponseSScreenMonitor(
                    &index, &enable, &startBit, &bitSize, &byteOrder, &valueType,
                    &factor, &offset, &msgId, &bus, &aliasLen, &alias
                    );
        if (rc == -1)
            break;
#ifndef F_NO_DEBUG
        qDebug() << QObject::tr("ssMon: i=%1, s=%2, z=%3").arg(index).arg(startBit).arg(bitSize);
#endif
        m_monitorSignals[index].enable = enable;
        m_monitorSignals[index].startBit = startBit;
        m_monitorSignals[index].bitSize = bitSize;
        m_monitorSignals[index].byteOrder = byteOrder;
        m_monitorSignals[index].valueType = valueType;
        m_monitorSignals[index].factor = factor;
        m_monitorSignals[index].offset = offset;
        m_monitorSignals[index].alias = QString::fromStdString(alias.toStdString());
        m_monitorSignals[index].msgId = msgId;
        m_monitorSignals[index].bus = bus;

        break;
    }


    } // switch

}

void SScreenConfigDialog::screenWidgetClicked(int param)
{
    int type = (param&0xFF00)>>8;
    int id = param&0xFF;
#ifndef F_NO_DEBUG
    qDebug() << tr("widget clicked, type = %1, id = %2").arg(type).arg(id);
#endif
    if (!m_sscreenItemDialog) {
        m_sscreenItemDialog = new SScreenItemDialog(m_pro, this);
        m_sscreenItemDialog->setModal(false);

        connect(m_sscreenItemDialog, &SScreenItemDialog::widgetChanged, this, [this]{
            this->initAndShow(eQuerySSWidgets);
        });
    }
    // do init first, then show the dialog
    m_sscreenItemDialog->initShow(type, id);
}


void SScreenConfigDialog::on_pbCancel_clicked()
{
    reject();
}

void SScreenConfigDialog::on_tblMonitor_cellDoubleClicked(int row, int column)
{
    if (!m_sscreenMntItemDialog) {
        m_sscreenMntItemDialog = new SScreenMntItemDialog(m_pro, this);
        m_sscreenMntItemDialog->setModal(false);

        connect(m_sscreenMntItemDialog, &SScreenMntItemDialog::widgetChanged, this, [this]{
            this->initAndShow(eQuerySSMonitor);
        });
    }
    // do init first, then show the dialog
    m_sscreenMntItemDialog->initShow(row);
}
