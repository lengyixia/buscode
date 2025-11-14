#include "ethernetservicedelegate.h"
#include <QComboBox>

EthernetServiceDelegate::EthernetServiceDelegate(QList<EthernetPeriodicMessage *> &periodicMessages, QObject *parent)
    : QStyledItemDelegate(parent)
{

}

QWidget *EthernetServiceDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = nullptr;
    EthernetServiceColumn ethMsgCol=EthernetServiceColumn(index.column());
    if(ethMsgCol!=EthernetServiceColumn::WorkMode)
        return editor;
    QComboBox *comb=new QComboBox(parent);
    comb->addItems(QStringList()<<"Client"<<"Server");
    editor=comb;
    return editor;
}

void EthernetServiceDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    EthernetServiceColumn ethMsgCol=EthernetServiceColumn(index.column());
    if(ethMsgCol!=EthernetServiceColumn::WorkMode)
        return;
    QComboBox *cb=static_cast<QComboBox *>(editor);
    int idx=cb->findText(value.toString());
    if (idx==-1) idx=0;
    cb->setCurrentIndex(idx);
}

void EthernetServiceDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    EthernetServiceColumn ethMsgCol=EthernetServiceColumn(index.column());
    if(ethMsgCol!=EthernetServiceColumn::WorkMode)
        return;
    QVariant value=static_cast<QComboBox *>(editor)->currentText();
    model->setData(index,value);
}

void EthernetServiceDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
