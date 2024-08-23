#include "MainWindow.h"
#include "ui_MainWindow.h"
#include"GlobalDefine.h"
#include"lasaLog.h"
#include"EcuWidget.h"
#include"A2lWidget.h"
#include"MemoryWidget.h"
#include"MCWidget.h"
#include<QDir>
#include<QFileDialog>
#include<QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    initUi();
    ui->stackedWidget_main->setAcceptDrops(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initUi()
{
    setWindowTitle(tr("DY Cali Tool"));
}


void MainWindow::on_action_newEcu_triggered()
{
    auto newEcu{new QTreeWidgetItem{ui->treeWidget_explorer,
                    QStringList()<<tr("ECU%1").arg(ui->treeWidget_explorer->topLevelItemCount()+1),(int)ExplorerItemType::ECU}};
    newEcu->setData(0,Qt::UserRole,"ECU%1"+QString::number(ui->treeWidget_explorer->topLevelItemCount()+1));
    ui->treeWidget_explorer->addTopLevelItem(newEcu);
    addSubItem(newEcu);

    auto ecuWidget{new EcuWidget};
    m_stackedWidgetList.append(ecuWidget);
    ecuWidget->setWindowTitle(newEcu->data(0,Qt::UserRole).toString());
    ui->stackedWidget_main->addWidget(ecuWidget);
    ui->stackedWidget_main->setCurrentWidget(ecuWidget);
    ui->treeWidget_explorer->expandAll();
}

void MainWindow::addSubItem(QTreeWidgetItem *parentItem)
{
    auto item0{new QTreeWidgetItem{parentItem,QStringList()<<tr("A2l File"),(int)ExplorerItemType::A2lFile}};
    item0->setData(0,Qt::UserRole,"A2l File");
    auto item1{new QTreeWidgetItem{parentItem,QStringList()<<tr("Memory"),(int)ExplorerItemType::Memory}};
    item1->setData(0,Qt::UserRole,"Memory");
    auto item2{new QTreeWidgetItem{parentItem,QStringList()<<tr("Measurement"),(int)ExplorerItemType::Measurement}};
    item2->setData(0,Qt::UserRole,"MC");
    addMeasurementItem(item2);
    auto item3{new QTreeWidgetItem{parentItem,QStringList()<<tr("Calibration"),(int)ExplorerItemType::Calibration}};
    item3->setData(0,Qt::UserRole,"MC");
    addCalibrationItem(item3);
    auto item4{new QTreeWidgetItem{parentItem,QStringList()<<tr("Measurement Group"),(int)ExplorerItemType::MeasurementGroup}};
    item4->setData(0,Qt::UserRole,"MC");
    auto item5{new QTreeWidgetItem{parentItem,QStringList()<<tr("Calibration Group"),(int)ExplorerItemType::CalibrationGroup}};
    item5->setData(0,Qt::UserRole,"MC");

    auto subItemWidget0{new A2lWidget};
    m_stackedWidgetList.append(subItemWidget0);
    subItemWidget0->setWindowTitle(parentItem->data(0,Qt::UserRole).toString()+item0->data(0,Qt::UserRole).toString());
    ui->stackedWidget_main->addWidget(subItemWidget0);
    auto subItemWidget1{new MemoryWidget};
    m_stackedWidgetList.append(subItemWidget1);
    subItemWidget1->setWindowTitle(parentItem->data(0,Qt::UserRole).toString()+item1->data(0,Qt::UserRole).toString());
    ui->stackedWidget_main->addWidget(subItemWidget1);
    auto subItemWidget2{new MCWidget};
    subItemWidget2->setAcceptDrops(true);
    m_stackedWidgetList.append(subItemWidget2);
    subItemWidget2->setWindowTitle(parentItem->data(0,Qt::UserRole).toString()+item2->data(0,Qt::UserRole).toString());
    ui->stackedWidget_main->addWidget(subItemWidget2);
}

void MainWindow::addCalibrationItem(QTreeWidgetItem *parentItem)
{
    auto item0{new QTreeWidgetItem{parentItem,QStringList()<<tr("Calibration Item 0"),(int)ExplorerItemType::CalibrationItem}};
    item0->setData(0,Qt::UserRole,"MC");
    auto item1{new QTreeWidgetItem{parentItem,QStringList()<<tr("Calibration Item 1"),(int)ExplorerItemType::CalibrationItem}};
    item1->setData(0,Qt::UserRole,"MC");
    auto item2{new QTreeWidgetItem{parentItem,QStringList()<<tr("Calibration Item 2"),(int)ExplorerItemType::CalibrationItem}};
    item2->setData(0,Qt::UserRole,"MC");
}

void MainWindow::addMeasurementItem(QTreeWidgetItem *parentItem)
{
    auto item0{new QTreeWidgetItem{parentItem,QStringList()<<tr("Measurement Item 0"),(int)ExplorerItemType::MeasurementItem}};
    item0->setData(0,Qt::UserRole,"MC");
    auto item1{new QTreeWidgetItem{parentItem,QStringList()<<tr("Measurement Item 1"),(int)ExplorerItemType::MeasurementItem}};
    item1->setData(0,Qt::UserRole,"MC");
    auto item2{new QTreeWidgetItem{parentItem,QStringList()<<tr("Measurement Item 2"),(int)ExplorerItemType::MeasurementItem}};
    item2->setData(0,Qt::UserRole,"MC");
}

void MainWindow::on_action_newEcuFromA2l_triggered()
{
    QSettings settings(qApp->organizationName(), qApp->applicationName());
    QString path = settings.value("currentA2lPath",QDir::currentPath()).toString();

    const QStringList files =
            QFileDialog::getOpenFileNames(this,
                                          tr("select an Asap file (A2L)"), path,
                                          tr("ASAP files (*.a2l);;all files (*.*)"));
    for(auto const &item:files)
    {
        QFileInfo info{item};
        auto newEcu{new QTreeWidgetItem{ui->treeWidget_explorer,
                        QStringList()<<info.baseName(),(int)ExplorerItemType::ECU}};
        newEcu->setData(0,Qt::UserRole,info.baseName());
        addSubItem(newEcu);

        auto ecuWidget{new EcuWidget};
        m_stackedWidgetList.append(ecuWidget);
        ecuWidget->setWindowTitle(newEcu->data(0,Qt::UserRole).toString());
        ui->stackedWidget_main->addWidget(ecuWidget);
        ui->stackedWidget_main->setCurrentWidget(ecuWidget);
        settings.setValue("currentA2lPath",info.path());
    }
    ui->treeWidget_explorer->expandAll();
}

void MainWindow::on_treeWidget_explorer_itemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    if(item==nullptr)
        return;
    if(item->type()==(int)ExplorerItemType::MeasurementItem||item->type()==(int)ExplorerItemType::CalibrationItem)
    {
        item=item->parent();
    }
    auto key{item->data(0,Qt::UserRole).toString()};
    if(item->type()!=(int)ExplorerItemType::ECU)
    {
        key.prepend(item->parent()->data(0,Qt::UserRole).toString());
    }
    for(auto &widget:m_stackedWidgetList)
    {
        if(widget->windowTitle()==key)
        {
            ui->stackedWidget_main->setCurrentWidget(widget);
        }
    }
}
