#include "SysVarsModel.h"
#include"lasaLog.h"
#include<QColor>
#include"bscore.h"

SysVarsModel::SysVarsModel(QObject *parent):QAbstractTableModel{parent},m_sysVarList{&AppSingleton<BsCore>::instance().m_sysVarList}
{

}

int SysVarsModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_sysVarList->length();
}

int SysVarsModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant SysVarsModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole||role==Qt::EditRole)
    {
        auto systemVariable{&((*m_sysVarList)[row])};
        switch ((TableColumn)column)
        {
        case TableColumn::Variable:
        {
            return systemVariable->m_name;
            break;
        }
        case TableColumn::DataType:
        {
            return systemVariable->typeStr();
            break;
        }
        case TableColumn::InitialValue:
        {
            return systemVariable->initialValue();
            break;
        }
        case TableColumn::Min:
        {
            return systemVariable->m_min;
            break;
        }
        case TableColumn::Max:
        {
            return systemVariable->m_max;
            break;
        }
        case TableColumn::Location:
        {
            return systemVariable->m_location;
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
    }
    return QVariant{};
}

QVariant SysVarsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole!=role)
    {
        return QVariant{};
    }
    if(Qt::Horizontal==orientation)
    {
        switch ((TableColumn)section)
        {
        case TableColumn::Variable:
        {
            return tr("Variable");
            break;
        }
        case TableColumn::DataType:
        {
            return tr("Datatype");
            break;
        }
        case TableColumn::InitialValue:
        {
            return tr("Initial Value");
            break;
        }
        case TableColumn::Min:
        {
            return tr("Min");
            break;
        }
        case TableColumn::Max:
        {
            return tr("Max");
            break;
        }
        case TableColumn::Location:
        {
            return tr("Location");
            break;
        }
        default:
        {
            return QVariant{};
            break;
        }
        }
    }
    return QVariant{};
}

bool SysVarsModel::removeRows(int position, int rows, const QModelIndex &index)
{
    beginRemoveRows(index,position,position+rows-1);
    for(auto row{0};row<rows;++row)
    {
        m_sysVarList->removeAt(position+row);
    }
    endRemoveRows();
    updataPythonSrc();
    return true;
}

Qt::ItemFlags SysVarsModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }

    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool SysVarsModel::appendRow(const SysVar &variable)
{
    emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
    beginInsertRows(QModelIndex{},m_sysVarList->length(),m_sysVarList->length());
    m_sysVarList->append(variable);
    endInsertRows();
    updataPythonSrc();
    return insertRows(m_sysVarList->length(),1,QModelIndex{});
}

SysVar &SysVarsModel::getData(const QModelIndex &index)
{
    return (*m_sysVarList)[index.row()];
}

void SysVarsModel::updataPythonSrc()
{
    QString pySourceCode{"class SysVar:\n"};
    for(auto &sysVar:*m_sysVarList)
    {
        pySourceCode.append(QString{"\t%1='%2'\n"}.arg(sysVar.m_name).arg(sysVar.m_name));
    }
    auto sysVarFilePath{QCoreApplication::applicationDirPath()+"/SysVar.py"};
    QFile file{sysVarFilePath};
    if(!file.open(QIODevice::WriteOnly|QIODevice::Truncate))
    {
        QMessageBox::information(nullptr,tr("Information"),tr("Open SysVar.py failed. Error:%1").arg(file.errorString()));
        return;
    }
    file.write(pySourceCode.toUtf8());
    file.close();
    QFileInfo info{QDir::homePath() + "/AppData/Local/SapaProject/python/SysVar.py"};
    if(info.exists())
    {
        file.setFileName(QDir::homePath() + "/AppData/Local/SapaProject/python/SysVar.py");
        if(!file.open(QIODevice::WriteOnly|QIODevice::Truncate))
        {
            QMessageBox::information(nullptr,tr("Information"),tr("Open temporary SysVar.py failed. Error:%1").arg(file.errorString()));
            return;
        }
        file.write(pySourceCode.toUtf8());
        file.close();
    }
}

