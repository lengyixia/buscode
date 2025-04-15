#ifndef INSTANCEPROPERTIES_H
#define INSTANCEPROPERTIES_H

#include <QDialog>

namespace Ui {
class InstanceProperties;
}

class InstanceProperties : public QDialog
{
    Q_OBJECT

public:
    explicit InstanceProperties(const QString &fileNm, const QString &instanceNm, QWidget *parent = nullptr);
    void configInstancePropertiesInfo();
    ~InstanceProperties();

private:
    Ui::InstanceProperties *ui;
    QString m_instanceNm;
    QString m_fileNm;
};

#endif // INSTANCEPROPERTIES_H
