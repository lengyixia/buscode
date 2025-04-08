#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTreeWidget>
#include <QMainWindow>
#include "someipfordy.h"
#include <arxmlfile.h>
#include "show.h"
#include <map>
#include <QStringListModel>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE
using namespace std;
struct FieldPara{
    ElementValueType valueType;
    double value;
    int16_t getter=-1;
    int16_t setter=-1;
    int16_t notifier=-1;
};
class QSpinBox;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_spinBox_12_valueChanged(int arg1);

    void valuechangedCb(uint16_t, uint16_t, const char*, const ElementValue *v);
    void setSpinBoxValue(QSpinBox*,int v);
    void onTreeClicked(QTreeWidgetItem *item, int column);

    void on_pushButton_5_clicked();

    void on_comboBox_3_currentTextChanged(const QString &arg1);

    void on_comboBox_2_currentTextChanged(const QString &arg1);

    void on_checkBox_5_clicked(bool checked);

    void on_pushButton_4_clicked();

    void on_spinBox_16_valueChanged(int arg1);

    void on_pushButton_6_clicked();

private:
    Ui::MainWindow *ui;
    ArxmlFile * ar;
    Show s;
    QTreeWidgetItem *Item = nullptr;

    map<string,FieldPara> ServiceFieldInfo;
    map<EventGroupId,vector<NotifierId>> EventGroupParamit;
    QStringListModel listModel;
    ByteArray testLightData;
};
#endif // MAINWINDOW_H
