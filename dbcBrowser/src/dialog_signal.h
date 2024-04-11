#ifndef DIALOG_SIGNAL_H
#define DIALOG_SIGNAL_H

#include <QDialog>
#include <QStandardItemModel>
#include <QTableView>

#include "dbcport.h"

namespace Ui {
class Dialog_Signal;
}

class Dialog_Signal : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_Signal(QWidget *parent = 0);
    ~Dialog_Signal();
    void setNetwork(Vector::DBC::Network *network) {m_pNetwork = network;}
    void setObjectInfo(QString s);
    void updateUIContents();

private slots:
    void on_m_btnOK_clicked();
    void on_m_btnCancel_clicked();
    void on_m_tvAttr_clicked(const QModelIndex &index);

private:
    Ui::Dialog_Signal *ui;
    Vector::DBC::Network *m_pNetwork;
    Vector::DBC::Signal *m_pSignal;
    QString m_objInfo;
    QStandardItemModel *m_modelTree;
    QStandardItemModel *m_modelMessages, *m_modelReceivers, *m_modelVDs;

    void buildTreeViewAttributes();
    void prebuildTableView(QTableView *tv, QStandardItemModel *model);
    void postbuildTableView(QTableView *tv, QStandardItemModel *model);
    void updateTableViewMessages();
    void updateTableViewReceivers();
    void updateTableViewValueDescriptions();
};

#endif // DIALOG_SIGNAL_H
