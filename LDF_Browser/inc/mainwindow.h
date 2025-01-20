#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QModelIndex>
#include <QStandardItemModel>
#include "inc/LDF.h"
#include "inc/File.h"
#include "DialogScheduleTable.h"
#include "ui_DialogScheduleTable.h"
#include <QLabel>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    Vector::LDF::File newfile;
    QStandardItemModel *tab1TreeModel = new QStandardItemModel;
    QStandardItemModel *tab2TreeModel = new QStandardItemModel;
    QStandardItemModel *tableModel = new QStandardItemModel;
    QStandardItemModel *FrmattriTableModel = new QStandardItemModel;
    QStandardItemModel *ScheattrTableModel = new QStandardItemModel;

public:
    explicit MainWindow(QWidget *parent = 0);
    void showDiagnosticFramesMaster();
    void showDiagnosticFramesSlave();
    void addDiagnosticFrames(QStandardItem *parentItem);
    void showEventTriggerAddtributes(const QModelIndex &index);
    void addMasterReq(QStandardItem *Item);
    void addSlaveResp(QStandardItem *Item);
    void addSlaveInfo(QStandardItem *Item,QString nodeName);
    void addNodeMasterReq();
    void addNodeSlaveResp();
    void openDbFile(const QString fileName = QString());
//自定义
  //  QString getFile(){return m_filePath;}
    ~MainWindow();
private slots:
    void openFileTrigger();
    void showFramesAttributes(const QModelIndex &index);
    void showEncodingAttributes(const QModelIndex &index);
    void showScheduleTables();
    void showScheTabAttributes(QModelIndex index);
    void showSignalAttributes(QModelIndex index);
    void clearContent();

private:
    Ui::MainWindow *ui;
    DialogScheduleTable *dialogSchTab = new DialogScheduleTable;
    QLabel *lbLINProtocol = new QLabel;
    QLabel *lbLINSpeed = new QLabel;
    QLabel *lbMaster = new QLabel;
    QLabel *lbJitter = new QLabel;
    QLabel *lbTimebase = new QLabel;
    QString path;

};

#endif // MAINWINDOW_H
