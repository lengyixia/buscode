#pragma once
#include"PanelPropertyEditorDialog.h"
#include"GlobalDefine.h"
#include"channel.h"
#include"framedata.h"
#include"utils.h"
#include"projectManager/xmodule.h"
#include"bscore.h"
#include"appmessagebox.h"
#include<QTimer>
#include<QFrame>
#include<QPointer>
#include<QMouseEvent>
#include<QMenu>

using namespace WizbusPorject;
class PanelPropertyEditorDialog;
class PanelWidgetBase: public QFrame
{
    Q_OBJECT
    Q_PROPERTY(QString ModuleName READ getModuleName WRITE setModuleName MEMBER m_moduleName)
    Q_PROPERTY(QString Text READ getText WRITE setText MEMBER m_text)
    Q_PROPERTY(QColor TextColor READ getTextColor WRITE setTextColor MEMBER m_textColor)
    Q_PROPERTY(int Width READ getWidth WRITE setWidth)
    Q_PROPERTY(int Height READ getHeight WRITE setHeight)
    Q_PROPERTY(int EnterBorderWidth WRITE setEnterBorderWidth)
    Q_PROPERTY(int LeaveBorderWidth WRITE setLeaveBorderWidth)

public:
    explicit PanelWidgetBase(QWidget *parent = nullptr);
    virtual ~PanelWidgetBase(){}
    void setMsgTYpe(msgType type) {m_Msgtype = type;}
    msgType getMsgType() const{return m_Msgtype;}
    QString getText() const{return m_text;}
    QString getModuleName() const{return m_moduleName;}
    QColor getTextColor() const{return m_textColor;}
    int getWidth() const{return width();}
    int getHeight() const{return height();}
    const signalInfo& getSigInfo() const{return m_sig;}
    QString getSignalGroupName();
    QString getSignalGroupVname();
    void setSigInfo(signalInfo sig) {m_sig = sig;}
    bool operator==(const PanelWidgetBase &item);
    virtual void loadCfg(const PAttriArray &attri);
    virtual void saveCfg(PAttriArray& attri);
    ItemType getItemType(){return m_ItemType;}
    component getComType(){return m_type;}
    void recvSignalValue(const SigValueInfo &signal,const QString &signalName="");
    virtual void decreaseModuleCount(const int &subtrahend){Q_UNUSED(subtrahend);}

    //注册回调函数
    QString getSapyFucName(){return SapyfuncName;}
    void registerSapyFuc(QString funcName){isRegisterFuc = true;
                SapyfuncName = funcName;}
    void deleteSapyFuc(){isRegisterFuc = false;
                SapyfuncName = "";}
    int zValue()const {return m_zValue;};
    void setZValue(const int &zValue){m_zValue=zValue;};
    static bool zValueLessThan(const PanelWidgetBase *left,const PanelWidgetBase *right);

public slots:
    void setModuleName(const QString &moduleName);
    virtual void setText(const QString &text);
    virtual void setTextColor(const QColor &textColor){m_textColor = textColor;}
    void setWidth(const int &width){resize(width,height());}
    void setHeight(const int & height){resize(width(),height);}
    virtual void setvalue(const SigValueInfo &signal){Q_UNUSED(signal);}
    virtual void setRunningMode(bool mode){m_isRunningMode=mode;}
    void setEnterBorderWidth(int enterBorderWidth);
    void setLeaveBorderWidth(int leaveBorderWidth);
    void openPanelSiganelSelect();

private slots:
    void refreshEdit(){addPropToEditor((PanelPropertyEditorDialog *)sender());}
    virtual void colorChanged(const QString &propertyName, const QColor &newColor){};

private:
    //property data
    msgType m_Msgtype;  //区分CAN或Flexray
    QString m_moduleName;
    QString m_text;
    QColor m_textColor=QColor(Qt::black);
    ItemType m_ItemType;
    signalType m_signalType;
    component m_type;
    bool m_isFilterInstalled=false;
    bool m_isResize=false;
    bool m_isArrow=true;
    //拉伸相关
    QRectF rectRight{0,0,0,0};               //右侧区域
    QRectF rectBottom{0,0,0,0};              //下侧区域
    QRectF rectRightBottom{0,0,0,0};         //右下侧区域
    int pointSize=5;                  //描点的尺寸
    int rectX{0}, rectY{0}, rectW{0}, rectH{0}; //窗体坐标+宽高
    QPoint lastPos{0,0};                 //鼠标按下处坐标
    bool pressedRightBottom=false;         //鼠标按下右下侧
    bool pressedRight{false};              //鼠标按下右侧
    bool pressedBottom{false};             //鼠标按下下侧
    bool m_isMousePress=false;
    QPoint m_mousePoint{0,0};//鼠标当前位置点
    int m_zValue{0};
    void setFrameWidth(int width);
    //sapy回调函数注册
    bool isRegisterFuc = false;
    QString SapyfuncName = "";
    QPoint m_contextMenuPos{0,0};
    inline void resizeEditor(PanelPropertyEditorDialog * editor);

protected:
    signalInfo m_sig;
    QMap<QString,QList<signalInfo>> m_groupBox;
    bool m_isRunningMode=false;
    int m_enterBorderWidth=1;//派生类构造函数里重新赋值可改变默认边框
    int m_leaveBorderWidth=0;
    QPointer<PanelPropertyEditorDialog> m_editor=nullptr;
    QString m_mediaSignalName;
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;
    virtual void addPropToEditor(PanelPropertyEditorDialog *mp_editor);
    virtual void updateAppearanceBySignal(const signalInfo &signal){Q_UNUSED(signal);}
    void setModuleType(ItemType type,signalType sigSelectType,component);
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    virtual void customInstallFilter(bool install){Q_UNUSED(install);}
    void resizeEvent(QResizeEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    bool event(QEvent *e) override;

signals:
    void sigRemoveItem(PanelWidgetBase* item);
    void sigValueChanged(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void signalBand(const QString &chnName,const QString &idstr,const QString &signame,PanelWidgetBase* item);
    void sigSendBand(const QString &chnName,quint32 id,const QString &signalName);
    void deleSigHasBand(const QString &chnName,quint32 id,const QString &signalName);

    //clock组件使用的信号
    void StartSendData(bool);
};

