#ifndef VBFFILEMANAGERDIALOG_H
#define VBFFILEMANAGERDIALOG_H

#include <QDialog>
#include "globaldefine.h"

namespace Ui {
class VbfFileManagerDialog;
}

class VbfFileManagerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VbfFileManagerDialog(QList<VBFFileInfoToDownLoad> &vbfInfoList, QWidget *parent = nullptr);
    ~VbfFileManagerDialog();
    void removeObjVbfFile(const QString &vbfPath);

private slots:
    void on_toolButton_addfile_clicked();

    void on_toolButton_deletefile_clicked();

    void on_toolButton_upperfile_clicked();

    void on_toolButton_flashingFileConfig_clicked();

    void on_treeWidget_fileList_clicked(const QModelIndex &index);

private:
    Ui::VbfFileManagerDialog *ui;
    QList<VBFFileInfoToDownLoad> &m_vbfInfoList;
    void initParameter();

    void flushUiByVbfFile(int row);
};

#endif // VBFFILEMANAGERDIALOG_H
