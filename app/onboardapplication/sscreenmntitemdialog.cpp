#include "sscreenmntitemdialog.h"
#include "ui_sscreenmntitemdialog.h"
#include "sscreenconfigdialog.h"
#include "iproject.h"
//#include "xdialogobjselect.h"
#include "mainwindow.h"
#include "xcmdframe.h"
#include "utils.h"
#include "databasemanager.h"

#include <QMessageBox>

using namespace Vector::DBC;
using namespace Utils;

SScreenMntItemDialog::SScreenMntItemDialog(IProject *pro, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SScreenMntItemDialog)
    , m_pro(pro)
    , m_ssc(dynamic_cast<SScreenConfigDialog *>(parent))
{
    ui->setupUi(this);

    /// @date: 2023.04.24 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font_1;
    font_1.setPixelSize(16);
    font_1.setBold(true);
    ui->grpWidget->setFont(font_1);
    ui->grpSignal->setFont(font_1);
    ui->grpMessage->setFont(font_1);

    QFont font_2;
    font_2.setPixelSize(15);
    font_2.setBold(false);
    ui->label->setFont(font_2);
    ui->label_2->setFont(font_2);
    ui->label_3->setFont(font_2);
    ui->label_4->setFont(font_2);
    ui->label_5->setFont(font_2);
    ui->label_6->setFont(font_2);
    ui->label_9->setFont(font_2);
    ui->label_10->setFont(font_2);
    ui->label_15->setFont(font_2);
    ui->label_16->setFont(font_2);
    ui->label_17->setFont(font_2);
    ui->leAlias->setFont(font_2);
    ui->leSigName->setFont(font_2);
    ui->pbDbcSignal->setFont(font_2);
    ui->leLength->setFont(font_2);
    ui->leStartBit->setFont(font_2);
    ui->leFactor->setFont(font_2);
    ui->cbValueType->setFont(font_2);
    ui->cbByteOrder->setFont(font_2);
    ui->leOffset->setFont(font_2);
    ui->leMsgName->setFont(font_2);
    ui->cbBus->setFont(font_2);
    ui->leMsgId->setFont(font_2);
    ui->pbClear->setFont(font_2);
    ui->pbOk->setFont(font_2);
    ui->pbCancel->setFont(font_2);

}

SScreenMntItemDialog::~SScreenMntItemDialog()
{
    delete ui;
}

static const Signal *getSignalInMsg(quint8 startBit, quint8 bitSize, const Message *pMsg)
{
    if (pMsg == NULL)
        return NULL;

    QMap<QString, Signal>::const_iterator end = pMsg->m_signals.constEnd();
    for (QMap<QString, Signal>::const_iterator ci = pMsg->m_signals.constBegin();
        ci != end;
        ci++) {
        const Signal *pSignal = &ci.value();

        if ((pSignal->startBit == startBit) &&
                (pSignal->bitSize == bitSize)) {
            return pSignal;
        }
    }

    return NULL;
}

void SScreenMntItemDialog::initShow(int id)
{
    m_index = id;

    QVector<ScMonitorItem> *pScMIs = m_ssc->getScMonitorItems();
    m_pScMonitorItem = &(*pScMIs)[m_index];

//    m_pNetwork = DataBaseManager::Instance()->getDbcNetwork(m_pScMonitorItem->bus);
//    if (m_pNetwork) {
//        m_pScMonitorItem->pMsg = m_pNetwork->findMsgByID(m_pScMonitorItem->msgId);
//        m_pScMonitorItem->pSignal = getSignalInMsg(m_pScMonitorItem->startBit,
//                                              m_pScMonitorItem->bitSize,
//                                              m_pScMonitorItem->pMsg);
//    }

//    reloadUI();

    this->adjustSize();
    this->show();
}

void SScreenMntItemDialog::reloadUI()
{
    ui->cbBus->setCurrentIndex((m_pScMonitorItem->bus == BUS_CAN1)?0:1);
    ui->leAlias->setText(m_pScMonitorItem->alias);
    ui->leLength->setText(QString::number(m_pScMonitorItem->bitSize));
    ui->leStartBit->setText(QString::number(m_pScMonitorItem->startBit));
    ui->cbByteOrder->setCurrentIndex((m_pScMonitorItem->byteOrder == 0)?0:1);
    ui->cbValueType->setCurrentIndex((m_pScMonitorItem->valueType == 0)?0:1);
    ui->leFactor->setText(QString::number(m_pScMonitorItem->factor, 'f', 2));
    ui->leOffset->setText(QString::number(m_pScMonitorItem->offset, 'f', 2));

    ui->leMsgName->setText("");
    ui->leSigName->setText("");
    if (m_pScMonitorItem->pMsg) {
        ui->leMsgName->setText(m_pScMonitorItem->pMsg->name);
    }
    if (m_pScMonitorItem->pSignal) {
        ui->leSigName->setText(m_pScMonitorItem->pSignal->name);
    }
    ui->leMsgId->setText(Utils::Base::formatHexNum(m_pScMonitorItem->msgId));
}

