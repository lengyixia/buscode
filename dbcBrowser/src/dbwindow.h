#ifndef DBWINDOW_H
#define DBWINDOW_H

#include <QtWidgets>
//#include <QWidget>
#include "dbcport.h"
#ifdef TRY_DELTA_MODEL
#include "deltamodel.h"
#endif

namespace Ui {
class DbWindow;
}

QT_BEGIN_NAMESPACE
class QSortFilterProxyModel;
QT_END_NAMESPACE

class DbWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit DbWindow(QMainWindow *parent = 0);
    ~DbWindow();
    bool loadFile(const QString &fileName);
    QString userFriendlyCurrentFile();
    QString currentFile() { return m_curFile; }
    Vector::DBC::Network* currentNetwork() { return m_network; }

signals:
    void statusEvent(const QString&);

private slots:
    void on_m_tvMain_clicked(const QModelIndex &index);
    void on_m_tvMain_doubleClicked(const QModelIndex &index);

    void on_m_tblMain_doubleClicked(const QModelIndex &index);
    void setFilter(const QString &filter);

private:
    Ui::DbWindow *ui;
    QStandardItemModel* m_modelTree;
    QStandardItemModel* m_modelTable;
    QSortFilterProxyModel *m_sortModel;
#ifdef TRY_DELTA_MODEL
    DeltaModel *m_deltaModel;
#endif
    bool m_isUntitled;
    QString m_curFile;
    Vector::DBC::DbcFile *m_dbcFile;
    Vector::DBC::Network *m_network;

    QString strippedName(const QString &fullFileName);
    void setCurrentFile(const QString &fileName);
    void tvAddNodeNetworks();
    void tvAddNodeECUs();
    void tvAddNodeENVVar();
    void tvAddNodeNetworkNodes();
    void tvAddNodeMessages();
    void tvAddNodeSignals();
    void buildTreeView();
    void insertSignalAttributesHeader2Model(QMap<QString, QString> &mapAttr);
    void insertSignalAttributesValue2Model(int row, QMap<QString, QString> &mapAttr,
        const Vector::DBC::Message *pMessage, const Vector::DBC::Signal *pSignal);
    void prebuildTableView();
    void postbuildTableView();
#ifdef TRY_DELTA_MODEL
    void postbuildTableView_deltaModel();
#endif
    void updateTableViewNetworks();
    void updateTableViewECUs();
    void updateTableViewECUsECU(QString ecuName);
    void updateTableViewEnvVars();
    void updateTableViewNodes();
    void updateTableViewNodesMessages(QString nodeName, int msgType);
    void updateTableViewNodesMessagesMsg(unsigned int msgId);
    void updateTableViewNodesMappedSignals(QString nodeName, int type);
    void updateTableViewNodesMappedSignalsSignal(QString nodeName, QString sigName, int type);
    void updateTableViewMessages();
    void updateTableViewSignals();
    void updateTableViewTxMessages();
    void updateTableViewNetworkSignals();
    void updateTableViewNetworkNode(QString nodeName);
	void updateTableViewSignalsSignal(QString sigName, unsigned int msgId);
    void buildTableView();
    void popupDialog(const int itemType, const QStandardItemModel *model,
                     const QSortFilterProxyModel *sortModel, const QModelIndex &index);
};

#endif // DBWINDOW_H
