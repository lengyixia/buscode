#ifndef SOMEIPOFFERSUBSCRIPTINFO_H
#define SOMEIPOFFERSUBSCRIPTINFO_H

#include <QDialog>

class QTreeWidgetItem;
class QMenu;

namespace Ui {
class SomeipOfferSubscriptInfo;
}

class SomeipOfferSubscriptInfo : public QDialog
{
    Q_OBJECT

public:
    explicit SomeipOfferSubscriptInfo(QWidget *parent = nullptr);
    ~SomeipOfferSubscriptInfo();

private slots:
    void on_pb_add_clicked();
    void on_pb_delete_clicked();
    void on_pb_deleteall_clicked();
    void on_pb_apply_clicked();
    void on_refresh_triggered();
    void on_treeWidget_customContextMenuRequested(const QPoint &pos);
    void addSelectInstance(const QString &winName,const QString &instanceName,int role);

private:
    Ui::SomeipOfferSubscriptInfo *ui;
    QTreeWidgetItem* m_topOfferItem=nullptr;
    QTreeWidgetItem* m_topFindItem=nullptr;
    QAction *m_addAct=nullptr;
    QAction *m_delAct=nullptr;
    QAction *m_delallAct=nullptr;
    QAction *m_applyAct=nullptr;
    QAction *m_refreshAct=nullptr;
    QMenu* m_addtoWinMenu=nullptr;
    void validateIPAddress(int row,int column);
    void initToolBar();
};

#endif // SOMEIPOFFERSUBSCRIPTINFO_H
