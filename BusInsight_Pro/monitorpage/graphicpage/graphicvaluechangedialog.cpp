#include "ui_graphicvaluechangedialog.h"
#include "graphicvaluechangedialog.h"
//#include "fr_commander.h"

//QSharedPointer<XFrameData> GraphicValueChangeDialog::m_changedFrm = nullptr;

GraphicValueChangeDialog::GraphicValueChangeDialog(SignalValueChangeAttri &sigValChangeAttri,/* IProject *pro,*/ QColor color, QWidget *parent) :
    QDialog(parent),
    m_sigValChangeAttri(sigValChangeAttri),
//    m_pro(pro),
    ui(new Ui::GraphicValueChangeDialog)
{
    ui->setupUi(this);

    installEventFilter(this);

    QString sigName = m_sigValChangeAttri.sigInfo.m_sigName;
    QString style = "font: 63 12pt \"Bahnschrift SemiBold\";";
    m_sigValChangeAttri.sigInfo.m_unit = sigValChangeAttri.sigInfo.m_unit == "Unitless" ? "" : sigValChangeAttri.sigInfo.m_unit;
    ui->signalNameLabel->setText(sigName.mid(0, sigName.indexOf('%')));
    ui->signalNameLabel->setStyleSheet("color:" + color.name(QColor::HexRgb) + "; " + style);
    ui->unit1Label->setText(m_sigValChangeAttri.sigInfo.m_unit);
    ui->unit2Label->setText(m_sigValChangeAttri.sigInfo.m_unit);
    bool ok = false;

//    qInfo()<<"siginfo.phyvalue"<<m_sigValChangeAttri.sigInfo.m_phyvalue;

    if (m_sigValChangeAttri.sigInfo.m_sigName.indexOf("_UB") != -1) {
        m_widgetType = CheckBox;
        m_chk = new QCheckBox();
        ui->newValueLayout->addWidget(m_chk);
        m_chk->setText("Enable");
        m_chk->setChecked(true);
        m_value = "0";
        if (!sigValChangeAttri.sigInfo.m_valueList.isEmpty()) {
            //m_chk->setChecked(sigValChangeAttri.sigInfo.m_valueList[0].toInt());

//            m_chk->setChecked(m_sigValChangeAttri.sigInfo.m_phyvalue);

            if (m_chk->isChecked()) {
                ui->currentValueLabel->setText("Enable");
            } else {
                ui->currentValueLabel->setText("Disable");
            }
        } else {
            ui->currentValueLabel->setText("Disable");
        }
    } else if (sigValChangeAttri.valuetype == ValueDiscrete) {
        m_widgetType = Combobox;
        m_cmb = new QComboBox();
        ui->newValueLayout->addWidget(m_cmb);
        if(!sigValChangeAttri.sigInfo.m_valueList.isEmpty())
            sigValChangeAttri.sigInfo.m_valueList.removeLast();
        m_cmb->addItems(sigValChangeAttri.sigInfo.m_valueList);
        m_cmb->setSizeAdjustPolicy(QComboBox::AdjustToContents);
        m_value = m_cmb->currentText();

        //int defaultIndex = sigValChangeAttri.sigInfo.m_valueList[sigValChangeAttri.sigInfo.m_valueList.size() - 1].toInt(&ok);
//        int defaultIndex = m_sigValChangeAttri.sigInfo.m_phyvalue;

//        QString searchIndex = searchIN(defaultIndex);
//        qInfo()<<"result:"<<searchIndex;
//        if(searchIndex != ""){
//            m_value = searchIndex;
//        }

//        if (ok) {
//            m_value = sigValChangeAttri.sigInfo.m_valueList[defaultIndex];
//        }
//        m_cmb->setCurrentText(m_value);
//        ui->currentValueLabel->setText(m_cmb->currentText());

    } else if (sigValChangeAttri.valuetype == ValueContinuous) {
        ui->minValueLabel->setText(QString::number(sigValChangeAttri.sigInfo.m_minPhyValue,'f',6));
        ui->maxValueLabel->setText(QString::number(sigValChangeAttri.sigInfo.m_maxPhyValue,'f',6));
        m_widgetType = LineEdit;
        m_edit = new QLineEdit();
        ui->newValueLayout->addWidget(m_edit);
        m_edit->setPlaceholderText(QString("%1~%2").arg(m_sigValChangeAttri.sigInfo.m_minPhyValue).arg(m_sigValChangeAttri.sigInfo.m_maxPhyValue));
        m_value = QString("%1").arg(m_sigValChangeAttri.sigInfo.m_minPhyValue);
        if (!m_sigValChangeAttri.sigInfo.m_valueList.isEmpty()) {
            m_value = m_sigValChangeAttri.sigInfo.m_valueList[0];
//            m_value = QString("%1").arg(m_sigValChangeAttri.sigInfo.m_phyvalue);
            m_edit->setText(m_value);
        }
        ui->currentValueLabel->setText(m_edit->text());
    }
    ui->newValueLayout->setStretch(1,4);
    connect(ui->commitButton, &QPushButton::clicked, this, &GraphicValueChangeDialog::valueCommitTrigger);
}


