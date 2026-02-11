#ifndef VBFFILEMANAGERDIALOG_H
#define VBFFILEMANAGERDIALOG_H

#include <QDialog>
#include "globaldefine.h"
#include "debusudsdownloaderlib.h"

class QTreeWidgetItem;

namespace Ui {
class VbfFileManagerDialog;
}

class VbfFileManagerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VbfFileManagerDialog(QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle>> &vbfPairList, QWidget *parent = nullptr);
    ~VbfFileManagerDialog();

private slots:
    void on_toolButton_addfile_clicked();
    void on_toolButton_deletefile_clicked();
    void on_toolButton_upperfile_clicked();
    void on_toolButton_flashingFileConfig_clicked();

    void on_treeWidget_fileList_itemClicked(QTreeWidgetItem *item, int column);

private:
    Ui::VbfFileManagerDialog *ui;
    void initParameter();
    QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle>> &m_vbfPairList;
};

#endif // VBFFILEMANAGERDIALOG_H
