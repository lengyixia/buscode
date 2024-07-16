#include "spinbox.h"
#include "ui_spinbox.h"

int SpinBox::sm_widgetCount=-1;
SpinBox::SpinBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::SpinBox)
{
    ui->setupUi(this);

    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("SpinBox"));
    auto name=(tr("SpinBox")+QString::number(sm_widgetCount));
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::SpinBox,signalType::signalAll,component::SendData);
}

SpinBox::~SpinBox()
{
    delete ui;
}

void SpinBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void SpinBox::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::ButtonText,color);
    ui->label->setPalette(palette);
}

QColor SpinBox::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

QColor SpinBox::getBackgroundColor() const
{
    return m_backgroundColor;
}

QFont SpinBox::getTextFont() const
{
    return ui->label->font();
}

void SpinBox::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("currentValue",m_currentValue);
    attri->setAttribute("singleStep",m_singelStep);
}

void SpinBox::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_singelStep = attri->getAttriValue("singleStep").toInt();
    m_currentValue = attri->getAttriValue("currentValue").toInt();


    ui->spinBox->setSingleStep(m_singelStep);
    if(m_currentValue != m_sig.defaultValue)
        ui->spinBox->setValue(m_currentValue);
    else
        ui->spinBox->setValue(m_sig.defaultValue);
}

void SpinBox::setSingleStep(int SingleStep)
{
    m_SingleStep = SingleStep;
    ui->spinBox->setSingleStep(m_SingleStep);
}

void SpinBox::setMaximumValue(int Maximum)
{
    m_Maximum = Maximum;
    ui->spinBox->setMaximum(m_Maximum);
}

void SpinBox::setMininumValue(int Minimum)
{
    m_Minimum = Minimum;
    ui->spinBox->setMinimum(m_Minimum);
}

void SpinBox::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)

    if(!m_sig.m_sigName.isEmpty())
    {
        ui->spinBox->setSuffix(m_sig.m_unit);
        ui->spinBox->setMaximum(m_sig.m_maxPhyValue);
        ui->spinBox->setMinimum(m_sig.m_minPhyValue);
        ui->spinBox->setValue(m_sig.defaultValue);
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    }else
    {
        ui->spinBox->setMaximum(m_Maximum);
        ui->spinBox->setMinimum(m_Minimum);
    }
}

void SpinBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    if(!m_sig.m_sigName.isEmpty())
    {
        editor->insertSplitLine(tr("Other Settings"));
        editor->editInt(tr("Single Step"),m_singelStep,1);
        editor->editInt(tr("Maximum Value"),m_sig.m_maxPhyValue,1);
        editor->editInt(tr("Minimum Value"),m_sig.m_minPhyValue,1);
    }else
    {
        editor->insertSplitLine(tr("Other Settings"));
        editor->editInt(tr("Single Step"),m_singelStep,1);
        editor->editInt(tr("Maximum Value"),m_Maximum,1);
        editor->editInt(tr("Minimum Value"),m_Minimum,1);
        ui->spinBox->setSingleStep(m_SingleStep);
        ui->spinBox->setMaximum(m_Maximum);
        ui->spinBox->setMinimum(m_Minimum);
    }
}

void SpinBox::customInstallFilter(bool install)
{
    if(install)
    {
        ui->spinBox->installEventFilter(this);
    }
    else
    {
        ui->spinBox->removeEventFilter(this);
    }
}

bool SpinBox::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)
    PanelWidgetBase::event(event);
    return false;
}

void SpinBox::on_spinBox_textChanged(const QString &arg1)
{
    QString unit = ui->spinBox->suffix();

    QString pattern = QString("^\\d+\\.?\\d*") + QRegularExpression::escape(unit) + "?";
    QRegularExpression re(pattern);
    QRegularExpressionMatch match = re.match(arg1);

    // 如果匹配成功，提取数值部分
    QString numericValue = match.hasMatch() ? match.captured(0).remove(unit) : arg1;
    emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,numericValue) ;

    m_currentValue = numericValue.toInt();
}
