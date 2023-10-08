#include "databaseloadrow.h"
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>

DatabaseLoadRow::DatabaseLoadRow(const QString &name, QWidget *parent)
    : QWidget(parent)
{
    m_nameLabel = new QLabel(name);
    //m_nameLabel->setFixedWidth(60); //为了对齐
    m_pathLineEdit = new QLineEdit;
    m_loadBtn = new QPushButton("加载");
    m_unloadBtn = new QPushButton("卸载");

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    //mainLayout->setSpacing(0);
    mainLayout->addWidget(m_nameLabel);
    mainLayout->addWidget(m_pathLineEdit);
    mainLayout->addWidget(m_loadBtn);
    mainLayout->addWidget(m_unloadBtn);
}