void GraphicValueChangeDialog::SigValueChanged(SignalValueChangeAttri &sigValChaAttri, QString sigValue)
{
//    QSharedPointer<XFrameData> pFrame = sigValChaAttri.xframe;
//    const QByteArray &ba = pFrame.data()->data();
//    QList<Modifier> &modifiers = pFrame.data()->m_modifiers;
//    pFrame.data()->setEnable(true);
//    if (IS_BUS_FLEXRAY(m_pro->currentTab())) {
//        QString sigName = sigValChaAttri.sigInfo.m_sigName;
//        for (auto &modifier : modifiers) {
//            if (modifier.m_xDbSignal.name() != sigName.mid(0, sigName.indexOf('%')))
//                continue;
//            ASAM::FIBEX::FBSignal *pSignal = const_cast<ASAM::FIBEX::FBSignal *>(modifier.m_xDbSignal.getFibexSignalPtr());
//            if (pSignal) {
//                bool ok = false;
//                double value = sigValue.toDouble(&ok);
//                double rawValue = 0;
//                if (ok) {
//                    rawValue = pSignal->physicalToRawValue(value);
//                    qInfo()<<"强制转换后："<<uint64_t(rawValue);
//                } else {
//                    qInfo()<<"非强制转换后：";
//                    rawValue = 0;
//                    pSignal->getValueDescriptionValue(sigValue, rawValue);
//                }
//                pSignal->encode((uint8_t *)ba.data(), rawValue);  //change the signal value of the frame
//                modifier.m_rawValue = rawValue;
//                modifier.m_phyValue = pSignal->rawToPhysicalValue(rawValue);
//                pSignal->setSigRawValue(rawValue);
//                pSignal->setSigPhyValue(modifier.m_phyValue);
//                if(sigValChaAttri.sigInfo.m_sigName.contains("_UB")) {
//                    if(m_chk->isChecked()) {
//                        ui->currentValueLabel->setText("Enable");
//                    } else {
//                        ui->currentValueLabel->setText("Disable");
//                    }
//                } else {
//                    ui->currentValueLabel->setText(sigValue);
//                }
//            }
//            break;
//        }
////          FRCommander::updateFrMsg2Device(*(pFrame.data()), m_pro);
//    } else if(IS_BUS_CAN(m_pro->currentTab())) {
//        QString sigName = sigValChaAttri.sigInfo.m_sigName;
//        for (auto &modifier : modifiers) {
//            if (modifier.m_xDbSignal.name() != sigName.mid(0, sigName.indexOf('%')));
//                continue;
//            const Vector::DBC::Signal *pSignal = modifier.m_xDbSignal.getDbcSignalPtr();
//            if (pSignal) {
//                bool ok = false;
//                double value = sigValue.toDouble(&ok);
//                double rawValue = 0;
//                QString val;
//                if (ok) {
//                    rawValue = pSignal->physicalToRawValue(value);
//                } else {
//                    for(auto iter = pSignal->valueDescriptions.cbegin(); iter != pSignal->valueDescriptions.cend(); iter++) {
//                        if(iter.value() == sigValue) {
//                            rawValue = iter.key();
//                            break;
//                        }
//                    }
//                }
//                pSignal->encode((uint8_t *)ba.data(), rawValue);
//                modifier.m_rawValue = rawValue;
//                modifier.m_phyValue = pSignal->rawToPhysicalValue(rawValue);
//                if(sigValChaAttri.sigInfo.m_sigName.contains("_UB")) {
//                    if(m_chk->isChecked()) {
//                        ui->currentValueLabel->setText("Enable");
//                    } else {
//                        ui->currentValueLabel->setText("Disable");
//                    }
//                } else {
//                    ui->currentValueLabel->setText(sigValue);
//                }
//            }
//            break;
//        }
////        GraphicValueChangeDialog::m_changedFrm = pFrame;
////        m_pro->sendFrame(pFrame.data());
//    }
}
//QSharedPointer<XFrameData> GraphicValueChangeDialog::updateDBCSendFrames()
//{
//    return GraphicValueChangeDialog::m_changedFrm;
//}

