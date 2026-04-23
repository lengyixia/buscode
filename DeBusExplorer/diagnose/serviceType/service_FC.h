#ifndef SERVICE_FC_H
#define SERVICE_FC_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_FC;
}

class Service_FC :public ServiceBase
{
    Q_OBJECT

public:

    explicit Service_FC(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FC();
    static void startDiagnose(int protocol,const QByteArray &name,int option,DiagnoseScriptPara &scriptPara,ModelItem *tmpitem);

private slots:
    void on_pbLoadAlgrthmScript0xFC_clicked();
    void on_cmbAccessTypeReqSeed0xFC_currentIndexChanged(int index);
    void on_cmbAccessTypeSendKey0xFC_currentIndexChanged(int index);
    void on_ckSuppressPosRes0xFC_toggled(bool checked);
    void on_leDataRecord0xFC_editingFinished();
    void on_cmbLoadKeyBy0xFC_currentIndexChanged(int index);
    void on_leKey0xFC_editingFinished();
    void on_lineEdit_Cariant_editingFinished();

    void on_lineEdit_Option_editingFinished();

private:
    Ui::Service_FC *ui;
    QByteArray keyArr;

    void initPageInfo();
    void updateFocusUserDefineData(int index);
    static void assertRet(DiagnoseWindow *window,int retVal);
};

#endif // SERVICE_FC_H
