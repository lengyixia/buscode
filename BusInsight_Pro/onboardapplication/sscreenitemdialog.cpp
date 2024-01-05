#include "sscreenitemdialog.h"
#include "ui_sscreenitemdialog.h"
#include "sscreenconfigdialog.h"
#include "iproject.h"
//#include "xdialogobjselect.h"
#include "mainwindow.h"
#include "utils.h"
#include "xbusframe.h"
#include "xcmdframe.h"
#include "databasemanager.h"

#include <QDebug>
#include <QMessageBox>

using namespace Vector::DBC;
using namespace Utils;

#include <QDoubleValidator>
class MyDoubleValidator : public QDoubleValidator
{
public:
    MyDoubleValidator(double bottom, double top, int decimals, QObject *parent = 0)
        :QDoubleValidator( bottom, top, decimals, parent) {}

    QValidator::State validate(QString &input, int &pos) const
    {
        /*
         * Original Qt Documentation:
         * ---------
         * QDoubleValidator::validate()
         * Returns Intermediate if input contains a double that is
         * outside the range or is in the wrong format; e.g. with too many
         * digits after the decimal point or is empty.
         * ---------
         * Problem: Not what the user expects.
         * Example: Range 0.0-10.0 with 1 digit (QDoubleValidator( 0, 10, 1, parent ) ):
         * QDoubleValidator::validate() reports intermediate for "10.3".
         * However we expect invalid instead and QLineEdit to decline input.
         * Fix this by overloading the validate() operator.
         */
        const QValidator::State origState = QDoubleValidator::validate( input, pos );
        if( ( origState == QValidator::Intermediate ) && ( input.toDouble() > top() ) )
        {
            return QValidator::Invalid;
        }
        else
        {
            return origState;
        }
    }
};

SScreenItemDialog::SScreenItemDialog(IProject *pro, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SScreenItemDialog),
    m_pro(pro),
    m_ssc(dynamic_cast<SScreenConfigDialog *>(parent))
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
    ui->label_7->setFont(font_2);
    ui->label_8->setFont(font_2);
    ui->label_9->setFont(font_2);
    ui->label_10->setFont(font_2);
    ui->label_11->setFont(font_2);
    ui->label_12->setFont(font_2);
    ui->label_13->setFont(font_2);
    ui->label_14->setFont(font_2);
    ui->label_15->setFont(font_2);
    ui->label_16->setFont(font_2);
    ui->label_17->setFont(font_2);
    ui->hotkey_lblValue->setFont(font_2);
    ui->hotkey_cbValue->setFont(font_2);
    ui->hotkey_ckValue->setFont(font_2);
    ui->chkbox_cbOffValue->setFont(font_2);
    ui->chkbox_cbOnValue->setFont(font_2);
    ui->chkbox_ckOffValue->setFont(font_2);
    ui->chkbox_ckOnValue->setFont(font_2);
    ui->chkbox_lblOffValue->setFont(font_2);
    ui->chkbox_lblOnValue->setFont(font_2);
    ui->leSigName->setFont(font_2);
    ui->leLength->setFont(font_2);
    ui->leStartBit->setFont(font_2);
    ui->leFactor->setFont(font_2);
    ui->leMin->setFont(font_2);
    ui->pbDbcSignal->setFont(font_2);
    ui->cbValueType->setFont(font_2);
    ui->cbByteOrder->setFont(font_2);
    ui->leOffset->setFont(font_2);
    ui->leMax->setFont(font_2);
    ui->leMsgName->setFont(font_2);
    ui->cbBus->setFont(font_2);
    ui->leMsgId->setFont(font_2);
    ui->leMsgCycleTime->setFont(font_2);
    ui->leMsgRawData->setFont(font_2);
    ui->cbFormat->setFont(font_2);
    ui->spMsgDlc->setFont(font_2);
    ui->leMsgDelayTime->setFont(font_2);
    ui->pbClear->setFont(font_2);
    ui->pbOk->setFont(font_2);
    ui->pbCancel->setFont(font_2);

    QObjectList widgetList = ui->grpWidget->children();
    foreach (auto w, widgetList) {
        if (w->objectName().contains("hotkey")) {
            //qDebug() << w->objectName();
            m_listWidgetHotkey.append(dynamic_cast<QWidget *>(w));
        } else if (w->objectName().contains("chkbox")) {
            //qDebug() << w->objectName();
            m_listWidgetChkbox.append(dynamic_cast<QWidget *>(w));
        } else if (w->objectName().contains("slider")) {
            //qDebug() << w->objectName();
            m_listWidgetSlider.append(dynamic_cast<QWidget *>(w));
        }
    }

    connect(ui->hotkey_cbValue->lineEdit(), &QLineEdit::textEdited,
            this, &SScreenItemDialog::hotkey_cbValue_textEdited);
    connect(ui->hotkey_cbValue,
            static_cast<void (QComboBox::*)(const QString &)>(&QComboBox::currentIndexChanged),
            this, &SScreenItemDialog::hotkey_cbValue_textEdited);
    connect(ui->chkbox_cbOnValue->lineEdit(), &QLineEdit::textEdited,
            this, &SScreenItemDialog::chkbox_cbOnValue_textEdited);
    connect(ui->chkbox_cbOnValue,
            static_cast<void (QComboBox::*)(const QString &)>(&QComboBox::currentIndexChanged),
            this, &SScreenItemDialog::chkbox_cbOnValue_textEdited);
    connect(ui->chkbox_cbOffValue->lineEdit(), &QLineEdit::textEdited,
            this, &SScreenItemDialog::chkbox_cbOffValue_textEdited);
    connect(ui->chkbox_cbOffValue,
            static_cast<void (QComboBox::*)(const QString &)>(&QComboBox::currentIndexChanged),
            this, &SScreenItemDialog::chkbox_cbOffValue_textEdited);

}

