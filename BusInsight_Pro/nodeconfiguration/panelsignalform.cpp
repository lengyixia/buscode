#include "panelsignalform.h"
#include "ui_panelsignalform.h"
#include "doubleslider.h"

#include <QComboBox>
#include <QLineEdit>
#include <QMouseEvent>
#include <QDebug>
#include <QCheckBox>
#include <QBoxLayout>
#include <typeinfo>
#include "appinputdialog.h"
#include <databasemanager.h>

PanelSignalForm::PanelSignalForm(SignalType type,
                                 signalInfo sigInfo,
                                 QWidget *parent,
                                 QString currentValue,
                                 QString currentText) :
    QFrame(parent),
    ui(new Ui::PanelSignalForm),
    m_signalInfo(sigInfo)
{
    ui->setupUi(this);

    const QString rname = m_signalInfo.m_vname + ":" + m_signalInfo.m_sigName;
    this->setToolTip(rname);
    ui->commentEdit->setPlaceholderText(rname);
    ui->commentEdit->setText(rname);
    ui->commentEdit->setContextMenuPolicy(Qt::NoContextMenu);
    ui->commentEdit->setStyleSheet("background-color:rgb(240,240,240);border:0px solid black;");
    m_signalInfo.m_unit = m_signalInfo.m_unit == "Unitless" ? "" : m_signalInfo.m_unit;
    if (m_signalInfo.m_unit == "Unitless"){
        ui->lbUnit->hide();
    } else
    {
        ui->lbUnit->setText(m_signalInfo.m_unit);
    }

    if (m_signalInfo.m_sigName.indexOf("_UB") != -1) {
        QCheckBox *chk = new QCheckBox(ui->displayValueWidget);
        chk->setText("Enable");
        chk->setChecked(true);
        QSize size = chk->sizeHint();
        ui->displayValueWidget->setMinimumWidth(size.rwidth());
        ui->displayValueWidget->setMinimumHeight(size.rheight() + 5);
        m_value = "0";

        if (!currentValue.isEmpty()) {
            m_value = currentValue;
            float f = currentValue.toFloat();
            chk->setChecked((int)f);
        }

        connect(chk, &QCheckBox::stateChanged, [=]() {
            if (chk->checkState() == Qt::CheckState::Checked) {
                SigValueChanged("1");
            } else {
                SigValueChanged("0");
            }
        });
    } else if (type == SignalDiscrete) {
        QComboBox *cmb = new QComboBox(ui->displayValueWidget);
        cmb->addItems(m_signalInfo.m_valueList);
        cmb->setMinimumHeight(15);
//        cmb->setStyleSheet("background-color:white;border:1px solid black");
        cmb->setFixedSize(100, 15);
        ui->displayValueWidget->setMinimumHeight(cmb->sizeHint().rheight() + 10);
        m_value = cmb->currentText();
        if (!currentValue.isEmpty()) {
            m_value = currentText.isEmpty() ? currentValue : currentText;
            cmb->setCurrentText(m_value);
        }

        connect(cmb, &QComboBox::currentTextChanged, this, &PanelSignalForm::SigValueChanged);
    } else if (type == SignalContinuous) {
        QVBoxLayout *vBox = new QVBoxLayout(ui->displayValueWidget);
        vBox->setSpacing(2);
        vBox->setContentsMargins(2, 2, 2, 2);
        QLineEdit *edit = new QLineEdit(ui->displayValueWidget);
        vBox->addWidget(edit);
        edit->setPlaceholderText(QString("%1~%2").arg(m_signalInfo.m_minPhyValue).arg(m_signalInfo.m_maxPhyValue));
        edit->setContextMenuPolicy(Qt::NoContextMenu);
        m_value = QString("%1").arg(m_signalInfo.m_minPhyValue);
        if (!currentValue.isEmpty() && currentValue != "") {
            m_value = currentValue;
            edit->setText(m_value);
        } else {
            m_value = sigInfo.m_valueList.first();
            currentValue = m_value;
            edit->setText(m_value);
        }

        QDoubleValidator *validator = new QDoubleValidator(
            m_signalInfo.m_minPhyValue,
            m_signalInfo.m_maxPhyValue,
            6,
            edit);
        validator->setNotation(QDoubleValidator::StandardNotation);
        edit->setValidator(validator);

        connect(edit, &QLineEdit::editingFinished, [=]() {
            SigValueChanged(edit->text());

            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_signalInfo.m_vname);
            if(!network) return;
            auto sig = network->findSignalByName(m_signalInfo.m_sigName);
            if(!sig) return;
            auto rawvalue = sig->physicalToRawValue(m_value.toDouble());
            auto phyvalue = sig->rawToPhysicalValue((long long)rawvalue); //去除末尾小数点进行转换
            edit->blockSignals(true);
            edit->setText(QString::number(phyvalue));
            edit->blockSignals(false);
        });

        QSize size = edit->sizeHint();
        DoubleSlider *slider = new DoubleSlider(ui->displayValueWidget);
        slider->setOrientation(Qt::Horizontal);
        slider->setMinimum(m_signalInfo.m_minPhyValue);
        slider->setMaximum(m_signalInfo.m_maxPhyValue);
        slider->setValue(currentValue.toFloat(), false);
        vBox->addWidget(slider);

        connect(slider, &DoubleSlider::doubleValueChanged, [=]() {
           edit->setText(QString("%1").arg(slider->value()));
           emit edit->editingFinished();
        });
        connect(edit, &QLineEdit::textEdited, [=]() {
           slider->setValue(edit->text().toDouble());
        });

        ui->displayValueWidget->setMinimumWidth(size.rwidth());
    }
    ui->displayValueWidget->adjustSize();

    setChecked(false);

    CreateContextMenu();

    resize_to_content();
}

