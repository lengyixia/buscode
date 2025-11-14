#ifndef SERVICEMNU_H
#define SERVICEMNU_H

#include <QWidget>
#include <QListWidgetItem>
#include <QDebug>

namespace Ui {
class ServiceMnu;
}

class ServiceMnu : public QWidget
{
    Q_OBJECT

public:
    explicit ServiceMnu(const QString &groupName,QWidget *parent = nullptr);
    ~ServiceMnu();

signals:

    void newSevcieAdd(int id,const QString& name);

private slots:
    void on_udsStdMenuListWidget_itemDoubleClicked(QListWidgetItem *item);

private:
    Ui::ServiceMnu *ui;
    QString m_groupName;
};

#endif // SERVICEMNU_H
