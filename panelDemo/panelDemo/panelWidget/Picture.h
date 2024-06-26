#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class Picture;
}

class Picture : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit Picture(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Picture();
protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void pictureshow(const QString &path);
private:
    Ui::Picture *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    PanelPropertyEditorDialog *pped;
};

