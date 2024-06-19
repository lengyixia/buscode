#pragma once

#include <QDialog>

namespace Ui {
class PanelPropertyEditorDialog;
}

class PanelPropertyEditorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PanelPropertyEditorDialog(QWidget *parent = nullptr);
    ~PanelPropertyEditorDialog();
    void setData(const QHash<QString,QVariant>& properties);

private:
    Ui::PanelPropertyEditorDialog *ui;
};

