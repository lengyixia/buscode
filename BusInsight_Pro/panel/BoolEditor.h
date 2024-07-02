#pragma once

#include <QWidget>

namespace Ui {
class BoolEditor;
}

class BoolEditor : public QWidget
{
    Q_OBJECT

public:
    explicit BoolEditor(QWidget *parent = nullptr);
    ~BoolEditor();
    void setTrueText(const QString &text);
    void setFalseText(const QString &text);
    void setValue(const bool value);

private:
    Ui::BoolEditor *ui;

signals:
    void sigValueChanged(bool value);
private slots:
    void on_radioButton_true_clicked(bool checked);
    void on_radioButton_false_clicked(bool checked);
};