void SScreenMntItemDialog::resetUIContent()
{
    ui->cbBus->setCurrentIndex(0);
    ui->leAlias->setText("");
    ui->leLength->setText(QString::number(0));
    ui->leStartBit->setText(QString::number(0));
    ui->cbByteOrder->setCurrentIndex(0);
    ui->cbValueType->setCurrentIndex(0);
    ui->leFactor->setText(QString::number(0));
    ui->leOffset->setText(QString::number(0));

    ui->leMsgName->setText("");
    ui->leSigName->setText("");

    ui->leMsgId->setText(Utils::Base::formatHexNum(0));
}

ScMonitorItem *SScreenMntItemDialog::updateScMonitorItem(
        quint8 index, quint8 enable, quint8 startBit, quint8 bitSize, quint8 byteOrder,
        quint8 valueType, double factor, double offset,
        quint32 msgId, quint8 bus, QString alias
        )
{
    m_pScMonitorItem->alias = alias;
    m_pScMonitorItem->enable = enable;
    m_pScMonitorItem->startBit = startBit;
    m_pScMonitorItem->bitSize = bitSize;
    m_pScMonitorItem->byteOrder = byteOrder;
    m_pScMonitorItem->valueType = valueType;
    m_pScMonitorItem->factor = factor;
    m_pScMonitorItem->offset = offset;
    m_pScMonitorItem->bus = bus;
    m_pScMonitorItem->msgId = msgId;

    QByteArray ba;
    ba = XCmdFrame::buildCfgCmdUpdateScMonitor(index, enable, startBit, bitSize, byteOrder, valueType,
                              factor, offset, msgId, bus, alias);
    m_pro->sendMsgRaw(ba);

    return m_pScMonitorItem;
}

bool SScreenMntItemDialog::ssWidgetSaveSettings()
{
    quint8 enable = false; // TODO

    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    quint8 sigBitSize = ui->leLength->text().toUInt();
    quint8 sigByteOrder = ui->cbByteOrder->currentIndex();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();
    quint8 sigValueType = ui->cbValueType->currentIndex();

    quint32 msgId = Utils::Base::parseStringToNum(ui->leMsgId->text());
    quint8 msgBus = ui->cbBus->currentIndex();

    QString alias = ui->leAlias->text();

    if (alias.isEmpty()||(sigBitSize == 0)||(msgId == 0)) {

        int ret = QMessageBox::warning(NULL,
                    tr("Warning"),
                    tr("The item settings will be erased, are you sure?"),
                    QMessageBox::Yes | QMessageBox::No,
                    QMessageBox::No);

        if (ret != QMessageBox::Yes)
            return false;
    }

    updateScMonitorItem(m_index, enable, sigStartBit, sigBitSize, sigByteOrder, sigValueType,
                        sigFactor, sigOffset, msgId, msgBus, alias);
    return true;
}

void SScreenMntItemDialog::on_pbClear_clicked()
{
    resetUIContent();
}

void SScreenMntItemDialog::on_pbOk_clicked()
{
    bool ok = ssWidgetSaveSettings();
    if (ok) {
        emit widgetChanged();
        accept();
    }
}

void SScreenMntItemDialog::on_pbCancel_clicked()
{
    reject();
}

bool SScreenMntItemDialog::fillFieldsBySignal(QString &sigName, quint32 msgId)
{
//    int currentBusId = m_pro->getMw()->getCurrentBus();
//    Vector::DBC::Network *pNetwork = DataBaseManager::Instance()->getDbcNetwork(currentBusId);

//    if (pNetwork == NULL)
//        return false;

//    Message *pMsg = pNetwork->findMsgByID(msgId);
//    if (pMsg == NULL)
//        return false;

//    Signal *pSignal = pMsg->findSignalByName(sigName);
//    if (pSignal == NULL)
//        return false;

//    ui->leAlias->setText(pSignal->name);
//    ui->leSigName->setText(pSignal->name);
//    ui->leLength->setText(QString::number(pSignal->bitSize));
//    ui->leStartBit->setText(QString::number(pSignal->startBit));
//    ui->cbByteOrder->setCurrentIndex((pSignal->byteOrder == ByteOrder::BigEndian)?0:1);
//    ui->cbValueType->setCurrentIndex((pSignal->valueType == ValueType::Unsigned)?0:1);
//    ui->leFactor->setText(QString::number(pSignal->factor));
//    ui->leOffset->setText(QString::number(pSignal->offset));

//    ui->leMsgName->setText(pMsg->name);
//    ui->leMsgId->setText(Utils::Base::formatHexNum(pMsg->id));

//    return true;
}

void SScreenMntItemDialog::on_pbDbcSignal_clicked()
{
//    if (m_pro->m_dbcsignalSelectDialog->exec()) {
//        QStringList sigNameList;
//        QList<quint32> msgIdList;
//        if (m_pro->m_dbcsignalSelectDialog->getSelectedSignal(sigNameList, msgIdList)) {
//#ifndef F_NO_DEBUG
//            qDebug() << tr("select signal = %1, id = %2").arg(sigNameList[0]).arg(msgIdList[0]);
//#endif
//            fillFieldsBySignal(sigNameList[0], msgIdList[0]);
//        } else {
//            // no signal selected
//#ifndef F_NO_DEBUG
//            qDebug() << tr("no signal selected");
//#endif
//        }
//    }
}

