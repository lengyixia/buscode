#ifndef GETSELECTSLOTSDIALOG_H
#define GETSELECTSLOTSDIALOG_H

#include <QDialog>
#include <cstdint>
#include <QList>
using namespace std;

namespace Ui {
class GetSelectSlotsDialog;
}

class GetSelectSlotsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GetSelectSlotsDialog(const QStringList &maskList, bool flag, QWidget *parent = nullptr);
    QList<uint8_t> getSelectSlots();
    QList<uint8_t> getSelectSlotsExt();
    ~GetSelectSlotsDialog();

private:
    Ui::GetSelectSlotsDialog *ui;
};

#endif // GETSELECTSLOTSDIALOG_H
