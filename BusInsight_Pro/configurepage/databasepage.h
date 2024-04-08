#ifndef DATABASEPAGE_H
#define DATABASEPAGE_H

#include <QDialog>
#include "channel.h"

namespace Ui {
class DatabasePage;
}
class DatabaseLoadRow;
class QVBoxLayout;

class DatabasePage : public QDialog
{
    Q_OBJECT
public:
    explicit DatabasePage(QWidget *parent = nullptr);
    ~DatabasePage();

    void resetDbFilePath(const QMap<QString,QString> &pathMap);

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);

    void on_closeBtn_clicked();

private:
    void setControlRowNum(Channel::ChannelType type,QVBoxLayout *layout,const QString &prefix,int num);

private:
    Ui::DatabasePage *ui;
    QList<DatabaseLoadRow*> m_dbLoadRowList;
};

#endif // DATABASEPAGE_H
