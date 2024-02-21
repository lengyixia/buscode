#ifndef DBOBJSELECTDIALOG_H
#define DBOBJSELECTDIALOG_H

#include <QDialog>
#include "channel.h"
class QStandardItemModel;
class QSortFilterProxyModel;

#define ROLE_DB_VALUE Qt::UserRole + 1

namespace Ui {
class DbObjSelectDialog;
}

class DbObjSelectDialog : public QDialog
{
    Q_OBJECT
public:
    explicit DbObjSelectDialog(const Channel &chn,QWidget *parent = nullptr);
    ~DbObjSelectDialog();

    int customExec();

private slots:
    void setFilter(const QString &filter);

    void on_treeView_doubleClicked(const QModelIndex &index);

protected:
    virtual bool buildModels() = 0;
    void addCanSignal(const QString &chnName);
    void addCanNode(const QString &chnName);
    void addLinNode(const QString &chnName);
    void addFxrNode(const QString &chnName);

    Ui::DbObjSelectDialog *ui;
    Channel m_channel;
    QStandardItemModel *m_model = nullptr;
    QSortFilterProxyModel *m_sortModel = nullptr;
};

//数据库节点使用
class DbNodeSelectDialog : public DbObjSelectDialog
{
    Q_OBJECT
public:
    explicit DbNodeSelectDialog(const Channel &chn,QWidget *parent = nullptr);

    bool getSelectedNode(QString &outputName);

protected:
    bool buildModels() override;
};

//can选择数据库信号使用
class DbcSignalSelectDialog : public DbObjSelectDialog
{
    Q_OBJECT
public:
    explicit DbcSignalSelectDialog(const Channel &chn,QWidget *parent = nullptr);

    bool getSelectSignal(QStringList &sigNameList, QList<quint32> &msgIdList);

protected:
    bool buildModels() override;
};

//选择所有CAN数据库的节点
class AllDbcNodeSelectDialog : public DbObjSelectDialog
{
    Q_OBJECT
public:
    explicit AllDbcNodeSelectDialog(QWidget *parent = nullptr);

    bool getSelectedNodes(QList<QPair<QString,QString>> &outputNames);

protected:
    bool buildModels() override;
};

//选择所有CAN数据库的信号
class AllDbcSignalSelectDialog : public DbObjSelectDialog
{
    Q_OBJECT
public:
    explicit AllDbcSignalSelectDialog(QWidget *parent = nullptr);

    //返回格式,例：CAN-1:DriverSBR
    static QString getRealSigName();
    //返回<vanem,signame>
    bool getSelectSignal(QList<std::pair<QString,QString>> &sigList);
    //返回<vname,signame,id>
    bool getSelectSignal(QList<std::tuple<QString,QString,quint32>> &sigList);

protected:
    bool buildModels() override;
};

#endif // DBOBJSELECTDIALOG_H
