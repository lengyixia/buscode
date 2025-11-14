#ifndef ETHERNETMSGDISPLAYDIALOG_H
#define ETHERNETMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "samelevelselectionmodel.h"
#include <QMouseEvent>

struct RequiredServiceInstace;
struct ProvidedServiceInstace;

class EthernetMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit EthernetMsgDisplayDialog(QWidget *parent = nullptr);

signals:

protected:
    StateMap buildModels() override;

public:
    QList<QPair<QString, QString>> getSelectResult();

private:
    // 后期通过给SDK函数传入Channel获取下列参数
    QStringList m_ArxmlFiles;
    QStringList m_Interfaces;
    QStringList m_Pdus;
    QMap<QString, QStringList> m_ServiceMap;
    QMap<QString, QString> m_instanceMaptoInterface;
    int startDepth = -1;
    bool isDragging = false;
    SameLevelSelectionModel *m_selectionModel = nullptr;
    int getNodeDepth(const QModelIndex& index);


protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
};



#endif // ETHERNETMSGDISPLAYDIALOG_H
