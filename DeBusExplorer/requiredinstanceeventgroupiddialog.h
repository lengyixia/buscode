#ifndef REQUIREDINSTANCEEVENTGROUPIDDIALOG_H
#define REQUIREDINSTANCEEVENTGROUPIDDIALOG_H

#include <QDialog>
#include <QList>
#include <QString>

namespace Ui {
class RequiredInstanceEventGroupIdDialog;
}

class RequiredInstanceEventGroupIdDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RequiredInstanceEventGroupIdDialog(const QList<QString>& eventGrpIds, QWidget *parent = nullptr);
    ~RequiredInstanceEventGroupIdDialog();
    int getComboxStr(QString &selectEventGrp);

private:
    Ui::RequiredInstanceEventGroupIdDialog *ui;

private:
    void fillEventGroupIdCombox(const QList<QString>& eventGrpIds);

};

#endif // REQUIREDINSTANCEEVENTGROUPIDDIALOG_H
