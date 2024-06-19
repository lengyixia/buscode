#ifndef BASICSETTINGDIALOG_H
#define BASICSETTINGDIALOG_H
#include <QDialog>
#include <QGraphicsSceneMouseEvent>
#include <QDebug>
#include <QCheckBox>
#include <QSlider>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QComboBox>

class basicSettingDialog : public QDialog
{
    Q_OBJECT
public:
    basicSettingDialog(QWidget *parent = nullptr);

    bool isCheckboxChecked() const;
    int getSliderValue() const;
    int getComboboxIndex() const;
    int getCombobox2Index() const;
private:
    QCheckBox *m_checkbox;
    QSlider *m_slider;
    QComboBox *m_combobox;
    QComboBox *m_combobox2;
};

#endif // BASICSETTINGDIALOG_H
