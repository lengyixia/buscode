#pragma once
#include<QTimer>
#include<QWidget>
#include<QPointer>
#include"PanelPropertyEditorDialog.h"
#include"GlobalDefine.h"

struct SigInfo{
    quint32 msgid;
    QString vname;
    QString sigName;
    QString customname;
    QString value;
};

enum SignalType{
  SignalContinuous,
  SignalDiscrete
};

struct SignalInfo
{
    quint32 m_msgId;//QString m_frameName;
    QString m_vname;//通道名
    QString m_sigName;
    QStringList m_valueList;
    QString m_unit;
    double m_minPhyValue;
    double m_maxPhyValue;
};

class PanelWidgetBase: public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString ModuleName READ getModuleName WRITE setModuleName MEMBER m_moduleName)
    Q_PROPERTY(QString Signal READ getSignal WRITE setSignal MEMBER m_signal)
    Q_PROPERTY(QString Text READ getText WRITE setText MEMBER m_text)
    Q_PROPERTY(QColor TextColor READ getTextColor WRITE setTextColor MEMBER m_textColor)
    Q_PROPERTY(int Width READ getWidth WRITE setWidth)
    Q_PROPERTY(int Height READ getHeight WRITE setHeight)

public:
    explicit PanelWidgetBase(QWidget *parent = nullptr);
    virtual ~PanelWidgetBase(){};

    QString getText() const
    {
        return m_text;
    }

    QString getModuleName() const
    {
        return m_moduleName;
    }

    QColor getTextColor() const
    {
        return m_textColor;
    }

    int getWidth() const
    {
        return width();
    }

    int getHeight() const
    {
        return height();
    }
    QString getSignal() const
    {
        return m_signal;
    }

public slots:
    void setModuleName(const QString &moduleName);
    virtual void setText(const QString &text);
    virtual void setTextColor(const QColor &textColor)
    {
        m_textColor = textColor;
    }

    void setWidth(const int &width)
    {
        resize(width,height());
    }

    void setHeight(const int & height)
    {
        resize(width(),height);
    }
    void setSignal(const QString &signal)
    {
        m_signal = signal;
    }

private:
    bool m_isMousePress=false;
    QPoint m_mousePoint;//鼠标当前位置点
    //property data
    QString m_moduleName;
    QString m_text;
    QColor m_textColor;

    QString m_signal="door";

protected:
    QPointer<PanelPropertyEditorDialog> mp_editor=nullptr;
    virtual void mouseMoveEvent(QMouseEvent *event) ;
    virtual void mousePressEvent(QMouseEvent *event) ;
    virtual void mouseReleaseEvent(QMouseEvent *event) ;
    virtual void addPropToEditor();

signals:
    void removeItem();
};

