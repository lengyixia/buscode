#ifndef ARXMLFILEDIALOG_H
#define ARXMLFILEDIALOG_H

#include <QDialog>
#include <QMap>
#include "channel.h"

class QStandardItem;
class QStandardItemModel;
class QSortFilterProxyModel;

namespace Ui {
class ArxmlFileDialog;
}

class ArxmlFileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ArxmlFileDialog(QWidget *parent = nullptr);
    ~ArxmlFileDialog();
    int exec() override;
    QStringList getLoadedFileList() { return m_ArxmlFileList; }

signals:
    void ArxmlFileChanged();

private slots:
    void on_treeView_customContextMenuRequested(const QPoint &pos);
    void on_load_Btn_clicked();

    void on_filter_lineEdit_textChanged(const QString &arg1);

public slots:
    void updateDialog();

private:
    Ui::ArxmlFileDialog *ui;
    QStandardItemModel *m_model;
    QSortFilterProxyModel *m_sortModel;
    QStringList m_ArxmlFileList;
    QStringList m_InterfaceList;
    QStringList m_PdusList;
    QMap<QString, QStringList> m_ServiceMap;
    Channel m_Chn;

private:
    void buildModels();
    void createInterfaceItem(QStandardItem *fileNameItem);
    void createPdusItem(QStandardItem *fileNameItem);
    void loadArxmlResult(int ret);
    bool filterChildren(const QModelIndex &parentIndex, const QString &text, bool isHeaderMatched);
    void expandTopLevelItem();


};

#endif // ARXMLFILEDIALOG_H
