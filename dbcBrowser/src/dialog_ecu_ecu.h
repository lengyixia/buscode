#ifndef DIALOG_ECU_ECU_H
#define DIALOG_ECU_ECU_H

#include <QDialog>
#include <QStandardItemModel>
#include <QTableView>

#include "dbcport.h"

namespace Ui {
class Dialog_Ecu_Ecu;
}

class Dialog_Ecu_Ecu : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_Ecu_Ecu(const QString s, Vector::DBC::Network *net, QWidget *parent = 0);
    ~Dialog_Ecu_Ecu();

private slots:
    void on_m_btnOK_clicked();
    void on_m_btnCancel_clicked();
    void on_m_tvAttrs_clicked(const QModelIndex &index);

private:
    Ui::Dialog_Ecu_Ecu *ui;
    QString m_objInfo;
    Vector::DBC::Network *m_pNetwork;
    Vector::DBC::Node *m_pNode;

    QStandardItemModel *m_modelNodes, *m_modelEnVars, *m_modelAttrs;

    void prebuildTableView(QTableView *tv, QStandardItemModel *model);
    void postbuildTableView(QTableView *tv, QStandardItemModel *model);
    void updateTableViewNodes();
};

#endif // DIALOG_ECU_ECU_H
