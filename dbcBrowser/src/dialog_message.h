#ifndef DIALOG_MESSAGE_H
#define DIALOG_MESSAGE_H

#include <QDialog>
#include <QStandardItemModel>
#include <QTableView>

#include "dbcport.h"

namespace Ui {
class Dialog_Message;
}

class Dialog_Message : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_Message(QWidget *parent = 0);
    ~Dialog_Message();
    void setNetwork(Vector::DBC::Network *network) {m_pNetwork = network;}
    void setObjectInfo(QString s);
    void updateUIContents();

private slots:
    void on_m_btnOK_clicked();
    void on_m_btnCancel_clicked();
    void on_m_tvAttr_clicked(const QModelIndex &index);

private:
    Ui::Dialog_Message *ui;
    Vector::DBC::Network *m_pNetwork;
    Vector::DBC::Message *m_pMessage;
    QString m_objInfo;
    QStandardItemModel *m_modelTree;
    QStandardItemModel *m_modelSignals, *m_modelTransmitters, *m_modelReceivers;

    void buildTreeViewAttributes();
    void prebuildTableView(QTableView *tv, QStandardItemModel *model);
    void postbuildTableView(QTableView *tv, QStandardItemModel *model);
    void updateTableViewSignals();
    void updateTableViewTransmitters();
    void updateTableViewReceivers();
};

#endif // DIALOG_MESSAGE_H
