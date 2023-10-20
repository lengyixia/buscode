#ifndef CONFIGUREPAGE_H
#define CONFIGUREPAGE_H

#include <QWidget>
#include "deviceconfig.h"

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

    int cannums = 0;
private slots:
    void onTopBtnsClicked(int idx);
//    void on_treeWidget_itemClicked(QTreeWidgetItem *item, int column);
    void canNumchange(int nums);
private:
    Ui::ConfigurePage *ui;
    QButtonGroup *m_topBtnGroup = nullptr;
    DeviceConfig *m_devConfig = nullptr;
};

#endif // CONFIGUREPAGE_H
