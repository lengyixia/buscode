#pragma once

#include <QDialog>

namespace Ui {
class CellEditorDialog;
}

/**
 * @brief The CellEditorDialog class
 * 编辑表格的对话框
 */
class CellEditorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CellEditorDialog(QWidget *parent = nullptr);
    ~CellEditorDialog();
    void clearContent();
    void setContent(const QString & cellContent);
    QString getContent() const;

private:
    Ui::CellEditorDialog *ui;
};

