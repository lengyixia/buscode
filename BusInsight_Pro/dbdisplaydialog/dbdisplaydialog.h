#ifndef DBDISPLAYDIALOG_H
#define DBDISPLAYDIALOG_H

#include <QDialog>
#include "channel.h"
class QStandardItem;
class QStandardItemModel;
class QSortFilterProxyModel;

namespace Ui {
class DbDisplayDialog;
}

class DbDisplayDialog : public QDialog
{
    Q_OBJECT
public:
    explicit DbDisplayDialog(QWidget *parent = nullptr);
    ~DbDisplayDialog();

    int exec() override;

private slots:
    void onDatabaseUpdate();
    void on_lineEdit_textChanged(const QString &text);
    void on_treeView_doubleClicked(const QModelIndex &index);

protected:
    virtual bool buildModels() = 0;
    QList<Channel> getLoadDbChannels();
    void resetChnList(const QList<Channel> &chnList);
    //使用下列函数要保证数据库已经加载
    void fillCanNodeItem(QStandardItem *chnNameItem);
    void fillCanMessageItem(QStandardItem *chnNameItem);
    void fillCanSignalItem(QStandardItem *chnNameItem);
    void fillLinNodeItem(QStandardItem *chnNameItem);
    void fillLinMessageItem(QStandardItem *chnNameItem);
    void fillLinSignalItem(QStandardItem *chnNameItem);
    void fillFxrNodeItem(QStandardItem *chnNameItem);
    void fillFxrMessageItem(QStandardItem *chnNameItem);
    void fillFxrSignalItem(QStandardItem *chnNameItem);

protected:
    Ui::DbDisplayDialog *ui;
    bool m_needUpdate;
    QStandardItemModel *m_model;
    QSortFilterProxyModel *m_sortModel;
    QList<Channel> m_chnList;
};

#endif // DBDISPLAYDIALOG_H
