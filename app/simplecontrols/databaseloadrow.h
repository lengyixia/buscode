#ifndef DATABASELOADROW_H
#define DATABASELOADROW_H

#include <QWidget>
class QLabel;
class QLineEdit;
class QPushButton;

//加载数据库的控件
class DatabaseLoadRow : public QWidget
{
    Q_OBJECT
public:
    explicit DatabaseLoadRow(const QString &name,QWidget *parent = nullptr);

private:
    QLabel *m_nameLabel = nullptr;
    QLineEdit *m_pathLineEdit = nullptr;
    QPushButton *m_loadBtn = nullptr;
    QPushButton *m_unloadBtn = nullptr;
};

#endif // DATABASELOADROW_H
