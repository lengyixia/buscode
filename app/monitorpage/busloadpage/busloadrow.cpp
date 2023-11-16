#include "busloadrow.h"
#include <QDebug>
#include <QLabel>
#include <QProgressBar>
#include <QHBoxLayout>

BusLoadRow::BusLoadRow(const QString &chnName, QWidget *parent)
    : QWidget(parent)
{
    m_nameLabel = new QLabel(chnName + "：");
    m_nameLabel->setFixedWidth(66);
    m_progressBar = new QProgressBar;
    m_progressBar->setRange(0,10000);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(m_nameLabel);
    layout->addWidget(m_progressBar);
    layout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));
    setValue(0);
}

void BusLoadRow::setValue(int value)
{
    m_progressBar->setValue(value);
    double showValue = static_cast<double>(value) / 100;
    QString format = QString("%1%2%").arg(showValue>=10.0 ? "" : " ").arg(QString::number(showValue,'f',2));
    m_progressBar->setFormat(format);
}

int BusLoadRow::getValue()
{
    return m_progressBar->value();
}

