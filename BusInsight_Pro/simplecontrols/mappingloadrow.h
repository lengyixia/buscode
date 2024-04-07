#ifndef MAPPINGLOADROW_H
#define MAPPINGLOADROW_H

#include <QWidget>
#include "channel.h"

class QLabel;
class QLineEdit;
class QComboBox;
class QPushButton;

//端口映射的控件
class MappingLoadRow : public QWidget
{
    Q_OBJECT
public:
    explicit MappingLoadRow(const Channel &chn,QWidget *parent = nullptr);
    ~MappingLoadRow();

    QPair<QString,QString> getRowData();
    bool bind(const QString &rChnName,bool needTip);
    void unbind();

private slots:
    void onBindBtnClicked();
    void onUnbindBtnClicked();

private:  
    QLabel *m_nameLabel = nullptr;
    QLineEdit *m_rChnLineEdit = nullptr;
    QPushButton *m_bindBtn = nullptr;
    QPushButton *m_unbindBtn = nullptr;

    Channel m_channel;
};

#endif // MAPPINGLOADROW_H
