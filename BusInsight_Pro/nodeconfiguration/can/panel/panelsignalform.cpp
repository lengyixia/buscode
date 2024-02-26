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

bool PanelSignalForm::m_selected = false;
PanelSignalForm::PanelSignalForm(SignalType type,
                                 SignalInfo sigInfo,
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
//    ui->lbSignalName->setText(m_signalInfo.m_sigName);
    m_signalInfo.m_unit = m_signalInfo.m_unit == "Unitless" ? "" : m_signalInfo.m_unit;
    if (m_signalInfo.m_unit == "Unitless"){
        ui->lbUnit->hide();
    } else{
        ui->lbUnit->setText(m_signalInfo.m_unit);
    }

    if (m_signalInfo.m_sigName.indexOf("_UB") != -1) {
        QCheckBox *chk = new QCheckBox(ui->displayValueWidget);
        chk->setText("Enable");
        chk->setChecked(true);
        QSize size = chk->sizeHint();
        ui->displayValueWidget->setMinimumWidth(size.rwidth());
        ui->displayValueWidget->setMinimumHeight(size.rheight()+5);
        m_value = "0";

        if (!currentValue.isEmpty()) {
            m_value = currentValue;
            /// @date: 2023.01.19 change by mahg
            /// @brief:转化成整形失败，导致新加UB时未checked
//            chk->setChecked(m_value.toInt(&ok));
            float f=currentValue.toFloat();
            chk->setChecked((int)f);
        }

        connect(chk, &QCheckBox::stateChanged, [=]() {
            qInfo() << m_signalInfo.m_minPhyValue << m_signalInfo.m_maxPhyValue << m_signalInfo.m_valueList[0];
            if (chk->checkState() == Qt::CheckState::Checked) {
                SigValueChanged("1");
            } else {
                SigValueChanged("0");
            }
        });
    } else if (type == SignalDiscrete) {
        QComboBox *cmb = new QComboBox(ui->displayValueWidget);
        cmb->addItems(sigInfo.m_valueList);
        //cmb->setSizeAdjustPolicy(QComboBox::AdjustToContents);
        cmb->setMinimumHeight(25);
        cmb->setStyleSheet("background-color:white;border:1px solid black");
        QSize size = cmb->sizeHint();

        cmb->setFixedWidth(300);
        cmb->setFixedSize(300,25);

        ui->displayValueWidget->setMinimumWidth(300);

        ui->displayValueWidget->setMinimumHeight(size.rheight() + 10);
        m_value = cmb->currentText();
        if (!currentValue.isEmpty()) {
            if (currentText.isEmpty())
                m_value = currentValue;
            else m_value = currentText;
            cmb->setCurrentText(m_value);
        }

        connect(cmb, &QComboBox::currentTextChanged, this, &PanelSignalForm::SigValueChanged);
    } else if (type == SignalContinuous) {
        QVBoxLayout *vBox = new QVBoxLayout(ui->displayValueWidget);
        QLineEdit *edit = new QLineEdit(ui->displayValueWidget);
        vBox->addWidget(edit);
        edit->setPlaceholderText(QString("%1~%2").arg(m_signalInfo.m_minPhyValue).arg(m_signalInfo.m_maxPhyValue));
        edit->setContextMenuPolicy(Qt::NoContextMenu);
        m_value = QString("%1").arg(m_signalInfo.m_minPhyValue);
        if (!currentValue.isEmpty()) {
            m_value = currentValue;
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
        });

        QSize size = edit->sizeHint();
        DoubleSlider *slider = new DoubleSlider(ui->displayValueWidget);
        slider->setOrientation(Qt::Horizontal);
        slider->setMinimum(m_signalInfo.m_minPhyValue);
        slider->setMaximum(m_signalInfo.m_maxPhyValue);
        slider->setValue(currentValue.toFloat(), false);
        vBox->addWidget(slider);
//        qDebug() << "m_minPhyValue : "<<m_signalInfo.m_minPhyValue;
//        qDebug() << "m_maxPhyValue : "<<m_signalInfo.m_maxPhyValue;
//        qDebug() << "m_value : "<<m_value;

        connect(slider, &DoubleSlider::doubleValueChanged, [=] () {
           edit->setText(QString("%1").arg(slider->value()));
           emit edit->editingFinished();
        });
        connect(edit, &QLineEdit::textEdited, [=] () {
           slider->setValue(edit->text().toDouble());
        });

        ui->displayValueWidget->setMinimumWidth(size.rwidth());
    }
    ui->displayValueWidget->adjustSize();

    this->setStyleSheet("PanelSignalForm{border: 1px solid #BEBEBE; border-radius: 3px;}");

    CreateContextMenu();

    resize_to_content();
}

void PanelSignalForm::resize_to_content()
{
    QString text = ui->commentEdit->placeholderText();

    //use QFontMetrics this way;
    QFont font("", 0);
    QFontMetrics fm(font);
    int pixelsWide = fm.width(text);
    int pixelsHigh = fm.height();

    ui->commentEdit->setFixedSize(pixelsWide, pixelsHigh);

    adjustSize();
}

//bool PanelSignalForm::eventFilter(QObject *watched, QEvent *event)
//{
//    if (m_canMove) {
//        static QPoint lastPoint;
//        static bool pressed = false;
//        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

//        if (mouseEvent->type() == QEvent::MouseButtonPress) {
//            if (this->rect().contains(mouseEvent->pos()) && (mouseEvent->button() == Qt::LeftButton)) {
//                lastPoint = mouseEvent->pos();
//                pressed = true;
//            }
//        } else if (mouseEvent->type() == QEvent::MouseMove && pressed) {
//            int dx = mouseEvent->pos().x() - lastPoint.x();
//            int dy = mouseEvent->pos().y() - lastPoint.y();
//            this->move(this->x() + dx, this->y() + dy);
//        } else if (mouseEvent->type() == QEvent::MouseButtonRelease && pressed) {
//            pressed = false;
//            PanelDialog *diaglog = qobject_cast<PanelDialog*>( this->parent()->parent()->parent()->parent());
//            diaglog->ifResize();
//        }
//    }

//    return QWidget::eventFilter(watched, event);
//}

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
    m_uncheckAct = new QAction("UnCheck",this);
    m_menu.addAction(m_deleteSelf);
    m_menu.addAction(m_renameAct);
    m_menu.addAction(m_uncheckAct);
}

void PanelSignalForm::contextMenuEvent(QContextMenuEvent* event)
{
    QAction *selectedAction = m_menu.exec(mapToGlobal(event->pos()));
    if(selectedAction)
        DoContext(selectedAction);
}

void PanelSignalForm::mousePressEvent(QMouseEvent *event)
{
    emit selected(m_signalInfo.m_vname + ":" + m_signalInfo.m_sigName);
    QString currentStyle = this->styleSheet();
    currentStyle.replace(QRegularExpression("border:[^;]*;"), "border: 2px solid #0099FF;");
    setStyleSheet(currentStyle);
}

void PanelSignalForm::setCanMove(bool canMove)
{
    m_canMove = canMove;
}

void PanelSignalForm::setSelected(bool selected)
{
    QString qssStr = QString("background-color:rgb(240,240,240);border:0px solid black;");
    if(selected) qssStr += "color:#E0671F";
    ui->commentEdit->setStyleSheet(qssStr);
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
    else if(selectedAction == m_uncheckAct)
    {
        setSelected(false);
    }
}

void PanelSignalForm::SigValueChanged(const QString &value) {
    m_value = value;
    emit sigValueChanged(m_signalInfo.m_msgId,m_signalInfo.m_vname,m_signalInfo.m_sigName,value);
}
