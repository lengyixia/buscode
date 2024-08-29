#pragma once
#include"McViewBase.h"
#include <QWidget>

namespace Ui {
class CValueEditor;
}

class CValueEditor : public McViewBase
{
    Q_OBJECT

public:
    explicit CValueEditor(QWidget *parent = nullptr);
    ~CValueEditor();

private:
    Ui::CValueEditor *ui;
};