bool GraphicValueChangeDialog::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == this && event->type() == QEvent::MouseButtonPress) {
            // 处理用户点击空白处的操作
            updata();
            return true;
        }

        return QObject::eventFilter(obj, event);
}

void GraphicValueChangeDialog::updata()
{
//    QSharedPointer<XFrameData> pFrame = m_sigValChangeAttri.xframe;
//    QList<Modifier> &modifiers = pFrame.data()->m_modifiers;
//    pFrame.data()->setEnable(true);
//    QString sigName = m_sigValChangeAttri.sigInfo.m_sigName;
//    for (auto &modifier : modifiers) {
//        if (modifier.m_xDbSignal.name() != sigName.mid(0, sigName.indexOf('%')))
//            continue;
//        ASAM::FIBEX::FBSignal *pSignal = const_cast<ASAM::FIBEX::FBSignal *>(modifier.m_xDbSignal.getFibexSignalPtr());
//        if (pSignal) {
//            m_sigValChangeAttri.sigInfo.m_phyvalue = pSignal->getSigCurPhyValue();
//        }
//        break;
//    }

    if(m_widgetType == CheckBox){
        if (!m_sigValChangeAttri.sigInfo.m_valueList.isEmpty()) {
//         m_chk->setChecked(m_sigValChangeAttri.sigInfo.m_valueList[0]);

            if (m_chk->isChecked()) {
                ui->currentValueLabel->setText("Enable");
            } else {
                ui->currentValueLabel->setText("Disable");
            }
        } else {
            ui->currentValueLabel->setText("Disable");
        }
    } else if (m_widgetType == Combobox) {

        m_value = m_cmb->currentText();
        bool ok =true;
        int defaultIndex = m_sigValChangeAttri.sigInfo.m_valueList[m_sigValChangeAttri.sigInfo.m_valueList.size() - 1].toInt(&ok);
//        int defaultIndex = m_sigValChangeAttri.sigInfo.m_phyvalue;

        QString searchIndex = searchIN(defaultIndex);
        qInfo()<<"result:"<<searchIndex;
        if(searchIndex != ""){
            m_value = searchIndex;
        }

        m_cmb->setCurrentText(m_value);
        ui->currentValueLabel->setText(m_cmb->currentText());

    } else if (m_widgetType == LineEdit) {
        m_value = QString("%1").arg(m_sigValChangeAttri.sigInfo.m_minPhyValue);
        if (!m_sigValChangeAttri.sigInfo.m_valueList.isEmpty()) {
            m_value = m_sigValChangeAttri.sigInfo.m_valueList[0];
//            m_value = QString("%1").arg(m_sigValChangeAttri.sigInfo.m_phyvalue);
            m_edit->setText(m_value);
        }
        ui->currentValueLabel->setText(m_edit->text());
    }
}

QString GraphicValueChangeDialog::searchIN(int value)
{
    QString result = "";
//    QSharedPointer<XFrameData> pFrame = m_sigValChangeAttri.xframe;
//    QList<Modifier> &modifiers = pFrame.data()->m_modifiers;
//    pFrame.data()->setEnable(true);
//    QString sigName = m_sigValChangeAttri.sigInfo.m_sigName;
//    for (auto &modifier : modifiers) {
//        if (modifier.m_xDbSignal.name() != sigName.mid(0, sigName.indexOf('%')))
//            continue;
//        ASAM::FIBEX::FBSignal *pSignal = const_cast<ASAM::FIBEX::FBSignal *>(modifier.m_xDbSignal.getFibexSignalPtr());
//        if (pSignal) {
//            result = pSignal->getValueDescriptionText(value);
//        }
//        break;
//    }
    return result;
}

void GraphicValueChangeDialog::valueCommitTrigger()
{
    if (m_widgetType == CheckBox) {
        if (m_chk->checkState() == Qt::CheckState::Checked) {
            SigValueChanged(m_sigValChangeAttri, "1");
        } else {
            SigValueChanged(m_sigValChangeAttri, "0");
        }
    } else if (m_widgetType == Combobox) {
        SigValueChanged(m_sigValChangeAttri, m_cmb->currentText());
    }
    else if (m_widgetType == LineEdit) {
        double temp = m_edit->text().toDouble();
        if (temp < m_sigValChangeAttri.sigInfo.m_minPhyValue || temp > m_sigValChangeAttri.sigInfo.m_maxPhyValue) {
            QMessageBox::critical(this, tr("Value Error"), tr("the value that you want to change is not in the range!"), QMessageBox::Cancel);
            return;
        }
        SigValueChanged(m_sigValChangeAttri, m_edit->text());
    }
}


GraphicValueChangeDialog::~GraphicValueChangeDialog()
{
    delete ui;
}
