#ifndef XIGBLOCKCONFIG_H
#define XIGBLOCKCONFIG_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QDialog>
#include <QStandardItemModel>

#include "iproject.h"
//#include "xigblock.h"
//#include "xigbconfigmodel.h"
//#include "xigblockdelegate.h"
#include "xtrigger.h"
#include "libqtdbc/inc/DBC.h"
//#include "databasemanager.h"
#include <QTimer>

namespace Ui {
class XIGBlockConfig;
}

//CAN自定义、预定义节点的配置界面
class XIGBlockConfig : public QDialog
{
    Q_OBJECT

public:
    XIGBlockConfig(IProject *pro, XBlock *block,const QString &chnName, QWidget *parent = 0);
    ~XIGBlockConfig();
    void setWindowName(QString &s) {setWindowTitle(s);}
    Vector::DBC::Network *getNetwork() {return (DataBaseManager::Instance()->getDbcHandler(m_block->bus())) ? DataBaseManager::Instance()->getDbcHandler(m_block->bus())->network():NULL;}

    XIGBConfigMsgModel *getModelMessage() const;

    void showNormal();

public slots:
    void disError(const QString& error);
    void on_actionEnableAll_triggered();
    void on_actionDisableAll_triggered();

private slots:
    void on_m_tblMessage_clicked(const QModelIndex &index);
    void on_m_tblMessage_doubleClicked(const QModelIndex &index);
    void on_m_tblMessage_entered(const QModelIndex &index);
    void on_m_tblMessage_activated(const QModelIndex &index);
    void msgTableDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight);
    void signalTableDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight);
    void on_actionDelete_triggered();
    void on_actionLayout_triggered();
    void on_actionClone_triggered();


    void on_m_tblMessage_pressed(const QModelIndex &index);

private:
    void tableMessageInitialize(int bus);
    void tableSignalInitialize(int bus);
    void msgTableMsgDataChanged(int row);

    Ui::XIGBlockConfig *ui;
    QStandardItemModel *m_modelHeader1, *m_modelHeader2;
    XIGBConfigMsgModel *m_modelMessage;
    XIGBConfigSignalModel *m_modelSignal;
    XIGBMsgDelegate *m_delegateMessage;
    XIGBSignalDelegate *m_delegateSignal;

    IProject *m_pro;
    XBlock *m_block;
    Vector::DBC::Network *m_pNetwork;
    QList<XFrameData> *m_pSendDatas;
    int m_bus;
    QString m_chnName;

    QRect rect;
    QTimer* time;
};

#endif // XIGBLOCKCONFIG_H
