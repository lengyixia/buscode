#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QObject>
#include <QPushButton>

class MyButton : public QPushButton
{
    Q_OBJECT
public:
    MyButton(QWidget* parent=nullptr);

    void setColor(const QColor& nColor,const QColor& pColor,const QColor& eColor,const QColor& cColor);
    void setNormalColor(const QColor& nColor);
    void setImagePath(const QString& path);
    void setText(const QString& text);
    void setDeWidth(int de);
    void setImagePosition(int position);
    void setFont(const QFont& font);
    void setScale(float scale);
    void setTextColor(const QColor& c);
    void setBorderWidth(int width);
    void setBorderColor(const QColor& c);
    void setBorderRadios(int rad);
    void setHorizenAlign(Qt::AlignmentFlag flag);
protected:
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    QColor normalColor,pressColor,enterColor,checkColor;
    QColor textColor=Qt::black;
    QColor bordColor=Qt::white;
    int borderRadios=0;
    int borderWidth=0;
    QString imagePath;
    QString m_text; //显示的文字
    QFont m_font;//文字的字体

    Qt::AlignmentFlag horizenAlign;
    int dewith=0; //图片和文字间隔
    int imagePosition=0;//图片距离左边框位置
    float m_scale=1.0;//图片缩放系数
    int state=0;


};

#endif // MYBUTTON_H
