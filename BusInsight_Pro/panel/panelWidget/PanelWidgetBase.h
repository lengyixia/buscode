#pragma once
#include"PanelPropertyEditorDialog.h"
#include"GlobalDefine.h"
#include"channel.h"
#include"framedata.h"
#include "utils.h"
#include"DropableGraphicsView.h"//加了会编译报错
#include<QTimer>
#include<QWidget>
#include<QPointer>
#include<QMouseEvent>
#include<QMenu>
#include "projectManager/xmodule.h"

using namespace WizbusPorject;
class PanelPropertyEditorDialog;
class PanelWidgetBase: public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString ModuleName READ getModuleName WRITE setModuleName MEMBER m_moduleName)
    Q_PROPERTY(QString Text READ getText WRITE setText MEMBER m_text)
    Q_PROPERTY(QColor TextColor READ getTextColor WRITE setTextColor MEMBER m_textColor)
    Q_PROPERTY(int Width READ getWidth WRITE setWidth)
    Q_PROPERTY(int Height READ getHeight WRITE setHeight)

public:
    explicit PanelWidgetBase(QWidget *parent = nullptr);
    /// @date: 2024.07.03 change by mahg
    /// @brief:读取配置时根据配置创建Item
    PanelWidgetBase(const PAttriArray&attri,QWidget *parent = nullptr);

    virtual ~PanelWidgetBase(){}
    QString getText() const{return m_text;}
    QString getModuleName() const{return m_moduleName;}
    QColor getTextColor() const{return m_textColor;}
    int getWidth() const{return width();}
    int getHeight() const{return height();}
    signalInfo getSigInfo() {return m_sig;}
    void setSigInfo(signalInfo sig) {m_sig = sig;}
    bool operator==(const PanelWidgetBase &item);

<<<<<<< HEAD
    virtual void setvalue(const SigValueInfo&){}

    /// @date: 2024.07.03 change by mahg
    /// @brief:把参数写入到配置文件
    virtual void saveCfg(PAttriArray& attri);


=======
>>>>>>> 744193e159dce1195e5e3cf1bfab03c82396671f
public slots:
    void setModuleName(const QString &moduleName);
    virtual void setText(const QString &text);
    virtual void setTextColor(const QColor &textColor){m_textColor = textColor;}
    void setWidth(const int &width){resize(width,height());}
    void setHeight(const int & height){resize(width(),height);}
    virtual void setvalue(const SigValueInfo&){};

private slots:
    void openPanelSiganelSelect();

private:
    bool m_isMousePress=false;
    QPoint m_mousePoint;//鼠标当前位置点
    //property data
    QString m_moduleName;
    QString m_text;
    QColor m_textColor;
    Channel::ChannelType m_chnType;
    ItemType m_ItemType;

protected:
    signalInfo m_sig;
    virtual void mouseMoveEvent(QMouseEvent *event) ;
    virtual void mousePressEvent(QMouseEvent *event) ;
    virtual void mouseReleaseEvent(QMouseEvent *event) ;
    virtual void addPropToEditor(PanelPropertyEditorDialog *mp_editor);
    virtual void updateAppearanceBySignal(const signalInfo &signal);
<<<<<<< HEAD

    void setModuleType(ItemType type);
=======
    void setModuleType(ModuleType type);
>>>>>>> 744193e159dce1195e5e3cf1bfab03c82396671f

signals:
    void sigRemoveItem(PanelWidgetBase* item);
    void sigValueChanged(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void signalBand(const QString &chnName,const QString &idstr,const QString &signame,PanelWidgetBase* item);
};

