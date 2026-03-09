#include "messagesettings.h"
#include "ui_messagesettings.h"
#include "configframemodel.h"
#include "editframedialog.h"
#include <QTimer>

MessageSettings::MessageSettings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MessageSettings)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle("Message Settings");
    initModel();
}

MessageSettings::~MessageSettings()
{
    delete ui;
}

void MessageSettings::resizeEvent(QResizeEvent *event)
{
    QTimer::singleShot(0, this, [this]() {
        int availableWidth = ui->tableView->viewport()->width();
        int columnCount = ui->tableView->model()->columnCount();
        if (columnCount == 0) return;

        int columnWidth = availableWidth / columnCount;
        int columnWidthExt = availableWidth % columnCount;
        for (int col = 0; col < columnCount; ++col) {
            if (col == (columnCount - 1))
            {
                ui->tableView->setColumnWidth(col, columnWidth + columnWidthExt);
            }
            else
            {
                ui->tableView->setColumnWidth(col, columnWidth);
            }
        }
    });
}

void MessageSettings::initModel()
{
    ConfigFrameModel *model = new ConfigFrameModel(m_frameList);
    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeMode::Stretch);
}

void MessageSettings::on_tb_addMessage_clicked()
{
    dynamic_cast<ConfigFrameModel*>(ui->tableView->model())->appendNewRow(m_frameList.size());
}

void MessageSettings::on_tb_deleteMessage_clicked()
{

}

void MessageSettings::on_tableView_doubleClicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;
    int row = index.row();
    if (row > (m_frameList.size() - 1))
        return;
    auto frame = m_frameList[row];
    EditFrameDialog dialog(frame);
    dialog.getFrameInfo();
}
