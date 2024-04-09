#ifndef DIALOG_NODE_H
#define DIALOG_NODE_H

#include <QDialog>
#include <QStandardItemModel>
#include <QTableView>

#include "dbcport.h"

namespace Ui {
class Dialog_Node;
}

class Dialog_Node : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_Node(QString s, Vector::DBC::Network *net, QWidget *parent);
    ~Dialog_Node();

private slots:
    void on_m_btnOK_clicked();
    void on_m_btnCancel_clicked();

    void on_m_tvAttrs_clicked(const QModelIndex &index);

private:
    Ui::Dialog_Node *ui;
    QString m_objInfo;
    Vector::DBC::Network *m_pNetwork;
    Vector::DBC::Node *m_pNode;
    QStandardItemModel *m_modelTree;
    QStandardItemModel *m_modelRxSignals, *m_modelTxSignals;
    QStandardItemModel *m_modelMessages, *m_modelECUs, *m_modelNetworks, *m_modelAttrs;

    void buildTreeViewAttributes();
    void prebuildTableView(QTableView *tv, QStandardItemModel *model);
    void postbuildTableView(QTableView *tv, QStandardItemModel *model);
    void updateTableViewMessages();
    void updateTableViewMappedTxSignals();
    void updateTableViewMappedRxSignals();
    void updateTableViewECUs();
    void updateTableViewNetworks();
};

#endif // DIALOG_NODE_H
