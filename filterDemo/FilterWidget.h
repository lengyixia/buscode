#ifndef ECUWIDGET_H
#define ECUWIDGET_H
#include"wizbus_types.h"
#include <QWidget>
#include<QMenu>
#include<QHash>
#include<QPointer>
#include<QThread>

QT_BEGIN_NAMESPACE
namespace Ui { class EcuWidget; }
QT_END_NAMESPACE
/**
 * @brief The EcuWidget class
 * 主界面类
 */
class EcuWidget : public QWidget
{
    Q_OBJECT

public:
    EcuWidget(QWidget *parent = nullptr);
    ~EcuWidget();

private:
    Ui::EcuWidget *ui;


private slots:

};
#endif // ECUWIDGET_H
