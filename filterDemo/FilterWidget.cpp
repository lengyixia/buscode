#include"FilterWidget.h"
#include"ui_FilterWidget.h"
#include"wizbus_basic_c++.h"
#include"wizbus_basic.h"
#include"lasaLog.h"
#include"wizbus_can.h"
#include"wizbus_error.h"
#include"wizbus_docan.h"
#include"wizbus_dolin.h"
#include"wizbus_lin.h"
#include"DataReceiver.h"
#include<QMenu>
#include<QAction>
#include<QMouseEvent>
#include<QMessageBox>
#include<QFileDialog>
#include<QTimer>

EcuWidget::EcuWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EcuWidget)
{
    ui->setupUi(this);
    setWindowTitle(tr("FilterWidget"));

}

EcuWidget::~EcuWidget()
{

    delete ui;
}
