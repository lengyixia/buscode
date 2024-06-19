#include "basicsettingdialog.h"

basicSettingDialog::basicSettingDialog(QWidget *parent)
    : QDialog(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    m_checkbox = new QCheckBox("Enable feature", this);
    m_slider = new QSlider(Qt::Horizontal, this);
    m_slider->setRange(0, 100);
    m_combobox = new QComboBox(this);
    m_combobox->addItem("圆形指示器");
    m_combobox->addItem("指针指示器");
    m_combobox->addItem("圆角指针指示器");
    m_combobox->addItem("三角形指示器");

    m_combobox2 = new QComboBox(this);
    m_combobox2->addItem("三色圆环");
    m_combobox2->addItem("当前圆环");

    layout->addWidget(m_combobox2);
    layout->addWidget(m_combobox);
    layout->addWidget(m_checkbox);
    layout->addWidget(m_slider);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    layout->addWidget(buttonBox);
    setLayout(layout);
}

bool basicSettingDialog::isCheckboxChecked() const
{
    return m_checkbox->isChecked();
}

int basicSettingDialog::getSliderValue() const
{
    return m_slider->value();
}

int basicSettingDialog::getComboboxIndex() const
{
    return m_combobox->currentIndex();
}

int basicSettingDialog::getCombobox2Index() const
{
    return m_combobox2->currentIndex();
}
