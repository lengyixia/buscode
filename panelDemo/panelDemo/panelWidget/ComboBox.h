#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include<QComboBox>
namespace Ui {
class ComboBox;
}

class ComboBox : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit ComboBox(QWidget *parent = nullptr);
    void setText(const QString &text) override;
//    QString index;
    ~ComboBox();
protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    Ui::ComboBox *ui;
    static int cm_widgetCount;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;

private slots:
//    void onComboBoxIndexChanged();
};

