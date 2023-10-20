#ifndef UDSADDSERVICEMENU_H
#define UDSADDSERVICEMENU_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QMenu>
#include "serviceinfo.h"
#include <QAction>
#include <QVector>

class UdsAddServiceMenu : public QMenu
{
    Q_OBJECT
public:
    explicit UdsAddServiceMenu(QWidget *parent = Q_NULLPTR);

signals:

public slots:

private:
    void initMenu();
    QVector<int> m_actionState;
    QVector<QAction*> m_actions;
};

#endif // UDSADDSERVICEMENU_H
