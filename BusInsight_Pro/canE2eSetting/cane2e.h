#ifndef CANE2E_H
#define CANE2E_H

#include <QDialog>
#include <QRegularExpression>
#include <QLineEdit>
#include "projectobject.h"
#include "appsingleton.h"

#include "busdataframe.h"

namespace Ui {
class CanE2e;
}

class CanE2e : public QDialog
{
    Q_OBJECT
public:
    explicit CanE2e(QWidget *parent = nullptr);
    ~CanE2e();

    void updateLineEditValue(QLineEdit *lineEdit, quint16 value);

private slots:
    void on_buttonBox_accepted();
    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

    void on_pushButton_clicked();

private:
    Ui::CanE2e *ui;
    WB_HANDLE m_blf;
    bool isfile = true;
};

#endif // CANE2E_H
