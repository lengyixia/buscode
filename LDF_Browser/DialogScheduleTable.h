#ifndef DIALOGSCHEDULETABLE_H
#define DIALOGSCHEDULETABLE_H

#include <QDialog>

namespace Ui {
class DialogScheduleTable;
}

class DialogScheduleTable : public QDialog
{
    Q_OBJECT

public:
    explicit DialogScheduleTable(QWidget *parent = 0);
    Ui::DialogScheduleTable *ui;
    ~DialogScheduleTable();

private:

};

#endif // DIALOGSCHEDULETABLE_H
