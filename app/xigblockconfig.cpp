//#include "xigblockconfig.h"
//#include "ui_xigblockconfig.h"
//#include "xdialogobjselect.h"
#include "utils.h"
#include "hexeditdialog.h"

#include <QDebug>
#include <QMessageBox>
/// @date: 2023.08.30 change by name
/// @brief:
using namespace Vector::DBC;

static const QString g_style = \
    "QTableView {\
        padding: 2px;\
        background-color: rgb(220, 220, 220);\
    }\
    QHeaderView::section {\
        border: 1px solid;\
        border-top-color: rgb(255, 255, 255);\
        border-bottom-color: rgb(128, 128, 128);\
        border-left-color: rgb(255, 255, 255);\
        border-right-color: rgb(128, 128, 128);\
    }\
    QTableView::item {\
        color: black;\
        border: 1px solid;\
        border-top-color: rgb(255, 255, 255);\
        border-bottom-color: rgb(128, 128, 128);\
        border-left-color: rgb(255, 255, 255);\
        border-right-color: rgb(128, 128, 128);\
        background-color: rgb(220, 220, 220);\
    }";

#ifndef F_NO_DEBUG
//#include "xtabledebug.h"
#endif

void XIGBlockConfig::tableMessageInitialize(int bus)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->m_tblMessage);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->m_tblMessage->setHorizontalHeader(hv);

    m_modelMessage = new XIGBConfigMsgModel(bus, m_pSendDatas, m_pNetwork, ui->m_tblMessage);
    m_modelMessage->setChnName(m_chnName);
    ui->m_tblMessage->setModel(m_modelMessage);
    connect(m_modelMessage,&XIGBConfigMsgModel::setError,this,&XIGBlockConfig::disError);
    m_delegateMessage = new XIGBMsgDelegate(bus, m_pSendDatas, ui->m_tblMessage);
    ui->m_tblMessage->setItemDelegate(m_delegateMessage);

    //ui->m_tblMessage->verticalHeader()->setVisible(false);
    ui->m_tblMessage->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->m_tblMessage->verticalHeader()->setDefaultSectionSize(24);
    ui->m_tblMessage->horizontalHeader()->setStretchLastSection(true);

    ui->m_tblMessage->resizeColumnToContents(XIGBMsgDelegate::COL_NAME);
    ui->m_tblMessage->resizeColumnToContents(XIGBMsgDelegate::COL_BRS);
    ui->m_tblMessage->resizeColumnToContents(XIGBMsgDelegate::COL_ENABLE);

    for (int i = XIGBMsgDelegate::COL_DATABYTE0; i < XIGBMsgDelegate::COL_END; i++) {
        ui->m_tblMessage->setColumnWidth(i, 32);
    }
    ui->m_tblMessage->resizeColumnToContents(XIGBMsgDelegate::COL_COMMENT);
}

void XIGBlockConfig::tableSignalInitialize(int bus)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->m_tblSignal);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->m_tblSignal->setHorizontalHeader(hvSignal);

    m_modelSignal = new XIGBConfigSignalModel(bus, m_pSendDatas, m_pNetwork, ui->m_tblSignal);
    ui->m_tblSignal->setModel(m_modelSignal);
    qInfo()<<"m_modelSignal row:"<<m_modelSignal->rowCount();

    m_delegateSignal = new XIGBSignalDelegate(bus, m_pSendDatas, ui->m_tblSignal);
    ui->m_tblSignal->setItemDelegate(m_delegateSignal);

    //ui->m_tblSignal->verticalHeader()->setVisible(false);
    ui->m_tblSignal->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->m_tblSignal->verticalHeader()->setDefaultSectionSize(24);
    ui->m_tblSignal->horizontalHeader()->setStretchLastSection(true);

    //ui->m_tblSignal->resizeColumnsToContents();
    ui->m_tblSignal->setColumnWidth(XIGBSignalDelegate::COL_DEC, 25);
    ui->m_tblSignal->setColumnWidth(XIGBSignalDelegate::COL_INC, 25);
    ui->m_tblSignal->setColumnWidth(XIGBSignalDelegate::COL_ENABLE, 48);
    ui->m_tblSignal->resizeColumnToContents (XIGBSignalDelegate::COL_NAME);
}

