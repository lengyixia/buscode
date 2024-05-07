#pragma once

#include <QDialog>

namespace Ui {
class EditHashDialog;
}

class EditHashDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditHashDialog(QWidget *parent = nullptr);
    ~EditHashDialog();
    void setData(const QHash<QString,QVariant>& data);
    QHash<QString,QVariant> getData();
    void clearData();

private slots:
    void on_tableWidget_customContextMenuRequested(const QPoint &pos);

    void on_pushButton_add_clicked();

private:
    Ui::EditHashDialog *ui;
};

