#pragma once
#include<QMainWindow>
#include<QTreeWidgetItem>
#include<QSettings>
#include<QList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void initUi();

private slots:
    void on_action_newEcu_triggered();

    void on_action_newEcuFromA2l_triggered();

    void on_treeWidget_explorer_itemClicked(QTreeWidgetItem *item, int column);

    void on_treeWidget_explorer_customContextMenuRequested(const QPoint &pos);

private:
    void addSubItem(QTreeWidgetItem *parentItem);
    void addCalibrationItem(QTreeWidgetItem *parentItem);
    void addMeasurementItem(QTreeWidgetItem *parentItem);
    bool removeEcu(QTreeWidgetItem *ecuItem);
    bool addItem2CGroup(QTreeWidgetItem *caliItem);
    bool addItem2MGroup(QTreeWidgetItem *measureItem);
    Ui::MainWindow *ui;
    QList<QWidget*> m_stackedWidgetList;

};
