#ifndef MAPPINGPAGE_H
#define MAPPINGPAGE_H

#include <QWidget>
#include <QDialog>

namespace Ui {
class MappingPage;
}
class MappingLoadRow;

class MappingPage : public QDialog
{
    Q_OBJECT
public:
    explicit MappingPage(QWidget *parent = nullptr);
    ~MappingPage();

public slots:
    void onCanNumChange(int num);

private slots:
    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

protected:
    void showEvent(QShowEvent *) override;

private:
    Ui::MappingPage *ui;
    QList<MappingLoadRow*> m_mappingLoadRowList;
};

#endif // MAPPINGPAGE_H
