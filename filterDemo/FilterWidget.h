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
#include<QGroupBox>
#include<QTableWidget>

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
    enum ItemType{CanTop=1,CanChild,LinTop,LinChild,FrTop,FrChild};
    Ui::FilterWidget *ui;
    QList<QTreeWidgetItem*> m_canList;
    QList<QTreeWidgetItem*> m_linList;
    QList<QTreeWidgetItem*> m_frList;
    QButtonGroup m_directionGroup;
    QButtonGroup m_modeGroup;
    QButtonGroup m_protocolGroup;
    QButtonGroup m_typeGroup;

    QButtonGroup m_linDirectionGroup;
    QButtonGroup m_linModeGroup;
    QButtonGroup m_linTypeGroup;

    QButtonGroup m_frDirectionGroup;
    QButtonGroup m_frModeGroup;
    QButtonGroup m_frTypeGroup;

    void initUI();
    void onPortNamesChanged(const char* nameList);//端口变化处理
    void canRefresh();
    void linRefresh();
    void frRefresh();
    void clearIdListTable(QTableWidget* idListTable);

private slots:
    void on_treeWidget_content_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous);
    void on_pushButton_canApply_clicked();
    void on_pushButton_canRefresh_clicked();
    void on_pushButton_canUinstall_clicked();
    void on_pushButton_newCanID_clicked();
    void on_tableWidget_canIdList_customContextMenuRequested(const QPoint &pos);
    void on_radioButton_canIdSegment_toggled(bool checked);
    void on_radioButton_canMask_toggled(bool checked);
    void on_radioButton_canIdList_toggled(bool checked);
    void on_radioButton_linIdSegment_toggled(bool checked);
    void on_radioButton_linMask_toggled(bool checked);
    void on_radioButton_linIdList_toggled(bool checked);
    void on_pushButton_linInstall_clicked();
    void on_pushButton_linRefresh_clicked();
    void on_pushButton_linUinstall_clicked();
    void on_pushButton_frRefresh_clicked();
    void on_pushButton_frUinstall_clicked();
    void on_pushButton_frInstall_clicked();
    void on_radioButton_frIdList_toggled(bool checked);
    void on_radioButton_frMask_toggled(bool checked);
    void on_radioButton_frIdSegment_toggled(bool checked);
    void on_pushButton_newfrID_clicked();
    void on_pushButton_newLinID_clicked();
    void on_tableWidget_linIdList_customContextMenuRequested(const QPoint &pos);
    void on_tableWidget_frIdList_customContextMenuRequested(const QPoint &pos);
};
#endif // FilterWidget_H