void PanelSignalForm::resize_to_content()
{
//    QString text = ui->commentEdit->placeholderText();

//    //use QFontMetrics this way;
//    QFont font("", 0);
//    QFontMetrics fm(font);
//    int pixelsWide = fm.width(text);
//    int pixelsHigh = fm.height();

//    ui->commentEdit->setFixedSize(pixelsWide, pixelsHigh);

    adjustSize();
}

PanelSignalForm::~PanelSignalForm()
{
    qDebug() << __func__;
    delete ui;
}

QString PanelSignalForm::customName()
{
    return ui->commentEdit->text();
}

void PanelSignalForm::setCustomName(const QString &name)
{
    ui->commentEdit->setText(name);
}

void PanelSignalForm::CreateContextMenu()
{
    m_deleteSelf = new QAction("Delete",this);
    m_renameAct = new QAction("Rename",this);
    m_menu.addAction(m_deleteSelf);
    m_menu.addAction(m_renameAct);
}

void PanelSignalForm::contextMenuEvent(QContextMenuEvent* event)
{
//    QAction *selectedAction = m_menu.exec(mapToGlobal(event->pos()));
//    if(selectedAction)
//        DoContext(selectedAction);
}

void PanelSignalForm::mousePressEvent(QMouseEvent *event)
{
    if(event->button()!=Qt::LeftButton) return;
    emit selected(m_signalInfo.m_vname + ":" + m_signalInfo.m_sigName);
    return QFrame::mousePressEvent(event);
}

void PanelSignalForm::setCanMove(bool canMove)
{
    m_canMove = canMove;
}

void PanelSignalForm::setChecked(bool checked)
{
    if(checked) this->setStyleSheet("PanelSignalForm{border: 2px solid #0099FF; border-radius: 3px;}");
    else this->setStyleSheet("PanelSignalForm{border: 1px solid #BEBEBE; border-radius: 3px;}");
}

void PanelSignalForm::DoContext(QAction *selectedAction)
{
    if (selectedAction == m_deleteSelf)
    {
        emit needDelete(m_signalInfo.m_vname + ":" + m_signalInfo.m_sigName);
    }
    else if(selectedAction == m_renameAct)
    {
        QString text = AppInputDialog::getText(this,"Rename","Please input new signal name.",ui->commentEdit->text());
        if(text.isEmpty()) return;
        ui->commentEdit->setText(text);
    }
}

void PanelSignalForm::SigValueChanged(const QString &value) {
    m_value = value;
    emit sigValueChanged(m_signalInfo.m_msgId,m_signalInfo.m_vname,m_signalInfo.m_sigName,value);
}
