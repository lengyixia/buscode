#ifndef CONNECTINFODIALOG_H
#define CONNECTINFODIALOG_H

#include <QDialog>
#include <QMap>
#include <QTreeWidgetItem>

namespace Ui {
class ConnectInfoDialog;
}

class ConnectInfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConnectInfoDialog(const QMap<qintptr, QStringList>& portInfoMap, QWidget *parent = nullptr);
    ~ConnectInfoDialog();
    void updateConnectInfoDialog(const QMap<qintptr, QStringList>& portInfoMap);

private:
    Ui::ConnectInfoDialog *ui;
    QMap<qintptr, QStringList> m_portInfoMap;
    QTreeWidgetItem *p_topLevelItem = nullptr;
};

#endif // CONNECTINFODIALOG_H
