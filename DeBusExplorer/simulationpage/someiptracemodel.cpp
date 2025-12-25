#include "someiptracemodel.h"
#include <QScrollBar>

SomeipTraceModel::SomeipTraceModel(QTableView *view, QObject *parent)
    : QAbstractTableModel(parent), m_tableView(view)
{
    m_HeadName << "Field Name/Method Id" << "Direction" << "Status" << "Data";
    //进度条释放鼠标事件
    connect(m_tableView->verticalScrollBar(), &QScrollBar::sliderReleased, this, [this]() {
        QScrollBar *scrollBar = m_tableView->verticalScrollBar();
        isSliderInBottom=scrollBar->value() == scrollBar->maximum();
    });
    //进度条按下鼠标事件
    connect(m_tableView->verticalScrollBar(), &QScrollBar::sliderPressed, this, [this]() {
        isSliderInBottom=false;
    });
}

QVariant SomeipTraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(orientation==Qt::Horizontal)
    {
        switch (role)
        {
        case Qt::DisplayRole:
            return m_HeadName.at(section);
            break;
        default:
            break;
        }
    }
    else
    {
        return QString::number(section + 1);
    }

    return QVariant();
}

int SomeipTraceModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_ModelData.size();

}

int SomeipTraceModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 4;
}

QVariant SomeipTraceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    int row=index.row();
    int colunm=index.column();
    switch (role) {
    case Qt::DisplayRole:
    {
        switch (colunm) {
        case Name:
            return m_ModelData.at(row)->name;
            break;
        case Direction:
        {
            auto enumType = m_ModelData.at(row)->direction;
            switch (enumType)
            {
            case Direction_ENUM::Tx:
                return QString("Tx");
            case Direction_ENUM::Rx:
                return QString("Rx");
            case Direction_ENUM::Method_Call:
                return QString("Method Call");
            case Direction_ENUM::Method_Response:
                return QString("Method Response");
            default:
                return QString("Unknow");
            }
            break;
        }
        case Status:
            return m_ModelData.at(row)->status;
            break;
        case Data:
            return m_ModelData.at(row)->data;
            break;
        default:
            break;
        }

    }
        break;
    default:
        break;
    }
    return QVariant();
}

void SomeipTraceModel::updateUi()
{
    QScrollBar *scrollBar = m_tableView->verticalScrollBar();
    int scrollPosition = scrollBar->value();
    int maxScroll = scrollBar->maximum();

    bool atBottom = (scrollPosition == maxScroll);

    beginResetModel();
    endResetModel();

    // 只有当视图在底部时才自动滚动到底部
    if (atBottom)
    {
        m_tableView->scrollToBottom();
    }
    else
    {
        /// @date: 2024.08.17 change by mahg
        /// @brief:滚动条自动移动，保持页面不变
        scrollBar->setMaximum(m_ModelData.count());
//        scrollBar->setValue(scrollPosition);
    }
}

void SomeipTraceModel::repaintPage()
{
    beginResetModel();
    endResetModel();
}

void SomeipTraceModel::appendData(const pSTD &&data)
{
  beginResetModel();
  if(m_ModelData.size()>10000)
     m_ModelData.removeFirst();
  m_ModelData.append(data);
  endResetModel();
}

void SomeipTraceModel::clearData()
{
    beginResetModel();
    m_ModelData.clear();
    endResetModel();
}
