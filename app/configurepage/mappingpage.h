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

public slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);

    void on_buttonBox_accepted();
    void on_buttonBox_rejected();

protected:
    void showEvent(QShowEvent *) override;

private:
    void setControlRowNum(Channel::ChannelType type,QVBoxLayout *layout,const QString &prefix,int num);

private:
    Ui::MappingPage *ui;
    QList<MappingLoadRow*> m_mappingLoadRowList;
};

#endif // MAPPINGPAGE_H
