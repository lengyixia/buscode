#ifndef ARXMLFILEDIALOG_H
#define ARXMLFILEDIALOG_H

#include <QDialog>
#include <QMap>
#include "channel.h"
#include <QList>
#include <QVariant>

class QStandardItemModel;
class QSortFilterProxyModel;
class QStandardItem;
class QMenu;

using UserRolePair = QPair<int, QVariant>;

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

private slots:
    void on_treeView_customContextMenuRequested(const QPoint &pos);
    void on_load_Btn_clicked();
    void on_filter_lineEdit_textChanged(const QString &arg1);

public slots:
    void updateDialog();

private:
    Ui::ArxmlFileDialog *ui;
    QStandardItemModel *m_model = nullptr;
    QSortFilterProxyModel *m_sortModel = nullptr;
    QMenu *m_menu = nullptr;

    QStandardItem *createNodeItemAndSetParamit(const QString &text, QList<UserRolePair> userRoles = QList<UserRolePair>());

private:
    void loadArxmlResult(int ret);
    bool filterChildren(const QModelIndex &parentIndex, const QString &text, bool isHeaderMatched);
};

#endif // ARXMLFILEDIALOG_H
