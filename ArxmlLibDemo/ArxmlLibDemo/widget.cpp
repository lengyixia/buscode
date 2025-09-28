#include "widget.h"
#include "ui_widget.h"

#include <QFileDialog>
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}


void Widget::on_toolButton_triggered(QAction *arg1)
{
    if(p_arxmlLib)
    {
        delete p_arxmlLib;
    }
    QString filePath=QFileDialog::getOpenFileName(this,"Select Arxml File","","ARXML Files (*.arxml);;所有文件 (*)");
    if(!filePath.isEmpty())
    {
        p_arxmlLib=new ArxmlLib();
        int ret=p_arxmlLib->libInit(filePath.toUtf8().data());
        if(ret)
        {
            qDebug()<<QString("Error[%1]").arg(ret);
        }
    }
}
