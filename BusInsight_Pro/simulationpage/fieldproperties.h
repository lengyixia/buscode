#ifndef FIELDPROPERTIES_H
#define FIELDPROPERTIES_H

#include <QDialog>

namespace Ui {
class FieldProperties;
}

class FieldProperties : public QDialog
{
    Q_OBJECT

public:
    explicit FieldProperties(const QString &fileNm, const QString &fieldName, QWidget *parent = nullptr);
    ~FieldProperties();
    void configFieldPropertiesInfo();

private:
    Ui::FieldProperties *ui;
    QString m_fileName;
    QString m_fieldName;
};

#endif // FIELDPROPERTIES_H