XIGBlockConfig::XIGBlockConfig(IProject *pro, XBlock *block, const QString &chnName, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::XIGBlockConfig),
    m_pNetwork(Q_NULLPTR),
    m_chnName(chnName)
{
    //int col = 0;
    qInfo()<<"XIGBlockConfig Build!";
    Q_ASSERT(pro != NULL);
    m_pro = pro;
    Q_ASSERT(block != NULL);
    m_block = block;
    m_bus = m_block->bus();
    if (DataBaseManager::Instance()->getDbcHandler(m_bus)) {
        m_pNetwork = DataBaseManager::Instance()->getDbcHandler(m_bus)->network();
    }

    m_pSendDatas = block->getSendDataCyclicRef();//wj

    ui->setupUi(this);

    Qt::WindowFlags flags = Qt::Dialog;
    flags |= (Qt::WindowMinimizeButtonHint|Qt::WindowMaximizeButtonHint|Qt::WindowCloseButtonHint);
    setWindowFlags(flags);

    ui->m_toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    ui->m_toolBar->setIconSize(QSize(size, size));

    ui->m_btnGpWidget->setVisible(false);

    this->setStyleSheet(g_style);
    ui->m_splMain->setStretchFactor(0, 1);
    ui->m_splMain->setStretchFactor(1, 1);

    tableMessageInitialize(m_bus);
    tableSignalInitialize(m_bus);
     connect(m_block,&XBlock::sendDataStateChage,this,
            [&](){
                m_modelMessage->refresh();
            });
    QObject::connect(ui->m_tblMessage->selectionModel(), &QItemSelectionModel::selectionChanged,
        m_modelMessage, &XIGBConfigMsgModel::slotResetSignals);
    QObject::connect(m_modelMessage, &XIGBConfigMsgModel::activeMsgIdxChanged,
        m_modelSignal, &XIGBConfigSignalModel::activeMsgIdxChanged);
    QObject::connect(m_modelMessage, &QAbstractItemModel::dataChanged,
        this, &XIGBlockConfig::msgTableDataChanged);
    QObject::connect(m_modelSignal, &QAbstractItemModel::dataChanged,
        this, &XIGBlockConfig::signalTableDataChanged);

    if (m_pSendDatas && m_pSendDatas->count()) {
        m_modelMessage->changeActiveMsgIdx(0);
    }
    setWindowTitle(QStringLiteral("IG"));

}

XIGBlockConfig::~XIGBlockConfig()
{
    delete ui;
}

void XIGBlockConfig::msgTableMsgDataChanged(int row)
{
    // any data changed we should update the signal table
    const QByteArray &ba = m_pSendDatas->at(row).data();
    QList<Modifier> &modifiers = (*m_pSendDatas)[row].m_modifiers;
    for (int i = 0; i < modifiers.count(); i++) {
        const Vector::DBC::Signal *pSignal = modifiers.at(i).m_xDbSignal.getDbcSignalPtr();
        if (pSignal) {
            double v;
            pSignal->processAsDouble((uint8_t *)ba.data(), v);
            modifiers[i].m_phyValue = v;
            modifiers[i].m_rawValue = pSignal->physicalToRawValue(modifiers[i].m_phyValue);
            // update signal table row
            m_modelSignal->rowChanged(i);
        }
    }
}

XIGBConfigMsgModel *XIGBlockConfig::getModelMessage() const
{
    return m_modelMessage;
}

void XIGBlockConfig::showNormal()
{
    if(rect.isNull())
    {
        QWidget::showNormal();
        rect=geometry();
        return;
    }
    setGeometry(rect);
    QWidget::showNormal();
}

void XIGBlockConfig::disError(const QString &error)
{
    QMessageBox::information(this,"error",error);
}

