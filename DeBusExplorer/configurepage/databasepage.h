#ifndef DATABASEPAGE_H
#define DATABASEPAGE_H

#include <QDialog>
#include <QStringListModel>
#include "channel.h"

namespace Ui {
class DatabasePage;
}
class DatabaseLoadRow;
class QVBoxLayout;

//该类对应着程序的“数据库设定”界面
//主要功能：给网络接口加载需要的数据库
class DatabasePage : public QDialog
{
    Q_OBJECT
public:
    explicit DatabasePage(QWidget *parent = nullptr);
    ~DatabasePage();
    void resetDbFilePath(const QMap<QString,QString> &pathMap);
    void resetArxmlFilePath(const QMap<QString,QString> &pathMap);
    void clearAllPathDisp();
    static void setArxmlFileList(QStringList& klist);

public slots:
    void onLoadOneRowDb(const QString &channelName,const QString dbFullName,bool &result);

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onA2BNumChange(int num);
    void on_closeBtn_clicked();

    void on_loadArxmlBt_clicked();
    void doUpgradeList(const QStringList& arxmlFileList);
    void showEvent(QShowEvent* e)override;

private:
    void setControlRowNum(ChannelType type,QVBoxLayout *layout,
                          const QString &prefix,int num);

private:
    Ui::DatabasePage *ui;
    QList<DatabaseLoadRow*> m_dbLoadRowList;
    QStringListModel *m_arxmlFileModel;
    static QStringList arxmlFileList;

};

#endif // DATABASEPAGE_H
