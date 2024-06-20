#include "PanelPropertyEditorDialog.h"
#include "ui_PanelPropertyEditorDialog.h"
#include"lasaLog.h"
#include<QTableWidgetItem>
#include<QPushButton>
#include<QColorDialog>
#include<QComboBox>
#include<QSpinBox>

PanelPropertyEditorDialog::PanelPropertyEditorDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PanelPropertyEditorDialog)
{
    ui->setupUi(this);
    //    connect(ui->tableWidget,&QTableWidget::cellChanged,[&](int row,int column)
    //    {parent->setProperty(ui->tableWidget->item(row,0)->text().toLatin1().data(),
    //                         ui->tableWidget->item(row,column)->text());
    //    });
}

PanelPropertyEditorDialog::~PanelPropertyEditorDialog()
{
    delete ui;
}

void PanelPropertyEditorDialog::resizeToContent()
{
    ui->tableWidget->resizeRowsToContents();
    ui->tableWidget->resizeColumnsToContents();
    resize(ui->tableWidget->size());
}

void PanelPropertyEditorDialog::setData(const QHash<QString, QVariant> &properties)
{

}

void PanelPropertyEditorDialog::addInt(const QString &propName, const int &value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(propName);
    auto spinBox=new QSpinBox(ui->tableWidget);
    if(propName==tr("Decimal Place"))
    {
        spinBox->setMaximum(6);
    }
    else
    {
        spinBox->setMaximum(16777215);
        spinBox->setSingleStep(10);
    }

    spinBox->setValue(value);
    connect(spinBox,QOverload<int>::of(&QSpinBox::valueChanged),[=](int boxValue)
    {
        auto tmp=propName;
        sabug<<"tmp:"<<tmp;
        parent()->setProperty(tmp.remove(' ').toLatin1().data(),boxValue);
    });
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,spinBox);
}

void PanelPropertyEditorDialog::addStr(const QString &propName, const QString &value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(propName);
    auto valueItem=new QTableWidgetItem(value);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1,valueItem);
}

void PanelPropertyEditorDialog::addColor(const QString &propName, const QColor value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(propName);
    auto colorButton=new QPushButton(tr("Chose"));
    connect(colorButton,&QPushButton::clicked,[=]()
    {
        auto colorDialog=new QColorDialog(value);
        colorDialog->setWindowTitle(propName);
        colorDialog->move(QCursor::pos());
        colorDialog->exec();
        auto promColor=colorDialog->selectedColor();
        auto tmp=propName;
        parent()->setProperty(tmp.remove(' ').toLatin1().data(),promColor);
    });
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,colorButton);
}

void PanelPropertyEditorDialog::addEnum(const QString &propName, const int value)
{
    sabug<<"propName:"<<propName<<"value:"<<value;
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(propName);
    auto comboBox=new QComboBox(ui->tableWidget);
    if(propName=="Value Pos")
    {
        comboBox->addItems(QStringList()<<tr("Outside")<<tr("Inside"));
        sabug<<"(int)Qt::AlignRight:"<<(int)Qt::AlignRight;
        if(value==(int)Qt::AlignRight)
        {
            comboBox->setCurrentIndex(0);
        }
        else if(value==132)
        {
            comboBox->setCurrentIndex(1);
        }
        connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
        {
            auto tmp=propName;
            sabug<<"tmp:"<<tmp;
            Qt::Alignment pos=Qt::AlignRight;
            if(curIndex==0)
            {
                pos=Qt::AlignRight;
            }
            else if(curIndex==1)
            {
                pos=Qt::AlignHCenter;
            }
            sabug<<"pos:"<<(int)pos;
            parent()->setProperty(tmp.remove(' ').toLatin1().data(),(int)pos);
        });
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    }
    else if(propName=="Orientation")
    {
        comboBox->addItems(QStringList()<<tr("Vertical")<<tr("Horizontal"));
        comboBox->setCurrentIndex(value);
        connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
        {
            auto tmp=propName;
            sabug<<"tmp:"<<tmp;
            Qt::Orientation orientation=Qt::Horizontal;
            if(curIndex==0)
            {
                orientation=Qt::Vertical;
            }
            else if(curIndex==1)
            {
                orientation=Qt::Horizontal;
            }
            parent()->setProperty(tmp.remove(' ').toLatin1().data(),(int)orientation);
        });
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    }
}

void PanelPropertyEditorDialog::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    auto propName=ui->tableWidget->item(item->row(),0)->text().remove(' ');
    auto value=item->text();
    parent()->setProperty(propName.toLatin1().data(),value);
}
