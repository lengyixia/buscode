#include "editframedialog.h"
#include "ui_editframedialog.h"
#include <QTimer>
#include "configframe.h"
#include "configsignalmodel.h"
#include "editsignaldialog.h"
#include "configsignal.h"
#include "iomapping.h"

EditFrameDialog::EditFrameDialog(ConfigFrame *frame, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditFrameDialog), p_frame(frame)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle("Edit Frame");
    ui->widget->setRowCount(3);
    initUI();
}

EditFrameDialog::~EditFrameDialog()
{
    delete ui;
}

void EditFrameDialog::getFrameInfo()
{
    if (exec() != QDialog::Accepted)
        return;
    p_frame->setFrameName(ui->le_fName->text());
    p_frame->setFrameId(ui->le_fId->text().toUInt(nullptr, 16));
    p_frame->setMaxDlc(ui->sp_dlc->text().toUInt());
    p_frame->setIsUseCanFD(ui->cb_enableFD->isChecked());
    p_frame->setIsUseBrs(ui->cb_enableBrs->isChecked());
    p_frame->setFrameLength(ui->le_fLength->text().toUInt());
}

void EditFrameDialog::on_tb_addSignal_clicked()
{
    qobject_cast<ConfigSignalModel*>(ui->tableView->model())->appendNewRow(p_frame->getContainedSignals().size());
}

void EditFrameDialog::initFrameMappingPage()
{

}

void EditFrameDialog::initUI()
{
    ConfigSignalModel *model = new ConfigSignalModel(p_frame->getContainedSignals());
    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeMode::Stretch);
    ui->le_fName->setText(p_frame->getFrameName());
    ui->le_fId->setText(QString::number(p_frame->getFrameId(), 16));
    ui->sp_dlc->setValue(p_frame->getMaxDlc());
    ui->le_fLength->setText(QString::number(p_frame->getFrameLength()));
    ui->cb_enableFD->setChecked(p_frame->getIsUseCanFD());
    ui->cb_enableBrs->setChecked(p_frame->getIsUseBrs());
}

void EditFrameDialog::on_le_fLength_editingFinished()
{
    int length = ui->le_fLength->text().toUInt();
    ui->widget->setRowCount(length);
}

void EditFrameDialog::on_tableView_doubleClicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;
    int row = index.row();
    auto &configSignals = p_frame->getContainedSignals();
    if (row > (configSignals.size() - 1))
        return;
    auto &configSignal = configSignals[row];
    EditSignalDialog editSignal(configSignal);
    editSignal.getSignalInfo();
}

void EditFrameDialog::on_tableView_clicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;
    m_currentRow = index.row();
    auto &signal = p_frame->getContainedSignals()[m_currentRow];
    ui->widget->setLayout(signal->getStartbit(), signal->getSignalLength());
}

void EditFrameDialog::on_tb_ioMapping_clicked()
{
    auto currentIndex = ui->tableView->currentIndex();
    if (!currentIndex.isValid())
    {
        // 弹窗？
        return;
    }
    int row = currentIndex.row();
    auto &configSignal = p_frame->getContainedSignals()[row];
    IOMapping dialog(configSignal);
    dialog.getIOMappingInfo();
}
