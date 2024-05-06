#ifndef HEXEDITDIALOG_H
#define HEXEDITDIALOG_H

#include <QDialog>
class HexItemModel;

namespace Ui {
class HexEditDialog;
}

class HexEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit HexEditDialog(QByteArray *byteSource,QWidget *parent = nullptr);
    ~HexEditDialog();

signals:
    void dataChanged();

private:
    Ui::HexEditDialog *ui;
    HexItemModel *m_hexItemModel;
};

#endif // HEXEDITDIALOG_H
