#ifndef LINSCHEDULEDIALOG_H
#define LINSCHEDULEDIALOG_H

#include <QDialog>
#include <QMap>
class LinPeriodicMessage;
class QTreeWidgetItem;

namespace Ui {
class LinScheduleDialog;
}

class LinScheduleDialog : public QDialog
{
    Q_OBJECT

public:
     LinScheduleDialog(const QString &chnName,QWidget *parent = nullptr);
    ~LinScheduleDialog();

     void setActive(bool active);

    void startAll();

private slots:
    void onTreeWidgetItemClicked(QTreeWidgetItem *item, int column);

    void on_enableBtn_clicked();

    void on_disableBtn_clicked();

private:
    void addPeriodicMessageFromDb();
    void setAllMessagesEnable(bool enable);

private:
    Ui::LinScheduleDialog *ui;
    QString m_chnName;
    QList<LinPeriodicMessage*> m_linperiodicMsgs;
    QMap<QTreeWidgetItem*,int> m_cItemToIndexMap;
};

#endif // LINSCHEDULEDIALOG_H
