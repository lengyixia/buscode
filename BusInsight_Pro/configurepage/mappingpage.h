#ifndef MAPPINGPAGE_H
#define MAPPINGPAGE_H

#include <QDialog>
#include "channel.h"

namespace Ui {
class MappingPage;
}
class MappingLoadRow;
class QVBoxLayout;

class MappingPage : public QDialog
{
    Q_OBJECT
public:
    explicit MappingPage(QWidget *parent = nullptr);
    ~MappingPage();

    void resetMapping(const QMap<QString,QString> &vrMap);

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

private:
    void bindAll();
    void setControlRowNum(Channel::ChannelType type,QVBoxLayout *layout,const QString &prefix,int num);

private:
    Ui::MappingPage *ui;
    QList<MappingLoadRow*> m_mappingLoadRowList;
};

#endif // MAPPINGPAGE_H
