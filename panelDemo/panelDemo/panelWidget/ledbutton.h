#ifndef LEDBUTTON_H
#define LEDBUTTON_H

#include <QWidget>

namespace Ui {
class LEDButton;
}

class LEDButton : public QWidget
{
    Q_OBJECT

public:
    explicit LEDButton(QWidget *parent = nullptr);
    ~LEDButton();

private:
    Ui::LEDButton *ui;
};

#endif // LEDBUTTON_H
