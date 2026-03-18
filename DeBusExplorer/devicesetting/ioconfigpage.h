#ifndef IOCONFIGPAGE_H
#define IOCONFIGPAGE_H

#include <QWidget>
#include <QToolButton>
#include <QList>

namespace Ui {
class IOConfigPage;
}

class IOConfigPage : public QWidget
{
    Q_OBJECT

public:
    explicit IOConfigPage(QWidget *parent = nullptr);
    ~IOConfigPage();
    void setPortNum(int num, const QRgb &checkRgb, const QRgb &uncheckRgb, const QString &checkStr, const QString &uncheckStr);
    QToolButton *makeToolbutton(const QRgb &checkRgb, const QRgb &uncheckRgb);
    QToolButton *makeTooltipButton(const QRgb &rgb);
    QList<bool> getButtonState();
    void setButtonState(const QList<quint8> &buttonStates);

private:
    Ui::IOConfigPage *ui;
    QList<QToolButton *> m_buttonList;
};

#endif // IOCONFIGPAGE_H
