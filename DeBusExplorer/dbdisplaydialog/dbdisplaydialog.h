#ifndef DBDISPLAYDIALOG_H
#define DBDISPLAYDIALOG_H

#include <QDialog>
#include "channel.h"
#include "appsingleton.h"
#include "databasemanager.h"
#include "GlobalDefine.h"
class QStandardItem;
class QStandardItemModel;
class QSortFilterProxyModel;

namespace Ui {
class DbDisplayDialog;
}

//展示数据库信息的对话框的基类
//子类需要重写buildModels函数，并添加获取选择结果的函数即可
typedef QMap<Channel,DataBaseLoadState> StateMap;

using UserRolePair = QPair<int, QVariant>;

class DbDisplayDialog : public QDialog
{
    Q_OBJECT
public:
    enum ChannelFlag
    {
        kCanFlag = 0x1,
        kLinFlag = 0x2,
        kFxrFlag = 0x4,
        kEthFlag = 0x8,
        kAllFlag = 0xF,
    };

    explicit DbDisplayDialog(QWidget *parent = nullptr);
    ~DbDisplayDialog();
    void resetNeedUpdate();

    int exec() override;

public slots:
    void onDatabaseUpdate();

private slots:
    void on_lineEdit_textChanged(const QString &text);
    void on_treeView_doubleClicked(const QModelIndex &index);

protected:
    virtual StateMap buildModels() = 0;
    QList<Channel> getProtocolChannels(ChannelFlag flag);//获取一个protocol的所有接口
    void resetChnList(const QList<Channel> &chnList);
    QStandardItem *findFieldItem(QStandardItem *item);
    QStandardItem *findFileItem(QStandardItem *item);
    QStandardItem *findInstanceItem(QStandardItem *item);
    QStandardItem *createNodeItemAndSetParamit(const QString &text, QList<UserRolePair> userRoles = QList<UserRolePair>(), bool setToolTips = false);

protected:
    Ui::DbDisplayDialog *ui;
    bool m_needUpdate{true};
    QStandardItemModel *m_model;
    QSortFilterProxyModel *m_sortModel;
    QList<Channel> m_chnList;
    virtual void showEsPanelSiganelDisDialog(bool update,SelectType type);
    SelectType currentUsedType=selectInvalid;
private:
    void clearFieldItemChilds(QStandardItem* item);
    virtual void expandSomeIpFieldItem(QStandardItem *fieldItem);
    virtual void updateItemVisable();
};

#endif // DBDISPLAYDIALOG_H