void XIGBlockConfig::msgTableDataChanged(const QModelIndex &topLeft,
    const QModelIndex &bottomRight)
{
    if ((!topLeft.isValid()) || (!bottomRight.isValid()))
        return;

#ifndef F_NO_DEBUG
    qDebug() << QObject::tr("msgTableDataChanged row = %1, column = %2").arg(topLeft.row()).arg(topLeft.column());
#endif
    int row = topLeft.row();
    int colStart = topLeft.column();
    int colEnd = bottomRight.column();

    for (int column = colStart; column <= colEnd; column++) {
        switch (column) {
            case XIGBMsgDelegate::COL_ID:
            {
                QModelIndex index = topLeft.sibling(row, column);

                if (index.isValid()) {
                    quint32 id = Utils::Base::parseHexStringToNum(index.data());

                        m_modelMessage->resetSendDataById(row, id);
                        m_modelMessage->changeActiveMsgIdx(row);
                }
                break;
            }
            case XIGBMsgDelegate::COL_ENABLE:
            {
                QModelIndex index = topLeft.sibling(row, column);

                if (index.isValid()) {
                    quint32 enable = index.data(Qt::CheckStateRole).toInt();
#ifndef F_NO_DEBUG
                    //qDebug() << QObject::tr("enable = %1").arg(enable);
#endif
//					if (!m_pSendDatas->at(row).cycleTime()
//						&& enable) {
//						QTimer::singleShot(100, this, [=](){
//							m_modelMessage->resetSendDataState(row);
//							m_modelMessage->rowChanged(row);
//							});
//					}
                }
                break; //???
            }
            case XIGBMsgDelegate::COL_DATABYTE0:
            case XIGBMsgDelegate::COL_DATABYTE1:
            case XIGBMsgDelegate::COL_DATABYTE2:
            case XIGBMsgDelegate::COL_DATABYTE3:
            case XIGBMsgDelegate::COL_DATABYTE4:
            case XIGBMsgDelegate::COL_DATABYTE5:
            case XIGBMsgDelegate::COL_DATABYTE6:
            case XIGBMsgDelegate::COL_DATABYTE7:
            {
#ifndef F_NO_DEBUG
                //qDebug() << QObject::tr("msg data changed");
#endif
                msgTableMsgDataChanged(row);
            }
        }
    }
}

void XIGBlockConfig::signalTableDataChanged(const QModelIndex &topLeft,
    const QModelIndex &bottomRight)
{
    if ((!topLeft.isValid()) || (!bottomRight.isValid()))
        return;

#ifndef F_NO_DEBUG
    //qDebug() << QObject::tr("signalTableDataChanged row = %1, column = %2").arg(topLeft.row()).arg(topLeft.column());
#endif
    int row = topLeft.row();
    int colStart = topLeft.column();
    int colEnd = bottomRight.column();

    for (int column = colStart; column <= colEnd; column++) {
        switch (column) {
            case XIGBSignalDelegate::COL_RAWVALUE:
            {
#ifndef F_NO_DEBUG
                qDebug() << QObject::tr("raw value changed");
#endif
                QModelIndex index = topLeft.sibling(row, column);
                int n = m_modelMessage->getActiveMsgIdx();
                if (index.isValid() && (n != -1)) {
                    const QByteArray &ba = (*m_pSendDatas)[n].data();
                    QList<Modifier> &modifiers = (*m_pSendDatas)[n].m_modifiers;
                    if (modifiers.count()-1 < row)
                        break;
                    const Vector::DBC::Signal *pSignal = modifiers.at(row).m_xDbSignal.getDbcSignalPtr();
                    if (pSignal) {
                        pSignal->encode((uint8_t *)ba.data(), modifiers.at(row).m_rawValue);
                        // update msg table row
                        m_modelMessage->rowChanged(row);
                    }
                }
                break;
            }
            case XIGBSignalDelegate::COL_PHYVALUE:
            {
#ifndef F_NO_DEBUG
                //qDebug() << QObject::tr("phy value changed");
#endif

                QModelIndex index = topLeft.sibling(row, column);
                int n = m_modelMessage->getActiveMsgIdx();
                if (index.isValid() && (n != -1)) {
                    const QByteArray &ba = (*m_pSendDatas)[n].data();
                    QList<Modifier> &modifiers = (*m_pSendDatas)[n].m_modifiers;
                    if (modifiers.count()-1 < row)
                        break;
                    const Vector::DBC::Signal *pSignal = modifiers.at(row).m_xDbSignal.getDbcSignalPtr();
                    if (pSignal) {
                        pSignal->encode((uint8_t *)ba.data(), modifiers.at(row).m_rawValue);
                        // update msg table row
                        m_modelMessage->rowChanged(row);
                    }
                }
                break;
            }
        }
    }
}



