#pragma once
#include<QDialog>
#include<QTreeWidgetItem>

namespace Ui {
class HelpDialog;
}

class HelpDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HelpDialog(QWidget *parent = nullptr);
    ~HelpDialog();
    void scrollToStr(const QString &content);
    QString getHelpContent();

private slots:
    void on_lineEditFilter_editingFinished();

    void on_treeWidgetContents_itemClicked(QTreeWidgetItem *item, int column);

    void on_lineEditFilter_textChanged(const QString &arg1);

private:
    void initUi();
    Ui::HelpDialog *ui;
};

