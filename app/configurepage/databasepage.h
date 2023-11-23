#ifndef DATABASEPAGE_H
#define DATABASEPAGE_H

#include <QWidget>
#include <QDialog>

namespace Ui {
class DatabasePage;
}
class DatabaseLoadRow;

class DatabasePage : public QDialog
{
    Q_OBJECT
public:
    explicit DatabasePage(QWidget *parent = nullptr);
    ~DatabasePage();

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);

    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

private:
    Ui::DatabasePage *ui;
    QList<DatabaseLoadRow*> m_dbLoadRowList;
};

#endif // DATABASEPAGE_H
