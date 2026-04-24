#ifndef DATABASELOADROW_H
#define DATABASELOADROW_H

#include <QWidget>
#include "channel.h"
class QLabel;
class QLineEdit;
class QPushButton;

//加载数据库的控件
class DatabaseLoadRow : public QWidget
{
    Q_OBJECT
public:
    explicit DatabaseLoadRow(const Channel &chn,QWidget *parent = nullptr);
    ~DatabaseLoadRow();

    QPair<QString,QString> getRowData();
    void loadDbFile(const QString &fileName, bool isSync);
    void unloadDbFile();
    bool unloadDbFile(const QString &rChnName);
    bool loadDbFile(const QString &rChnName, const QString &filePath);

    void clearPathDisp();



private slots:
    void onLoadBtnClicked();
    void onUnloadBtnClicked();

private:
    QLabel *m_nameLabel = nullptr;
    QLineEdit *m_pathLineEdit = nullptr;
    QPushButton *m_loadBtn = nullptr;
    QPushButton *m_unloadBtn = nullptr;

    Channel m_channel;

    void loadDataBaseResult(int ret);


};

#endif // DATABASELOADROW_H
