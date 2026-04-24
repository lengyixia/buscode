#ifndef MAPPINGPAGE_H
#define MAPPINGPAGE_H

#include <QDialog>
#include "channel.h"

namespace Ui {
class MappingPage;
}
class MappingLoadRow;
class QVBoxLayout;



//该类对应着程序的“通道映射”界面
//主要功能：为项目中的虚拟端口绑定一个真实的设备端口
class MappingPage : public QDialog
{
    Q_OBJECT
public:
    explicit MappingPage(QWidget *parent = nullptr);
    ~MappingPage();

    void resetMapping(const QMap<QString,QString> &vrMap);

    void setBindChannelWhenOpen(ChannelType, const QStringList &list);
    void autoBind();

protected:
    void showEvent(QShowEvent *) override;

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);
    void onA2BNumChange(int num);

    void on_autoBtn_clicked();
    void on_okBtn_clicked();
    void on_closeBtn_clicked();

    void on_canNumberSbox_editingFinished();

    void on_linNumberSbox_editingFinished();

    void on_frNumberSbox_editingFinished();

    void on_ethNumberSbox_editingFinished();

    void on_a2bNumberSbox_editingFinished();

    void on_unbindAllChannel_clicked();

private:
    void bindAll();
    void setControlRowNum(ChannelType type,QVBoxLayout *layout,
                          const QString &prefix,int num);
    void autobindOnLoadingProject();

private:
    Ui::MappingPage *ui;
    QList<MappingLoadRow*> m_mappingLoadRowList;
    QMap<QString, MappingPara> m_mappingPara;
};

#endif // MAPPINGPAGE_H
