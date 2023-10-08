#ifndef CONFIGUREPAGE_H
#define CONFIGUREPAGE_H

#include <QWidget>
class QButtonGroup;
class QTreeWidgetItem;

namespace Ui {
class ConfigurePage;
}

class ConfigurePage : public QWidget
{
    Q_OBJECT
public:
    explicit ConfigurePage(QWidget *parent = nullptr);
    ~ConfigurePage();

private slots:
    void onTopBtnsClicked(int idx);
    void on_treeWidget_itemClicked(QTreeWidgetItem *item, int column);

private:
    Ui::ConfigurePage *ui;
    QButtonGroup *m_topBtnGroup = nullptr;
};

#endif // CONFIGUREPAGE_H
