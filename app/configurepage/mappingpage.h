#ifndef MAPPINGPAGE_H
#define MAPPINGPAGE_H

#include <QWidget>
#include <QDialog>

namespace Ui {
class MappingPage;
}

class MappingPage : public QDialog
{
    Q_OBJECT

public:
    explicit MappingPage(QWidget *parent = nullptr);
    ~MappingPage();

private slots:
    void onCanNumChange(int num);

private:
    Ui::MappingPage *ui;
};

#endif // MAPPINGPAGE_H
