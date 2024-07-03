#ifndef LEDBUTTON_H
#define LEDBUTTON_H

#include "PanelWidgetBase.h"
#include"GlobalDefine.h"
#include"panelsiganaldisplaydialog.h"
#include"channel.h"
#include <QDebug>

#include <QWidget>

class Lightbutton : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString text READ getText WRITE setText)
    Q_PROPERTY(QColor textColor READ getTextColor WRITE setTextColor)
    Q_PROPERTY(QColor alarmColor READ getAlarmColor WRITE setAlarmColor)
    Q_PROPERTY(QColor normalColor READ getNormalColor WRITE setNormalColor)

    Q_PROPERTY(QColor borderOutColorStart READ getBorderOutColorStart WRITE setBorderOutColorStart)
    Q_PROPERTY(QColor borderOutColorEnd READ getBorderOutColorEnd WRITE setBorderOutColorEnd)
    Q_PROPERTY(QColor borderInColorStart READ getBorderInColorStart WRITE setBorderInColorStart)
    Q_PROPERTY(QColor borderInColorEnd READ getBorderInColorEnd WRITE setBorderInColorEnd)
    Q_PROPERTY(QColor bgColor READ getBgColor WRITE setBgColor)

    Q_PROPERTY(bool canMove READ getCanMove WRITE setCanMove)
    Q_PROPERTY(bool showRect READ getShowRect WRITE setShowRect)
    Q_PROPERTY(bool showOverlay READ getShowOverlay WRITE setShowOverlay)
    Q_PROPERTY(QColor overlayColor READ getOverlayColor WRITE setOverlayColor)

public:
    explicit Lightbutton(QWidget *parent = nullptr);

    QString getText()               const;
    QColor getTextColor()           const;
    QColor getAlarmColor()          const;
    QColor getNormalColor()         const;

    QColor getBorderOutColorStart() const;
    QColor getBorderOutColorEnd()   const;
    QColor getBorderInColorStart()  const;
    QColor getBorderInColorEnd()    const;
    QColor getBgColor()             const;

    bool getCanMove()               const;
    bool getShowRect()              const;
    bool getShowOverlay()           const;
    QColor getOverlayColor()        const;

    QSize sizeHint()                const override;
    QSize minimumSizeHint()         const override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void paintEvent(QPaintEvent *) override;
    void drawBorderOut(QPainter *painter);
    void drawBorderIn(QPainter *painter);
    void drawBg(QPainter *painter);
    void drawText(QPainter *painter);
    void drawOverlay(QPainter *painter);

public Q_SLOTS:
    //设置文本
    void setText(const QString &text);
    //设置文本颜色
    void setTextColor(const QColor &textColor);

    //设置报警颜色+正常颜色
    void setAlarmColor(const QColor &alarmColor);
    void setNormalColor(const QColor &normalColor);

    //设置外边框渐变颜色
    void setBorderOutColorStart(const QColor &borderOutColorStart);
    void setBorderOutColorEnd(const QColor &borderOutColorEnd);

    //设置里边框渐变颜色
    void setBorderInColorStart(const QColor &borderInColorStart);
    void setBorderInColorEnd(const QColor &borderInColorEnd);

    //设置背景色
    void setBgColor(const QColor &bgColor);

    //设置是否可移动
    void setCanMove(bool canMove);
    //设置是否显示矩形
    void setShowRect(bool showRect);
    //设置是否显示遮罩层
    void setShowOverlay(bool showOverlay);
    //设置遮罩层颜色
    void setOverlayColor(const QColor &overlayColor);

    //设置为绿色
    void setGreen();
    //设置为红色
    void setRed();
    //设置为黄色
    void setYellow();
    //设置为黑色
    void setBlack();
    //设置为灰色
    void setGray();
    //设置为蓝色
    void setBlue();
    //设置为淡蓝色
    void setLightBlue();
    //设置为淡红色
    void setLightRed();
    //设置为淡绿色
    void setLightGreen();

    //设置报警闪烁
    void startAlarm();
    void stopAlarm();
    void alarm();

private:

    QString text;                   //文本
    QColor textColor;               //文字颜色
    QColor alarmColor;              //报警颜色
    QColor normalColor;             //正常颜色

    QColor borderOutColorStart;     //外边框渐变开始颜色
    QColor borderOutColorEnd;       //外边框渐变结束颜色
    QColor borderInColorStart;      //里边框渐变开始颜色
    QColor borderInColorEnd;        //里边框渐变结束颜色
    QColor bgColor;                 //背景颜色

    bool showRect;                  //显示成矩形
    bool canMove;                   //是否能够移动
    bool showOverlay;               //是否显示遮罩层
    QColor overlayColor;            //遮罩层颜色

    bool isAlarm;                   //是否报警
    QTimer *timerAlarm;             //定时器切换颜色
};

namespace Ui {
class LEDButton;
}

class LEDButton : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QColor OnColor READ getOnColor WRITE setOnColor)
    Q_PROPERTY(QColor OffColor READ getOffColor WRITE setOffColor)
    Q_PROPERTY(QString m_value READ getCurrentValue WRITE setCurrentValue)

public:
    explicit LEDButton(QWidget *parent = 0);
    ~LEDButton();

    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;

    QColor getOnColor() const
    {
        return m_OnColor;
    }
    QColor getOffColor() const
    {
        return m_OffColor;
    }

    QString getCurrentValue() const
    {
        return m_m_value;
    }

    void setvalue(const SigValueInfo&sigvalue) override;

public slots:
    void setOnColor(QColor OnColor)
    {
        m_OnColor = OnColor;
    }
    void setOffColor(QColor OffColor)
    {
        m_OffColor = OffColor;
    }

    void setCurrentValue(QString m_value)
    {
        m_m_value = m_value;
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "value" << m_value;
    }

private slots:


private:
    void updateAppearanceBySignal(const signalInfo &signal) override;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;

private slots:
    void initForm();
    void updateValue();

private:
    Ui::LEDButton *ui;
    int type;
    Lightbutton *m_light = nullptr;
    static int sm_widgetCount;
    QColor m_OffColor;
    QColor m_OnColor;
    QString m_m_value;

    QList<QColor> colorList = { QColor("red"), QColor("green"), QColor("blue"), QColor("yellow"), QColor("gray"), QColor("black")};
};



#endif // LEDBUTTON_H
