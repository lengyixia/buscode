#pragma once
#include"GlobalDefine.h"
#include<QDialog>
#include<QTableWidgetItem>
#include<QTimer>
#include<QPointer>
#include<QMap>
#include<QColorDialog>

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
    void editBool(const QString &propName, const QString &displayValue, const bool &value,const QString &trueStr,const QString &falseStr);
    void editInt(const QString &propName,
                 const QString &displayValue,
                 const int &value,
                 const int &singleStep=1,
                 const int &minimum=-16777215,
                 const int &maximum=16777215);
    void editDouble(const QString &propName,
                    const QString &displayValue,
                    const double &value,
                    const double &singleStep=1,
                    const double &minimum=-16777215,
                    const double &maximum=16777215);
    void editStr(const QString &propName,
                 const QString &displayValue,
                 const QString &value,
                 bool displayOnly=false);
    void editStrByChoose(const QString &propName,
                         const QString &displayValue,
                        const QString &value,
                        const bool &isSignal=false,
                        const bool &hideLabel=true);
    void editColor(const QString &propName,
                   const QString &displayValue,
                   const QColor originalValue,
                   const QString &colorName="",
                   bool displayOnly=false);
//    void editFont(const QString &propName,
//                   const QString &displayValue,
//                   const QFont &originalValue,
//                   const QString &colorName="",
//                   bool displayOnly=false);
    void editEnum(const QString &propName,
                  const QString &displayValue,
                  const QString curValue,
                  const QMap<QString,int> valueMap=QMap<QString,int>());
    void editColorEnum(const QString &propName,
                       const QString &displayValue,
                       const QColor &color,
                       const QString curValue,
                       const QStringList& valueList=QStringList());
    void showStrList(const QString &propName,
                     const QString &displayValue,
                     const QString curValue,
                     const QStringList& valueList=QStringList());
    void editStrList(const QString &propName,
                     const QString &displayName,
                     const QString curValue,
                     const QStringList& valueList = QStringList());
//    void editLineEdit(const QString &propName,
//                      const QString &displayValue,
//                      const int &value);//radiobutton专属

//    void editLineEdit2(const QString &propName,
//                       const QString &displayValue,
//                       const QString &value);//radiobutton改名功能
    void editPath(const QString &propName,
                  const QString &displayValue,
                  const QString &value);//ImageItem专属

    void editCheck(const QString &propName,
                   const QString &displayValue,
                   const QStringList &map,
                   const QString &value);//checkbox专属
    void editMap(const QString &propName,const QString &displayValue,QMap<QString,double> &map);
    void insertSplitLine(const QString &lineName);
    void editFont(const QString &propName,const QString &displayValue,const QFont &originalValue);

    void clearContent();
    void closeEvent(QCloseEvent *event) override;
    int getTableRowCount() const;

signals:
    void openPanelSiganelSelect();
    void refresh();
    void colorChanged(const QString &propertyName, const QColor &newColor);

private slots:
    void on_tableWidget_itemChanged(QTableWidgetItem *item);
    //void onItemDoubleClicked(int row, int column);
private:
    Ui::PanelPropertyEditorDialog *ui;
    QTimer m_timer;
    QPointer<QWidget> mp_module=nullptr;
    QColor m_selectedColor=QColor(Qt::black);

protected:
    //bool event(QEvent *event) override;
//    void resizeEvent(QResizeEvent *event) override;

signals:
    void propertyChanged(const QString&,const QString& nmae);
    void closed();
    //    void imagePathChanged(const QString &path);
};