static double r2p(quint64 rawValue, double factor, double offset)
{
    /* physicalValue = rawValue * factor + offset */
    return (rawValue * factor + offset);
}

static quint64 p2r(double phyValue, double factor, double offset)
{
    /* safety check */
    if (factor == 0)
        return 0;

    double rawValue = (phyValue - offset) / factor;
    return rawValue;
}

static void encodeSigValue(QByteArray &ba, quint64 rawValue, quint8 byteOrder,
                quint8 startBit, quint8 bitSize)
{
    quint8 *msgData = (quint8 *)(ba.data());
    unsigned int size = bitSize;

    /* copy bits */
    if (byteOrder == 0) {
        /* start with MSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                msgData[srcBit/8] |= (1<<(srcBit%8));
            } else {
                msgData[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = 0;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                msgData[srcBit/8] |= (1<<(srcBit%8));
            } else {
                msgData[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }
}

static quint64 decodeSigValue(QByteArray &ba, quint8 byteOrder,
                quint8 startBit, quint8 bitSize, quint8 valueType)
{
    const quint8 *msgData = (const quint8 *)(ba.data());
    quint64 retVal = 0;
    quint16 size = bitSize;

    /* copy bits */
    if (byteOrder == 0) {
        /* start with MSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            /* copy bit */
            if (msgData[srcBit/8] & (1<<(srcBit%8))) {
                retVal |= (1ULL<<dstBit);
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = 0;
        while(size > 0) {
            /* copy bit */
            if (msgData[srcBit/8] & (1<<(srcBit%8))) {
                retVal |= (1ULL<<dstBit);
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }

    /* if signed, then fill all bits above MSB with 1 */
    if (valueType != 0) { /* signed */
        quint64 msb = (retVal >> (size - 1)) & 1;
        if (msb) {
            for (unsigned int i = size; i < 8*sizeof(retVal); ++i) {
                retVal |= (1ULL<<i);
            }
        }
    }

    return retVal;
}

void SScreenItemDialog::reloadUI(int type, int id)
{
    ScSignal emptyScSignal, *pScSignal = m_pScSignal;
    ScMessage emptyScMsg, *pScMsg = m_pScMsg;

    //if (m_pScWidget->alias.isEmpty()) {
    //    pScSignal = &emptyScSignal;
    //    pScMsg = &emptyScMsg;
    //}
    ui->cbBus->setCurrentIndex((pScMsg->bus == BUS_CAN1)?0:1);
    ui->cbFormat->setCurrentIndex((pScMsg->isFD)?1:0);
    ui->leAlias->setText(m_pScWidget->alias);
    ui->leLength->setText(QString::number(pScSignal->bitSize));
    ui->leStartBit->setText(QString::number(pScSignal->startBit));
    ui->cbByteOrder->setCurrentIndex((pScSignal->byteOrder == 0)?0:1);
    ui->cbValueType->setCurrentIndex((pScSignal->valueType == 0)?0:1);
    ui->leFactor->setText(QString::number(pScSignal->factor, 'f', 2));
    ui->leOffset->setText(QString::number(pScSignal->offset, 'f', 2));
    ui->leMin->setText(QString::number(pScSignal->minValue, 'f', 2));
    ui->leMax->setText(QString::number(pScSignal->maxValue, 'f', 2));

    if ((m_type == SSWidgetHotkey) || (m_type == SSWidgetSlider)) {
        ui->hotkey_ckValue->setChecked(m_pScWidget->setDefault?true:false);
        initComboBoxValue(ui->hotkey_cbValue, QString::number(m_pScWidget->phyValue, 'f', 2),
                          m_pScSignal->pSignal);
    } else { // SSWidgetCheckbox
        ui->chkbox_ckOffValue->setChecked(
                    (m_pScWidget->setDefault==ScWidget::DefaultOff)?true:false);
        ui->chkbox_ckOnValue->setChecked(
                    (m_pScWidget->setDefault==ScWidget::DefaultOn)?true:false);
        initComboBoxValue(ui->chkbox_cbOffValue, QString::number(m_pScWidget->phyValueOff, 'f', 2),
                          m_pScSignal->pSignal);
        initComboBoxValue(ui->chkbox_cbOnValue, QString::number(m_pScWidget->phyValue, 'f', 2),
                          m_pScSignal->pSignal);
    }

    ui->leMsgName->setText("");
    ui->leSigName->setText("");
    if (pScMsg->pMsg) {
        ui->leMsgName->setText(pScMsg->pMsg->name);
    }
    if (pScSignal->pSignal) {
        ui->leSigName->setText(pScSignal->pSignal->name);
    }
    ui->leMsgId->setText(Utils::Base::formatHexNum(pScMsg->id));
    ui->spMsgDlc->setValue(pScMsg->size);
    ui->leMsgRawData->setText(Utils::Base::formatByteArray(&pScMsg->data));
    ui->leMsgCycleTime->setText(QString::number(pScMsg->cycleTime));
    ui->leMsgDelayTime->setText(QString::number(pScMsg->delayTime));
}

const Signal *SScreenItemDialog::getSignalInMsg(quint8 startBit, quint8 bitSize, const Message *pMsg)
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

void SScreenItemDialog::initShow(int type, int id)
{
    m_type = type;
    m_index = id;

    QVector<ScWidget> *pScWidgets = getCurrentWidgets();
    m_pScWidget = &(*pScWidgets)[m_index];
    quint8 sigIndex = m_pScWidget->sigIndex;
    quint8 msgIndex = m_pScWidget->msgIndex;
    if (m_pScWidget->sigIndex == SC_INVALID_INDEX) {
        getFreeScSignal(&sigIndex);
    }
    if (m_pScWidget->msgIndex == SC_INVALID_INDEX) {
        getFreeScMessage(&msgIndex);
    }
    m_pScSignal = &(*m_ssc->getScSignals())[sigIndex];
    m_pScMsg = &(*m_ssc->getScMessages())[msgIndex];
    Q_ASSERT(NULL != m_pScSignal);
    Q_ASSERT(NULL != m_pScMsg);
//    m_pNetwork = DataBaseManager::Instance()->getDbcNetwork(m_pScMsg->bus);
//    if (m_pNetwork) {
//        m_pScMsg->pMsg = m_pNetwork->findMsgByID(m_pScMsg->id);
//        m_pScSignal->pSignal = getSignalInMsg(m_pScSignal->startBit,
//                                              m_pScSignal->bitSize,
//                                              m_pScMsg->pMsg);
//    }
    m_pScWidget->phyValue = r2p(m_pScWidget->rawValue, m_pScSignal->factor,
                                m_pScSignal->offset);

#define SHOW_WIDGETS(l) foreach (auto w, l) {w->show();}
#define HIDE_WIDGETS(l) foreach (auto w, l) {w->hide();}
    switch (m_type) {
    case SSWidgetHotkey:
        SHOW_WIDGETS(m_listWidgetHotkey);
        HIDE_WIDGETS(m_listWidgetChkbox);
        HIDE_WIDGETS(m_listWidgetSlider);
        break;
    case SSWidgetCheckBox:
        HIDE_WIDGETS(m_listWidgetHotkey);
        SHOW_WIDGETS(m_listWidgetChkbox);
        HIDE_WIDGETS(m_listWidgetSlider);
        m_pScWidget->phyValueOff = r2p(m_pScWidget->rawValueOff, m_pScSignal->factor,
                                    m_pScSignal->offset);
        break;
    case SSWidgetSlider:
        SHOW_WIDGETS(m_listWidgetHotkey);
        HIDE_WIDGETS(m_listWidgetChkbox);
        HIDE_WIDGETS(m_listWidgetSlider);
        break;
    }

    reloadUI(type, id);
    this->adjustSize();
    this->show();
}

SScreenItemDialog::~SScreenItemDialog()
{
    delete ui;
}

inline bool SScreenItemDialog::isDbExist() const
{
//    int bus = m_pro->getMw()->getCurrentBus();
//    if (NULL == DataBaseManager::Instance()->getDbcNetwork(bus)) {
//        return false;
//    }
//    return true;
}

QByteArray SScreenItemDialog::getMsgDefaultData(quint32 msgId, int dataLen, Vector::DBC::Network *pNetwork)
{
    QByteArray ba(dataLen, 0);

    if (pNetwork != NULL) {
        Vector::DBC::Message *pMsg = pNetwork->findMsgByID(msgId);
        if (pMsg != NULL) {
            QMap<QString, Signal>::const_iterator end = pMsg->m_signals.constEnd();
            for (QMap<QString, Signal>::const_iterator ci = pMsg->m_signals.constBegin();
                    ci != end;
                    ci++) {
                const Signal *pSignal = &ci.value();
                double rawValue = DBCHelper::getDefaultSignalValue(pSignal, pNetwork, NULL);
                pSignal->encode((uint8_t *)ba.data(), rawValue);
            }
        }
    }

    return ba;
}

double SScreenItemDialog::getSigDefaultValue(quint32 msgId, int dataLen, quint8 startBit,
                                             double sigFactor, double sigOffset,
                                             Vector::DBC::Network *pNetwork)
{
    if (pNetwork != NULL) {
        Vector::DBC::Message *pMsg = pNetwork->findMsgByID(msgId);
        if (pMsg != NULL) {
            QMap<QString, Signal>::const_iterator end = pMsg->m_signals.constEnd();
            for (QMap<QString, Signal>::const_iterator ci = pMsg->m_signals.constBegin();
                    ci != end;
                    ci++) {
                const Signal *pSignal = &ci.value();
                if (pSignal->startBit == startBit) {
                    double rawValue = DBCHelper::getDefaultSignalValue(pSignal, pNetwork, NULL);
                    return pSignal->rawToPhysicalValue(rawValue);
                }
            }
        }
    }

    quint64 rawValue = 0;
    return r2p(rawValue, sigFactor, sigOffset);;
}

QVector<ScWidget> *SScreenItemDialog::getCurrentWidgets()
{
    if (m_type == SSWidgetHotkey) {
        return m_ssc->getHotkeys();
    } else if (m_type == SSWidgetCheckBox) {
        return m_ssc->getChkboxs();
    } else {
        return m_ssc->getSliders();
    }
}

static QByteArray buildMsgFullData(quint8 bus, quint32 id, const QByteArray &data, bool isFD)
{
    QByteArray ba;

//    quint8 header = XBusFrame::getBusTypeValue(bus);
    quint8 tmpid = 0,instance = 0;
//    XBusFrame::getIdAndInstanceByIndex(bus,tmpid,instance);
//    if (isFD) {
//        header |= PROTOCOL_ID_BIT_FD;
//    }
//    ba.append(header);
    ba.append(tmpid);
    ba.append(instance);
    ba.append(XBusFrame::buildIdArray(id, bus));
    ba.append(data);
    return ba;
}

// lower machine update serial screen signal
void SScreenItemDialog::lmUpdateScSignal(quint8 index, quint8 startBit, quint8 bitSize, quint8 byteOrder,
                                         quint8 valueType, double factor, double offset,
                                         quint64 minRawValue, quint64 maxRawValue)
{
    QByteArray ba;
    ba = XCmdFrame::buildCfgCmdUpdateScSignal(index, startBit, bitSize, byteOrder, valueType,
                              factor, offset, minRawValue, maxRawValue);
    m_pro->sendMsgRaw(ba);
}

// lower machine update serial screen signal
void SScreenItemDialog::lmDeleteScSignal(quint8 index)
{
    QByteArray ba;
    ba = XCmdFrame::buildCfgCmdDeleteScSignal(index);
    m_pro->sendMsgRaw(ba);
}

void SScreenItemDialog::lmUpdateScMessage(quint8 index, quint16 cycleTime,
                                          quint16 delayTime, QByteArray &data)
{
    QByteArray ba;
    ba = XCmdFrame::buildCfgCmdUpdateScMessage(index, cycleTime, delayTime, data);
    m_pro->sendMsgRaw(ba);
}

void SScreenItemDialog::lmDeleteScMessage(quint8 index)
{
    QByteArray ba;
    ba = XCmdFrame::buildCfgCmdDeleteScMessage(index);
    m_pro->sendMsgRaw(ba);
}

void SScreenItemDialog::lmUpdateScHotkey(
        quint8 index, QString alias, quint8 sigIndex, quint8 msgIndex,
        quint64 rawValue, quint8 setDefault
        )
{
    QByteArray ba;
    const int maxAliasLength = 9;

    ba = XCmdFrame::buildCfgCmdUpdateScHotkey(
                index, setDefault, msgIndex, sigIndex, alias.left(maxAliasLength), rawValue
                );
    m_pro->sendMsgRaw(ba);
}

void SScreenItemDialog::lmUpdateScChkbox(
        quint8 index, QString alias, quint8 sigIndex, quint8 msgIndex,
        quint64 rawValue, quint8 setDefault, quint64 rawValueOff
        )
{
    QByteArray ba;
    const int maxAliasLength = 10;

    ba = XCmdFrame::buildCfgCmdUpdateScChkbox(
                index, setDefault, msgIndex, sigIndex, alias.left(maxAliasLength), rawValue, rawValueOff
                );
    m_pro->sendMsgRaw(ba);
}

void SScreenItemDialog::lmUpdateScSlider(
        quint8 index, QString alias, quint8 sigIndex, quint8 msgIndex,
        quint64 rawValue, quint8 setDefault, quint8 scale
        )
{
    QByteArray ba;
    const int maxAliasLength = 20;

    ba = XCmdFrame::buildCfgCmdUpdateScSlider(
                index, setDefault, msgIndex, sigIndex, alias.left(maxAliasLength), scale, rawValue
                );
    m_pro->sendMsgRaw(ba);
}

ScSignal *SScreenItemDialog::getFreeScSignal(quint8 *index)
{
    QVector<ScSignal> &ScSignals = *m_ssc->getScSignals();

    for (quint8 i = 0; i < ScSignals.size(); i++) {
        ScSignal *pScSignal = &ScSignals[i];
        if (!pScSignal->isValid()) {
            if (index) *index = i;
            return pScSignal;
        }
    }
    // we should never go here
    Q_ASSERT(!"Code should not come here");
    return NULL;
}

ScSignal *SScreenItemDialog::getScSignal(quint8 startBit, quint8 bitSize, quint8 *index)
{
    QVector<ScSignal> &ScSignals = *m_ssc->getScSignals();

    for (quint8 i = 0; i < ScSignals.size(); i++) {
        ScSignal *pScSignal = &ScSignals[i];
        if (pScSignal->isValid() &&
                (pScSignal->startBit == startBit) &&
                (pScSignal->bitSize == bitSize)) {
            if (index) *index = i;
            return pScSignal;
        }
    }

    return NULL;
}

ScSignal *SScreenItemDialog::updateScSignal(quint8 index, quint8 startBit, quint8 bitSize, quint8 byteOrder,
                                            quint8 valueType, double factor, double offset,
                                            double minValue, double maxValue)
{

    QVector<ScSignal> &ScSignals = *m_ssc->getScSignals();
    ScSignal *pScSignal = &ScSignals[index];

    pScSignal->startBit = startBit;
    pScSignal->bitSize = bitSize;
    pScSignal->byteOrder = byteOrder;
    pScSignal->valueType = valueType;
    pScSignal->factor = factor;
    pScSignal->offset = offset;
    pScSignal->minValue = minValue;
    pScSignal->maxValue = maxValue;
    quint32 minRawValue = p2r(minValue, factor, offset);
    quint32 maxRawValue = p2r(maxValue, factor, offset);

    lmUpdateScSignal(index, startBit, bitSize, byteOrder, valueType,
                     factor, offset, minRawValue, maxRawValue);

    return pScSignal;
}

ScSignal *SScreenItemDialog::addScSignal(quint8 *index, quint8 startBit, quint8 bitSize, quint8 byteOrder,
                                         quint8 valueType, double factor, double offset,
                                         double minValue, double maxValue)
{
    ScSignal *pScSignal = getFreeScSignal(index);
    updateScSignal(*index, startBit, bitSize, byteOrder, valueType, factor, offset, minValue, maxValue);

    return pScSignal;
}

bool SScreenItemDialog::isScSignalReferenced(quint8 index)
{
    QVector<ScWidget> *pScWidgets;

    pScWidgets = m_ssc->getHotkeys();
    for (quint8 i = 0; i < pScWidgets->size(); i++) {
        const ScWidget &w = (*pScWidgets)[i];
        if (w.isValid() && (w.sigIndex == index)) {
            return true;
        }
    }
    pScWidgets = m_ssc->getChkboxs();
    for (quint8 i = 0; i < pScWidgets->size(); i++) {
        const ScWidget &w = (*pScWidgets)[i];
        if (w.isValid() && (w.sigIndex == index)) {
            return true;
        }
    }
    pScWidgets = m_ssc->getSliders();
    for (quint8 i = 0; i < pScWidgets->size(); i++) {
        const ScWidget &w = (*pScWidgets)[i];
        if (w.isValid() && (w.sigIndex == index)) {
            return true;
        }
    }

    return false;
}

void SScreenItemDialog::deleteScSignal(quint8 index)
{
    if (index == SC_INVALID_INDEX)
        return;
    QVector<ScSignal> &ScSignals = *m_ssc->getScSignals();
    ScSignals[index] = ScSignal();

    lmDeleteScSignal(index);
}

ScMessage *SScreenItemDialog::getFreeScMessage(quint8 *index)
{
    QVector<ScMessage> &ScMessages = *m_ssc->getScMessages();

    for (quint8 i = 0; i < ScMessages.size(); i++) {
        ScMessage *pScMsg = &ScMessages[i];
        if (!pScMsg->isValid()) {
            *index = i;
            return pScMsg;
        }
    }

    return NULL;
}

ScMessage *SScreenItemDialog::getScMessage(quint32 id, quint8 *index)
{
    QVector<ScMessage> &ScMessages = *m_ssc->getScMessages();

    for (quint8 i = 0; i < ScMessages.size(); i++) {
        ScMessage *pScMessage = &ScMessages[i];
        if (pScMessage->isValid() && (pScMessage->id == id)) {
            if (index) *index = i;
            return pScMessage;
        }
    }

    return NULL;
}

ScMessage *SScreenItemDialog::updateScMessage(quint8 index, quint16 cycleTime,
                                              quint16 delayTime, quint8 bus, quint32 id,
                                              quint8 size, QByteArray &data, bool isFD)
{

    QVector<ScMessage> *pScMessages = m_ssc->getScMessages();
    ScMessage *pScMsg = &(*pScMessages)[index];

    pScMsg->cycleTime = cycleTime;
    pScMsg->delayTime = delayTime;
    pScMsg->bus = bus;
    pScMsg->id = id;
    pScMsg->size = size;
    pScMsg->data = data;
    pScMsg->fullData = buildMsgFullData(bus, id, data, isFD);

    lmUpdateScMessage(index, cycleTime, delayTime, pScMsg->fullData);
    return pScMsg;
}

ScMessage *SScreenItemDialog::addScMessage(quint8 *index, quint16 cycleTime,
                                            quint16 delayTime, quint8 bus, quint32 id,
                                            quint8 size, QByteArray &data, bool isFD)
{
    ScMessage *pScMsg = getFreeScMessage(index);
    updateScMessage(*index, cycleTime, delayTime, bus, id, size, data, isFD);

    return pScMsg;
}

bool SScreenItemDialog::isScMessageReferenced(quint8 index)
{
    QVector<ScWidget> *pScWidgets = m_ssc->getHotkeys();

    for (quint8 i = 0; i < pScWidgets->size(); i++) {
        const ScWidget &w = (*pScWidgets)[i];
        if (w.isValid() && (w.msgIndex == index)) {
            return true;
        }
    }
    pScWidgets = m_ssc->getChkboxs();
    for (quint8 i = 0; i < pScWidgets->size(); i++) {
        const ScWidget &w = (*pScWidgets)[i];
        if (w.isValid() && (w.msgIndex == index)) {
            return true;
        }
    }
    pScWidgets = m_ssc->getSliders();
    for (quint8 i = 0; i < pScWidgets->size(); i++) {
        const ScWidget &w = (*pScWidgets)[i];
        if (w.isValid() && (w.msgIndex == index)) {
            return true;
        }
    }

    return false;
}

void SScreenItemDialog::deleteScMessage(quint8 index)
{
    if (index == SC_INVALID_INDEX)
        return;
    QVector<ScMessage> &ScMessages = *m_ssc->getScMessages();
    ScMessages[index] = ScMessage();
    lmDeleteScMessage(index);
}

ScWidget *SScreenItemDialog::updateScWidget(
        QString alias, quint8 sigIndex, quint8 msgIndex,
        double phyValue, quint8 setDefault, double factor, double offset,
        double phyValueOff
        )
{
    m_pScWidget->alias = alias;
    m_pScWidget->sigIndex = sigIndex;
    m_pScWidget->msgIndex = msgIndex;
    m_pScWidget->phyValue = phyValue;
    m_pScWidget->rawValue = p2r(m_pScWidget->phyValue,factor, offset);
    m_pScWidget->setDefault = setDefault;
    if (m_type == SSWidgetHotkey) {
        lmUpdateScHotkey(m_index, alias, sigIndex, msgIndex, m_pScWidget->rawValue, setDefault);
    } else if (m_type == SSWidgetSlider) {
        quint64 minRawValue = p2r(m_pScSignal->minValue,factor, offset);
        quint64 maxRawValue = p2r(m_pScSignal->maxValue,factor, offset);
        quint8 scale = 0;
        if ((maxRawValue - minRawValue) != 0) {
            scale = (m_pScWidget->rawValue - minRawValue)*100/(maxRawValue - minRawValue);
        }
        lmUpdateScSlider(m_index, alias, sigIndex, msgIndex, m_pScWidget->rawValue, setDefault, scale);
    } else {
        m_pScWidget->phyValueOff = phyValueOff;
        m_pScWidget->rawValueOff = p2r(m_pScWidget->phyValueOff, factor, offset);
        lmUpdateScChkbox(m_index, alias, sigIndex, msgIndex, m_pScWidget->rawValue, setDefault, m_pScWidget->rawValueOff);
    }

    return m_pScWidget;
}

bool SScreenItemDialog::setComboBoxItems(const Signal *pSignal, QComboBox *cb)
{
    bool hasComboItems = false;
    QList<QPair<quint32, QString>> desList = DBCHelper::getSignalDescriptionPairs(pSignal);

    QLineEdit *editor = cb->lineEdit();

    cb->setEditable(true);
    if (!desList.isEmpty()) {
        foreach (const auto &pair, desList) {
            double rawValue = pair.first;
            double phyValue = pSignal->rawToPhysicalValue(rawValue);
            cb->addItem(pair.second, QVariant(phyValue));
        }
        hasComboItems = true;
    }
    MyDoubleValidator *validator = new MyDoubleValidator(
    //QDoubleValidator *validator = new QDoubleValidator(
        pSignal->minimumPhyValue(),
        pSignal->maximumPhyValue(),
        2,
        cb);
#ifndef F_NO_DEBUG
    qDebug() << tr("min = %1, max = %2").arg(pSignal->minimumPhyValue()).arg(pSignal->maximumPhyValue());
#endif
    validator->setNotation(QDoubleValidator::StandardNotation);
    //editor->setValidator(validator);
    cb->setValidator(validator);

    return hasComboItems;
}

void SScreenItemDialog::initComboBoxValue(QComboBox *cb, const QString &text,
                                          const Vector::DBC::Signal *pSignal)
{
    cb->clear();
    if (pSignal) {
        bool hasComboItem = setComboBoxItems(pSignal, cb);
    }
    setComboBoxValue(cb, text);
}

void SScreenItemDialog::setComboBoxValue(QComboBox *cb, const QString &text)
{
    // first seach text, if in list, then choose it
    int index = cb->findText(text);
    if (index != -1) {
        cb->setCurrentIndex(index);
        return;
    }
    // then check whether text is number
    bool ok;
    double indexData = text.toDouble(&ok);
    if (ok) {
        index = cb->findData(indexData);
    }
    if (index != -1) {
        cb->setCurrentIndex(index);
    } else {
        cb->lineEdit()->setText(text);
    }
}

double SScreenItemDialog::getComboBoxValue(QComboBox *cb)
{
    int index = cb->findText(cb->currentText());
    if (index != -1) {
        return cb->currentData().toDouble();
    }

    return cb->lineEdit()->text().toDouble();
}

bool SScreenItemDialog::ssWidgetSaveSettings()
{
    quint8 orgSigIndex = m_pScWidget->sigIndex;
    quint8 orgMsgIndex = m_pScWidget->msgIndex;

    //QString sigAlias = ui->leAlias->text();
    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    quint8 sigBitSize = ui->leLength->text().toUInt();
    quint8 sigByteOrder = ui->cbByteOrder->currentIndex();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();
    double sigMinValue = ui->leMin->text().toDouble();
    double sigMaxValue = ui->leMax->text().toDouble();
    quint8 sigValueType = ui->cbValueType->currentIndex();

    quint32 msgId = Utils::Base::parseStringToNum(ui->leMsgId->text());
    quint8 msgBus = ui->cbBus->currentIndex();
    bool isFD = ui->cbFormat->currentIndex()?true:false;
    quint8 msgSize = ui->spMsgDlc->value();
    quint16 msgCycleTime = ui->leMsgCycleTime->text().toUInt();
    quint16 msgDelayTime = ui->leMsgDelayTime->text().toUInt();
    QByteArray msgData = Utils::Base::hexString2ByteArray(ui->leMsgRawData->text());

    QString scwAlias = ui->leAlias->text();
    double scwValue, scwValueOff;
    quint8 scwSetDefault;
    if ((m_type == SSWidgetHotkey)||(m_type == SSWidgetSlider)) {
        scwValue = getComboBoxValue(ui->hotkey_cbValue);
        scwSetDefault = ui->hotkey_ckValue->isChecked()?
                   ScWidget::DefaultOn:ScWidget::DefaultNone;
    } else {
        scwValue = getComboBoxValue(ui->chkbox_cbOnValue);
        scwValueOff = getComboBoxValue(ui->chkbox_cbOffValue);
        scwSetDefault = ui->chkbox_ckOnValue->isChecked()?
                    ScWidget::DefaultOn:
                    (ui->chkbox_ckOffValue->isChecked()?
                         ScWidget::DefaultOff:ScWidget::DefaultNone);
    }


    if (scwAlias.isEmpty()||(sigBitSize == 0)||(msgId == 0)) {

        int ret = QMessageBox::warning(NULL,
                    tr("Warning"),
                    tr("The widget settings will be erased, are you sure?"),
                    QMessageBox::Yes | QMessageBox::No,
                    QMessageBox::No);

        if (ret != QMessageBox::Yes)
            return false;

        updateScWidget("", SC_INVALID_INDEX, SC_INVALID_INDEX,
                       0, 0, 0, 0, 0);
        if ((orgSigIndex != SC_INVALID_INDEX) &&
                !isScSignalReferenced(orgSigIndex)) {
            deleteScSignal(orgSigIndex);
        }
        if ((orgMsgIndex != SC_INVALID_INDEX) &&
                !isScMessageReferenced(orgMsgIndex)) {
            deleteScMessage(orgMsgIndex);
        }

        return true;
    }

    if (((sigStartBit == m_pScSignal->startBit) &&
         (sigBitSize == m_pScSignal->bitSize)) &&
            (msgId == m_pScMsg->id)) {
        // the signal has not been changed, just update the values
        updateScMessage(m_pScWidget->msgIndex, msgCycleTime, msgDelayTime, msgBus,
                        msgId, msgSize, msgData, isFD);

        updateScSignal(m_pScWidget->sigIndex, sigStartBit, sigBitSize, sigByteOrder, sigValueType,
                        sigFactor, sigOffset, sigMinValue, sigMaxValue);

        updateScWidget(scwAlias, m_pScWidget->sigIndex, m_pScWidget->msgIndex,
                       scwValue, scwSetDefault, sigFactor, sigOffset, scwValueOff);

    } else {
        // signal changed, we need updated the signal/message table(s)
        if (msgId == m_pScMsg->id) {
            // only signal changed
            // 1. update message
            // 2. add new signal (if not exist)
            // 3. update widget, signal referece to new one
            // 4. check whether the original signal referenced by other widget, if not, delete it

            updateScMessage(m_pScWidget->msgIndex, msgCycleTime, msgDelayTime, msgBus,
                            msgId, msgSize, msgData, isFD);

            ScSignal *pScSignal;
            quint8 sigIndex;
            pScSignal = getScSignal(sigStartBit, sigBitSize, &sigIndex);
            if (NULL == pScSignal) {
                pScSignal = addScSignal(&sigIndex, sigStartBit, sigBitSize, sigByteOrder, sigValueType,
                                        sigFactor, sigOffset, sigMinValue, sigMaxValue);
            }

            updateScWidget(scwAlias, sigIndex, m_pScWidget->msgIndex,
                           scwValue, scwSetDefault, sigFactor, sigOffset, scwValueOff);
            if ((orgSigIndex != SC_INVALID_INDEX) &&
                    !isScSignalReferenced(orgSigIndex)) {
                deleteScSignal(orgSigIndex);
            }
        } else {
            // both signal and message changed
            // 1. add new message and signal
            // 2. update widget, signal/message both referece to new items
            // 3. check whether the original signal referenced by other widget, if not, delete it
            // 4. check whether the original message referenced by other widget, if not, delete it
            ScMessage *pScMsg;
            quint8 msgIndex;
            pScMsg = getScMessage(msgId, &msgIndex);
            if (NULL == pScMsg) {
                addScMessage(&msgIndex, msgCycleTime, msgDelayTime, msgBus,
                            msgId, msgSize, msgData, isFD);
            }

            ScSignal *pScSignal;
            quint8 sigIndex;
            pScSignal = getScSignal(sigStartBit, sigBitSize, &sigIndex);
            if (NULL == pScSignal) {
                pScSignal = addScSignal(&sigIndex, sigStartBit, sigBitSize, sigByteOrder, sigValueType,
                                        sigFactor, sigOffset, sigMinValue, sigMaxValue);
            }

            updateScWidget(scwAlias, sigIndex, msgIndex,
                           scwValue, scwSetDefault, sigFactor, sigOffset, scwValueOff);
            if ((orgSigIndex != SC_INVALID_INDEX) &&
                    !isScSignalReferenced(orgSigIndex)) {
                deleteScSignal(orgSigIndex);
            }
            if ((orgMsgIndex != SC_INVALID_INDEX) &&
                    !isScMessageReferenced(orgMsgIndex)) {
                deleteScMessage(orgMsgIndex);
            }
        }
    }

    return true;
}

bool SScreenItemDialog::fillFieldsBySignal(QString &sigName, quint32 msgId)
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
//    ui->leMin->setText(QString::number(pSignal->minimumPhyValue()));
//    ui->leMax->setText(QString::number(pSignal->maximumPhyValue()));
//    bool ok;
//    double rawValue = DBCHelper::getDefaultSignalValue(pSignal, pNetwork, &ok);
//    double phyValue = pSignal->rawToPhysicalValue(rawValue);
//    if ((m_type == SSWidgetHotkey)||(m_type == SSWidgetSlider)) {
//        initComboBoxValue(ui->hotkey_cbValue, QString::number(phyValue), pSignal);
//    } else {
//        initComboBoxValue(ui->chkbox_cbOnValue, QString::number(phyValue), pSignal);
//        initComboBoxValue(ui->chkbox_cbOffValue, QString::number(phyValue), pSignal);
//    }

//    ui->leMsgName->setText(pMsg->name);
//    ui->leMsgId->setText(Utils::Base::formatHexNum(pMsg->id));
//    ui->spMsgDlc->setValue(pMsg->size);

//    QByteArray ba = getMsgDefaultData(msgId, pMsg->size, pNetwork);
//    ui->leMsgRawData->setText(Utils::Base::formatByteArray(&ba));
//    int cycleTime = DBCHelper::getMessageCycleTime(pMsg, pNetwork, (quint8 *)ba.data());
//    ui->leMsgCycleTime->setText(QString::number(cycleTime));
//    bool isMsgFD = DBCHelper::isMessageForamtFD(pMsg, pNetwork);
//    ui->cbFormat->setCurrentIndex(isMsgFD?1:0);

//    return true;
}

void SScreenItemDialog::on_pbDbcSignal_clicked()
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

void SScreenItemDialog::sigValueUpdate(double phyValue, bool isSet)
{
    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    quint8 sigBitSize = ui->leLength->text().toUInt();
    quint8 sigByteOrder = ui->cbByteOrder->currentIndex();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();
    quint8 msgSize = ui->spMsgDlc->value();
    QByteArray msgData = Utils::Base::hexString2ByteArray(ui->leMsgRawData->text());
    if (msgData.size() < msgSize) {
        QByteArray ba(msgSize - msgData.size(), 0);
        msgData.append(ba);
    } else if (msgData.size() > msgSize) {
        msgData.truncate(msgSize);
    }

    if (isSet) {
        quint64 rawValue = p2r(phyValue, sigFactor, sigOffset);
        encodeSigValue(msgData, rawValue, sigByteOrder, sigStartBit, sigBitSize);
    }
    ui->leMsgRawData->setText(Utils::Base::formatByteArray(&msgData));
}

void SScreenItemDialog::hotkey_cbValue_textEdited(const QString &arg1)
{
    double v = getComboBoxValue(ui->hotkey_cbValue);
    sigValueUpdate(v, ui->hotkey_ckValue->isChecked());
}

void SScreenItemDialog::on_spMsgDlc_valueChanged(int arg1)
{
    if (ui->spMsgDlc->hasFocus()) {
        hotkey_cbValue_textEdited(QString());
    }
}

void SScreenItemDialog::on_leMsgRawData_textEdited(const QString &arg1)
{
    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    quint8 sigBitSize = ui->leLength->text().toUInt();
    quint8 sigByteOrder = ui->cbByteOrder->currentIndex();
    quint8 sigValueType = ui->cbValueType->currentIndex();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();
    QByteArray msgData = Utils::Base::hexString2ByteArray(ui->leMsgRawData->text());

    if ((m_type == SSWidgetHotkey) || (m_type == SSWidgetSlider)) {
        if (ui->hotkey_ckValue->isChecked()) {
            quint64 rawValue = decodeSigValue(msgData, sigByteOrder, sigStartBit,
                                          sigBitSize, sigValueType);
            double phyValue = r2p(rawValue, sigFactor, sigOffset);
            setComboBoxValue(ui->hotkey_cbValue, QString::number(phyValue, 'f', 2));
        }
    } else {
        if (ui->chkbox_ckOnValue->isChecked()) {
            quint64 rawValue = decodeSigValue(msgData, sigByteOrder, sigStartBit,
                                          sigBitSize, sigValueType);
            double phyValue = r2p(rawValue, sigFactor, sigOffset);
            setComboBoxValue(ui->chkbox_cbOnValue, QString::number(phyValue, 'f', 2));
        } else if (ui->chkbox_ckOffValue->isChecked()) {
            quint64 rawValue = decodeSigValue(msgData, sigByteOrder, sigStartBit,
                                          sigBitSize, sigValueType);
            double phyValue = r2p(rawValue, sigFactor, sigOffset);
            setComboBoxValue(ui->chkbox_cbOffValue, QString::number(phyValue, 'f', 2));
        }
    }

    ui->spMsgDlc->setValue(msgData.size());
}


void SScreenItemDialog::on_hotkey_ckValue_stateChanged(int arg1)
{
    quint32 msgId = Utils::Base::parseStringToNum(ui->leMsgId->text());
    quint8 msgSize = ui->spMsgDlc->value();
    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();

    if (arg1 == Qt::Checked) {
        hotkey_cbValue_textEdited(QString());
    } else {
        // when unchecked we should use default signal value instead of the user configed
        double v = getSigDefaultValue(msgId, msgSize, sigStartBit,
                                      sigFactor, sigOffset, m_pNetwork);
        sigValueUpdate(v, true);
    }
}

void SScreenItemDialog::on_chkbox_ckOnValue_stateChanged(int arg1)
{
    quint32 msgId = Utils::Base::parseStringToNum(ui->leMsgId->text());
    quint8 msgSize = ui->spMsgDlc->value();
    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();

    if (arg1 == Qt::Checked) {
        chkbox_cbOnValue_textEdited(QString());
        if (ui->chkbox_ckOffValue->checkState() == Qt::Checked)
            ui->chkbox_ckOffValue->setChecked(false);
    } else if (ui->chkbox_ckOffValue->checkState() == Qt::Unchecked){
        // when unchecked we should use default signal value instead of the user configed
        double v = getSigDefaultValue(msgId, msgSize, sigStartBit,
                                      sigFactor, sigOffset, m_pNetwork);
        sigValueUpdate(v, true);
    }
}

void SScreenItemDialog::on_chkbox_ckOffValue_stateChanged(int arg1)
{
    quint32 msgId = Utils::Base::parseStringToNum(ui->leMsgId->text());
    quint8 msgSize = ui->spMsgDlc->value();
    quint8 sigStartBit = ui->leStartBit->text().toUInt();
    double sigFactor = ui->leFactor->text().toDouble();
    double sigOffset = ui->leOffset->text().toDouble();

    if (arg1 == Qt::Checked) {
        chkbox_cbOffValue_textEdited(QString());
        if (ui->chkbox_ckOnValue->checkState() == Qt::Checked)
            ui->chkbox_ckOnValue->setChecked(false);
    } else if (ui->chkbox_ckOnValue->checkState() == Qt::Unchecked){
        // when unchecked we should use default signal value instead of the user configed
        double v = getSigDefaultValue(msgId, msgSize, sigStartBit,
                                      sigFactor, sigOffset, m_pNetwork);
        sigValueUpdate(v, true);
    }
}

void SScreenItemDialog::chkbox_cbOnValue_textEdited(const QString &arg1)
{
    double v = getComboBoxValue(ui->chkbox_cbOnValue);
    sigValueUpdate(v, ui->chkbox_ckOnValue->isChecked());
}

void SScreenItemDialog::chkbox_cbOffValue_textEdited(const QString &arg1)
{
    double v = getComboBoxValue(ui->chkbox_cbOffValue);
    sigValueUpdate(v, ui->chkbox_ckOffValue->isChecked());
}

void SScreenItemDialog::resetUIContent()
{
    ui->cbBus->setCurrentIndex(0);
    ui->cbFormat->setCurrentIndex(0);
    ui->leAlias->setText("");
    ui->leLength->setText(QString::number(0));
    ui->leStartBit->setText(QString::number(0));
    ui->cbByteOrder->setCurrentIndex(0);
    ui->cbValueType->setCurrentIndex(0);
    ui->leFactor->setText(QString::number(0));
    ui->leOffset->setText(QString::number(0));
    ui->leMin->setText(QString::number(0));
    ui->leMax->setText(QString::number(0));

    ui->hotkey_ckValue->setChecked(false);
    initComboBoxValue(ui->hotkey_cbValue, QString::number(0), NULL);
    ui->chkbox_ckOffValue->setChecked(false);
    ui->chkbox_ckOnValue->setChecked(false);
    initComboBoxValue(ui->chkbox_cbOffValue, QString::number(0), NULL);
    initComboBoxValue(ui->chkbox_cbOnValue, QString::number(0), NULL);

    ui->leMsgName->setText("");
    ui->leSigName->setText("");

    ui->leMsgId->setText(Utils::Base::formatHexNum(0));
    ui->spMsgDlc->setValue(0);
    ui->leMsgRawData->setText("");
    ui->leMsgCycleTime->setText(QString::number(0));
    ui->leMsgDelayTime->setText(QString::number(0));
}

void SScreenItemDialog::on_pbClear_clicked()
{
    resetUIContent();
}

void SScreenItemDialog::on_pbOk_clicked()
{
    bool ok = ssWidgetSaveSettings();
    if (ok) {
        emit widgetChanged();
        accept();
    }
}

void SScreenItemDialog::on_pbCancel_clicked()
{
    reject();
}
