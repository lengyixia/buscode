#pragma once
#include"GlobalDefine.h"
#include<QDialog>
#include<QTableWidgetItem>
#include<QTimer>
#include<QPointer>
#include<QMap>
#include<QStringList>
namespace Ui {
class PanelPropertyEditorDialog;
}

class PanelPropertyEditorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PanelPropertyEditorDialog(QWidget *module);
    ~PanelPropertyEditorDialog();
    void resizeToContent();
    void editInt(const QString &propName,
                 const int &value,
                 const int &singleStep=1,
                 const int &minimum=-16777215,
                 const int &maximum=16777215);
    void editStr(const QString &propName,
                 const QString &value,
                 bool displayOnly=false);
    void editColor(const QString &propName,
                   const QColor originalValue,
                   const QString &colorName="",
                   bool displayOnly=false);
    void editEnum(const QString &propName,
                  const QString curValue,
                  const QMap<QString,int> valueMap=QMap<QString,int>());//改成pair string value

    void editLineEdit(const QString &propName,
                      const QString &value);
    void insertSplitLine(const QString &lineName);

private slots:
    void on_tableWidget_itemChanged(QTableWidgetItem *item);
    void onItemDoubleClicked(int row, int column);
private:
    Ui::PanelPropertyEditorDialog *ui;
    QTimer m_timer;
    QPointer<QWidget> mp_module=nullptr;
    QStringList secondColumnValues;
//    QMap<int,QString> maplist;
signals:
    void propertyChanged(const QString&,const QString& nmae);
//    void imagePathChanged(const QString &path);
};

