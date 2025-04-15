#ifndef SERVICEPROPERTIESDIALOG_H
#define SERVICEPROPERTIESDIALOG_H

#include <QDialog>
#include <QStandardItemModel>

namespace Ui {
class ServicePropertiesDialog;
}

class ServicePropertiesDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ServicePropertiesDialog(const QString &fileNm, const QString &serviceName, QWidget *parent = nullptr);
    ~ServicePropertiesDialog();
    void updateServicePropertiesDialogUI();
    int exec() override;

private:
    Ui::ServicePropertiesDialog *ui;
    QStandardItemModel *p_Model = nullptr;
    QString m_ServiceName;
    QString m_fileName;

};

#endif // SERVICEPROPERTIESDIALOG_H
