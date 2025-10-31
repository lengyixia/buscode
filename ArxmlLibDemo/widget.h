#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "arxmllib.h"
#include <QTreeWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:

    void on_pushButton_clicked();

private:
    Ui::Widget *ui;
    ArxmlLib *p_arxmlLib=nullptr;

    void queryDataBaseInfo();
    void querySwDataTypesInfo();
    void queryCompuMethodsInfo();
};
#endif // WIDGET_H
