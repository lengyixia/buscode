#ifndef EDITFRAMEDIALOG_H
#define EDITFRAMEDIALOG_H

#include <QDialog>
#include <QKeyEvent>

class ConfigFrame;

namespace Ui {
class EditFrameDialog;
}

class EditFrameDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditFrameDialog(ConfigFrame *frame, QWidget *parent = nullptr);
    ~EditFrameDialog();
    void getFrameInfo();

private slots:
    void on_tb_addSignal_clicked();
    void initFrameMappingPage();
    void on_le_fLength_editingFinished();

    void on_tableView_doubleClicked(const QModelIndex &index);

    void on_tableView_clicked(const QModelIndex &index);

    void on_tb_ioMapping_clicked();

private:
    Ui::EditFrameDialog *ui;
    ConfigFrame *p_frame = nullptr;
    int m_currentRow = -1;
    void initUI();
};

#endif // EDITFRAMEDIALOG_H
