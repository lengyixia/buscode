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

    void setBindChannelWhenOpen(Channel::ChannelType, const QStringList &list);
    void autoBind();

protected:
    void showEvent(QShowEvent *) override;

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);

    void on_autoBtn_clicked();
    void on_okBtn_clicked();
    void on_closeBtn_clicked();

    void on_canNumCmb_currentIndexChanged(const QString &arg1);

    void on_linNumCmb_currentIndexChanged(const QString &arg1);

    void on_fxrNumCmb_currentIndexChanged(const QString &arg1);

    void on_ethNumCmb_currentIndexChanged(const QString &arg1);

private:
    void bindAll();
    void setControlRowNum(Channel::ChannelType type,QVBoxLayout *layout,const QString &prefix,int num);

private:
    Ui::MappingPage *ui;
    QList<MappingLoadRow*> m_mappingLoadRowList;
};

#endif // MAPPINGPAGE_H
