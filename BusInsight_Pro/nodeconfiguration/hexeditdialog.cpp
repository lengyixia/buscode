#include "hexeditdialog.h"
#include "ui_hexeditdialog.h"
#include "hexitemmodel.h"

static const QString g_style = \
    "QTableView {\
        padding: 2px;\
        background-color: rgb(220, 220, 220);\
    }\
    QHeaderView::section {\
        border: 1px solid;\
        border-top-color: rgb(255, 255, 255);\
        border-bottom-color: rgb(128, 128, 128);\
        border-left-color: rgb(255, 255, 255);\
        border-right-color: rgb(128, 128, 128);\
    }\
    QTableView::item {\
        color: black;\
        border: 1px solid;\
        border-top-color: rgb(255, 255, 255);\
        border-bottom-color: rgb(128, 128, 128);\
        border-left-color: rgb(255, 255, 255);\
        border-right-color: rgb(128, 128, 128);\
        background-color: rgb(220, 220, 220);\
    }";

HexEditDialog::HexEditDialog(QByteArray *byteSource,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HexEditDialog)
{
    ui->setupUi(this);
    this->setStyleSheet(g_style);

    /// @date: 2023.04.24 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font;
    font.setPixelSize(15);
    font.setBold(false);
    ui->lblLeft->setFont(font);
    ui->lblRight->setFont(font);
    ui->tableView->setFont(font);

    //QByteArray ba = QByteArrayLiteral("\x11\x22\x33\x44\x55\x66\x77\x88\x99");
    m_hexItemModel = new HexItemModel(byteSource, this);
    //如果是flexray的话，会用到这个信号
    connect(m_hexItemModel,&HexItemModel::dataChanged,this,&HexEditDialog::dataChanged);
    ui->tableView->setModel(m_hexItemModel);

    HexDelegate *delegate = new(std::nothrow) HexDelegate(8, this);
    if (delegate != nullptr) {
        delegate->setHexModel(m_hexItemModel);
        ui->tableView->setItemDelegate(delegate);
    }

    for (int i = 0; i < 8; i++) {
        ui->tableView->setColumnWidth(i, 32);
    }
}

HexEditDialog::~HexEditDialog()
{
    delete ui;
}