void XIGBlockConfig::on_m_tblMessage_doubleClicked(const QModelIndex &index)
{
    switch (index.column()) {
    case XIGBMsgDelegate::COL_ID:
    {
        if (m_pSendDatas->count() == index.row()) {
            // append blank row for temp editing
            m_modelMessage->appendSendDataByMsgId(0);
        }
        break;
    }
    case XIGBMsgDelegate::COL_NAME:
    {
        if (m_pSendDatas->count() < index.row())
            break;
        if (!IS_BUS_CAN(m_bus)) {
            break;
        }

//        m_pro->m_dbcmsgSelectDialog->setChannel(m_chnName);
        if (m_pro->m_dbcmsgSelectDialog->exec()) {
            QString msgName;
            quint32 msgId;

            if (m_pro->m_dbcmsgSelectDialog->getSelectedMessage(msgName, msgId)) {
#ifndef F_NO_DEBUG
                //qDebug() << QObject::tr("msg %1 selected, id = %2").arg(msgName).arg(msgId, 4, 16, QChar('0'));
#endif
                if (m_pSendDatas->count() == index.row()) {
                    // a new message will be insert
                    m_modelMessage->appendSendDataByMsgId(msgId);
                } else {
                    // modify the exit message
                    m_modelMessage->replaceSendDataByMsgId(index.row(), msgId);
                }

                ui->m_tblMessage->resizeColumnToContents(XIGBMsgDelegate::COL_NAME);
            }
        }

        break;
    }
    case XIGBMsgDelegate::COL_DATAEDIT:
    {
        if (m_pSendDatas->count() <= index.row())
            break;

        HexEditDialog dialog(&(*m_pSendDatas)[index.row()].data(), this);
        dialog.exec();
        msgTableMsgDataChanged(index.row());

        break;
    }
    }
}

void XIGBlockConfig::on_m_tblMessage_entered(const QModelIndex &/*index*/)
{

}

void XIGBlockConfig::on_m_tblMessage_activated(const QModelIndex &/*index*/)
{

}

void XIGBlockConfig::on_actionDelete_triggered()
{
    int n = m_modelMessage->getActiveMsgIdx();
    m_modelMessage->removeRow(n);
}

void XIGBlockConfig::on_actionLayout_triggered()
{
    QRect vporig, vpnew;

    ui->m_tblMessage->setVisible(false);
    vporig = ui->m_tblMessage->viewport()->geometry();
    vpnew = vporig;
    vpnew.setWidth(std::numeric_limits<int>::max());
    ui->m_tblMessage->viewport()->setGeometry(vpnew);
    ui->m_tblMessage->resizeColumnsToContents();
    ui->m_tblMessage->resizeRowsToContents();
    ui->m_tblMessage->viewport()->setGeometry(vporig);
    ui->m_tblMessage->setVisible(true);

    ui->m_tblSignal->setVisible(false);
    vporig = ui->m_tblSignal->viewport()->geometry();
    vpnew = vporig;
    vpnew.setWidth(std::numeric_limits<int>::max());
    ui->m_tblSignal->viewport()->setGeometry(vpnew);
    ui->m_tblSignal->resizeColumnsToContents();
    ui->m_tblSignal->resizeRowsToContents();
    ui->m_tblSignal->viewport()->setGeometry(vporig);
    ui->m_tblSignal->setVisible(true);

    //QTimer::singleShot(0, this, [=](){resize(minimumSizeHint());});
}

void XIGBlockConfig::on_actionClone_triggered()
{
    int n = m_modelMessage->getActiveMsgIdx();
    m_modelMessage->insertRow(n);
}

void XIGBlockConfig::on_actionEnableAll_triggered()
{
    m_modelMessage->enableAllMessages(true);
}

void XIGBlockConfig::on_actionDisableAll_triggered()
{
    m_modelMessage->enableAllMessages(false);
}



void XIGBlockConfig::on_m_tblMessage_pressed(const QModelIndex &index)
{

}


void XIGBlockConfig::on_m_tblMessage_clicked(const QModelIndex &index)
{

}

