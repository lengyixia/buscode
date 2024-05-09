#ifndef FilterWidget_H
#define FilterWidget_H
#include"wizbus_types.h"
#include <QWidget>
#include<QMenu>
#include<QHash>
#include<QPointer>
#include<QThread>
#include<QTreeWidgetItem>
QT_BEGIN_NAMESPACE
namespace Ui { class FilterWidget; }
QT_END_NAMESPACE
/**
 * @brief The FilterWidget class
 * 主界面类
 */
class FilterWidget : public QWidget
{
    Q_OBJECT

public:
    FilterWidget(QWidget *parent = nullptr);
    ~FilterWidget();

private:
    Ui::FilterWidget *ui;
    QList<QTreeWidgetItem*> m_canList;
    QList<QTreeWidgetItem*> m_linList;
    QList<QTreeWidgetItem*> m_fxrList;
    void initUI();
    void onPortNamesChanged(const char* nameList);//端口变化处理


private slots:

};
#endif // FilterWidget_H
