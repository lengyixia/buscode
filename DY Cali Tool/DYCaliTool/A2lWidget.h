#pragma once
#include <QWidget>
#include"a2ltreemodel.h"
#include<QPointer>
namespace Ui {
class A2lWidget;
}

class A2LFILE;

class A2lWidget : public QWidget
{
    Q_OBJECT

public:
    explicit A2lWidget(QWidget *parent = nullptr);
    ~A2lWidget();

private slots:
    void on_pushButton_setA2lFile_clicked();

private:
    void printToUi(const QString &info);
    void openProject(const QString & fullA2lName);
    Ui::A2lWidget *ui;

    A2LFILE *mp_a2lFile{nullptr};
    A2lTreeModel *mp_a2lTreeModel{nullptr};
};

