#ifndef FilterWidget_H
#define FilterWidget_H
#include"wizbus_types.h"
#include <QWidget>
#include<QMenu>
#include<QHash>
#include<QPointer>
#include<QThread>
#include<QTreeWidgetItem>
#include<QButtonGroup>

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
    enum ItemType{CanTop=1,CanChild,LinTop,LinChild,FxrTop,FxrChild};
    Ui::FilterWidget *ui;
    QList<QTreeWidgetItem*> m_canList;
    QList<QTreeWidgetItem*> m_linList;
    QList<QTreeWidgetItem*> m_fxrList;
    QButtonGroup m_directionGroup;
    QButtonGroup m_modeGroup;
    QButtonGroup m_protocolGroup;
    QButtonGroup m_typeGroup;


    void initUI();
    void onPortNamesChanged(const char* nameList);//端口变化处理


private slots:

    void on_treeWidget_content_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous);
    void on_pushButton_canApply_clicked();
};
#endif // FilterWidget_H
