#include "signalframelayout.h"
#include "ui_signalframelayout.h"
#include <QTimer>

SignalFrameLayout::SignalFrameLayout(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SignalFrameLayout)
{
    ui->setupUi(this);
}

SignalFrameLayout::~SignalFrameLayout()
{
    delete ui;
}

void SignalFrameLayout::setRowCount(int rowCount)
{
    ui->tableWidget->setRowCount(rowCount);
    ui->tableWidget->setColumnCount(8);

    QStringList horizontalLabels;
    for (int i = 7; i >= 0; i--)
    {
        horizontalLabels << QString::number(i);
    }
    ui->tableWidget->setHorizontalHeaderLabels(horizontalLabels);
    QStringList verticalLabels;
    for (int i = 0; i < rowCount; i++)
    {
        verticalLabels << QString::number(i);
    }
    ui->tableWidget->setVerticalHeaderLabels(verticalLabels);

    for (int row = 0; row < rowCount; row ++)
    {
        int realCol = 0;
        for (int col = 7; col >= 0; col --)
        {
            QTableWidgetItem* item = new QTableWidgetItem(QString::number(row * 8 + col));
            item->setTextAlignment(Qt::AlignBottom | Qt::AlignRight);
            ui->tableWidget->setItem(row, realCol++, item);
        }
    }
}

void SignalFrameLayout::setLayout(int startBit, int signalLength)
{
    ui->tableWidget->clearSelection();
    int row = startBit / 8;
    int col = startBit % 8;
    int startCol = 8 - col - 1;
    for (int i = 0; i < signalLength; i++)
    {
        ui->tableWidget->item(row, startCol--)->setSelected(true);
        if (startCol == -1)
        {
            startCol = 7;
            row++;
        }
    }
}

void SignalFrameLayout::resizeEvent(QResizeEvent *event)
{
    int currentRowCount = ui->tableWidget->rowCount();
    if (currentRowCount > 0) {
        // 复用setRowCount逻辑，但先跳过内容填充（避免重复创建item）
        // 此处可优化为单独的"更新尺寸"方法，减少冗余
        QTimer::singleShot(0, this, [this, currentRowCount]() {
            int contentWidth = ui->tableWidget->viewport()->width();
            int contentHeight = ui->tableWidget->viewport()->height();
            const int colCount = 8;
            int itemWidth = contentWidth / colCount;
            int widthRemainder = contentWidth % colCount;
            int itemHeight = currentRowCount > 0 ? (contentHeight / currentRowCount) : 0;
            int heightRemainder = contentHeight % currentRowCount;

            for (int i = 0; i < colCount; i++) {
                int finalWidth = itemWidth;
                if (i == colCount - 1) {
                    finalWidth += widthRemainder;
                }
                ui->tableWidget->setColumnWidth(i, finalWidth);
            }

            for (int i = 0; i < currentRowCount; i++) {
                int finalHeight = itemHeight;
                if (i == currentRowCount - 1) {
                    finalHeight += heightRemainder;
                }
                ui->tableWidget->setRowHeight(i, finalHeight);
            }
        });
    }
}
