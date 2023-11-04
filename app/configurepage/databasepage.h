#ifndef DATABASEPAGE_H
#define DATABASEPAGE_H

#include <QWidget>
#include <QDialog>

namespace Ui {
class DatabasePage;
}

class DatabasePage : public QDialog
{
    Q_OBJECT
public:
    explicit DatabasePage(QWidget *parent = nullptr);
    ~DatabasePage();

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);

private:
    Ui::DatabasePage *ui;
};

#endif // DATABASEPAGE_H
