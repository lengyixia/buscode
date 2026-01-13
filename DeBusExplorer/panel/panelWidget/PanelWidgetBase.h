#pragma once
#include"PanelPropertyEditorDialog.h"
#include"GlobalDefine.h"
#include"channel.h"
#include"framedata.h"
#include"utils.h"
#include"projectManager/xmodule.h"
#include"bscore.h"
#include"appmessagebox.h"
#include"etharxmlserviceinfo.h"
#include"appsingleton.h"
#include<QTimer>
#include<QFrame>
#include<QPointer>
#include<QMouseEvent>
#include<QMenu>
#include<QGridLayout>


using namespace WizbusPorject;
class PanelPropertyEditorDialog;
class PanelView;
class SysVar;
class PanelWidgetBase: public QFrame
{
    Q_OBJECT
    Q_PROPERTY(QString ModuleName READ getModuleName WRITE setModuleName MEMBER m_moduleName)
    Q_PROPERTY(QString Text READ getText WRITE setText MEMBER m_text)
    Q_PROPERTY(QColor TextColor READ getTextColor WRITE setTextColor MEMBER m_textColor)
    Q_PROPERTY(QColor BackgroundColor READ getBackgroundColor WRITE setBackgroundColor MEMBER m_backgroundColor)
    Q_PROPERTY(QFont TextFont WRITE setTextFont READ getTextFont MEMBER m_textFont)
    Q_PROPERTY(int Width READ getWidth WRITE setWidth)
    Q_PROPERTY(int Height READ getHeight WRITE setHeight)
    Q_PROPERTY(int EnterBorderWidth READ getEnterBorderWidth WRITE setEnterBorderWidth)
    Q_PROPERTY(int LeaveBorderWidth READ getLeaveBorderWidth WRITE setLeaveBorderWidth)

public:
    explicit PanelWidgetBase(QWidget *parent = nullptr);
    virtual ~PanelWidgetBase();


    QString getText() const{return m_text;}
    QString getModuleName() const{return m_moduleName;}
    QColor getTextColor() const{return m_textColor;}
    QFont getTextFont() const{return m_textFont;}
    QColor getBackgroundColor() const{return m_backgroundColor;}
    SelectType getSelectType()const{return selectSignalType;}
    int getWidth() const{return width();}
    int getHeight() const{return height();}
    const signalInfo& getSigInfo() const{return m_sig;}
    QString getSignalGroupName();
    QString getSignalGroupVname();
    void setSigInfo(signalInfo sig) {m_sig = sig;}
    bool operator==(const PanelWidgetBase &item);
    virtual void loadCfg(const PAttriArray &attri);
    virtual void saveCfg(PAttriArray& attri);
    ItemType getItemType()const{return m_ItemType;}  //组件具体类型（led，tarck bar...）
    component getComType()const{return m_type;}      //组件类型（发送组件，显示组件）

    /// @date: 2024.08.23 change by jyq
    /// @brief:panelwiew接收总线数据，找到本组件绑定的信号后，通过
    /// 该借口进行数值的更新，其中包含py脚本的处理
    void recvSignalValue(const SigValueInfo &signal,const QString &signalName="");

    virtual void decreaseModuleCount(const int &subtrahend){Q_UNUSED(subtrahend);}
    virtual void setGroupboxLayoutType(int type){Q_UNUSED(type)};

    /// @date: 2024.08.23 change by jyq
    /// @brief:注册python回调函数
    QString getSapyFucName(){return SapyfuncName;}
    void registerSapyFuc(QString funcName){isRegisterFuc = true;
                SapyfuncName = funcName;}
    void deleteSapyFuc(){isRegisterFuc = false;
                SapyfuncName = "";}

    int zValue()const {return m_zValue;}
    void setZValue(const int &zValue){m_zValue=zValue;}
    static bool zValueLessThan(const PanelWidgetBase *left,const PanelWidgetBase *right);
    PanelWidgetBase* getBelongingGb();
    void setBelongingGb(PanelWidgetBase* belongingGb);
    void addControlToGroupBox(const QList<QFrame*>& list);
    virtual void copyControl(PanelWidgetBase* control);
    void extendPanelList(PanelWidgetBase* panel);
    void deletePanelList(PanelWidgetBase* panel);
    virtual void saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName);
    virtual void loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName);
    void destroyPanelWidget();
    //void setSysVar(SysVar *newSyaVar);
    static QList<PanelWidgetBase*> m_allPanelWidget;
    void setPanelToolTips(const QString &tips);
    static void setProjectSaveStatus(bool isExport,const QString& path);
    SysVar* getSysVar() { return m_sysVar; }

    int getEnterBorderWidth() const;

    int getLeaveBorderWidth() const;
    int getGroupboxLayoutType() const{ return m_groupboxLayoutType; }
public slots:
    void setModuleName(const QString &moduleName);
    virtual void setText(const QString &text)=0;
    virtual void setTextColor(const QColor &textColor){m_textColor = textColor;}
    virtual void setBackgroundColor(const QColor &backgroundColor);
    virtual void setTextFont(const QFont &font)=0;
    void setWidth(const int &width){resize(width,height());}
    void setHeight(const int & height){resize(width(),height);}
    virtual void setvalue(const SigValueInfo &signal){Q_UNUSED(signal);}
    virtual void refreshSomeIpData(){};
    virtual void setInputValue(const unsigned long long rawvalue){Q_UNUSED(rawvalue);}
    virtual void refreshBySysVar(){};
    virtual void setRunningMode(bool mode);
    virtual void setUserMode(bool mode);
    void setEnterBorderWidth(int enterBorderWidth);
    void setLeaveBorderWidth(int leaveBorderWidth);
    //void setSymbolType(const int &symbolType);
    /// @date: 2024.08.23 change by jyq
    /// @brief:信号选择接口
    void openPanelSiganelSelect();

private slots:
    /// @date: 2024.08.23 change by jyq
    /// @brief:派生类组件可通过次信号快速刷新组件属性编辑窗口
    void refreshEdit(){addPropToEditor((PanelPropertyEditorDialog *)sender());}
    virtual void colorChanged(const QString &, const QColor &){}

protected:
    //property data
    QString m_moduleName;
    QString m_text;
    QColor m_textColor=QColor(Qt::black);
    ItemType m_ItemType;
    SelectType selectSignalType;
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
    bool m_needRemove = false;

    QPoint m_mousePoint{0,0};//鼠标当前位置点
    int m_zValue{0};
    void setFrameWidth(int width);

    //sapy回调函数注册
    bool isRegisterFuc = false;
    QString SapyfuncName = "";
    QPoint m_contextMenuPos{0,0};
    inline void resizeEditor(PanelPropertyEditorDialog * editor);
    void refreshGridLayout();
    void getSysVarByName(const QString &sysVarName,SysVar *&targetSysVar);

protected:
    signalInfo m_sig;
    SysVar *m_sysVar{nullptr};
    QMap<QString,QList<signalInfo>> m_groupBox;
    bool m_isRunningMode=false;
    bool m_isUserMode{false};
    int m_enterBorderWidth=1;//派生类构造函数里重新赋值可改变默认边框
    int m_leaveBorderWidth=0;
    int m_MiniHeight = 70;
    int m_MiniWidth = 200;
    QPointer<PanelPropertyEditorDialog> m_editor=nullptr;
    QString m_mediaSignalName;
    QFont m_textFont;
    QColor m_backgroundColor{218,218,218,0};
    //int m_symbolType{0};//0:signal 1:variable
    QMap<QString,int> m_symbolTypeMap{{"Signal",0},{"Variable",1}};
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;
    virtual void addPropToEditor(PanelPropertyEditorDialog *mp_editor);
    virtual void updateAppearanceBySignal(const signalInfo &signal){Q_UNUSED(signal);}
    virtual void updateAppearanceBySysVar(){};
    void setModuleType(ItemType type, SelectType sigSelectType, component);
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    virtual void customInstallFilter(bool install){Q_UNUSED(install);}
    void resizeEvent(QResizeEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    bool event(QEvent *e) override;
    void getAllOverlappingControls(QList<PanelWidgetBase*>& overlappingControls);
    // SOMEIP
    void sendSomeIpValue(double phyvalue);
    QWidget* p_CenterWidget = nullptr;
    PanelView* p_BelongPanelView = nullptr;
    PanelWidgetBase* p_BelongingGb = nullptr;
    QList<QFrame*> m_PanelList;
    QList<QPoint> m_PanelLoc;
    int m_groupboxLayoutType = 0; // 0:无布局，1:垂直布局，2:水平布局

    double calculatePhysicalValueFromRawvalue(const unsigned long long rawvalue);

signals:
    void sigRemoveItem(PanelWidgetBase* item); //删除组件时，删除其绑定的相应的信号
    void sigValueChanged(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue); //发送组件修改值发出的信号
    void sigSomeIpValueChanged(quint16 serviceId, const QString &arxmlfilePath, const QString &fieldName, const QString &instanceName);
    void signalBand(const QString &chnName,const QString &idstr,const QString &signame,PanelWidgetBase* item); //组件绑定信号
    void sigSendBand(const QString &chnName,quint32 id,const QString &signalName); //解除绑定信号
    void someIpSigSendBand(const QString &arxmlfilePath, const QString &interfaceName, const QString &instanceName);
    void sigSendBand(const QString &fileName,const QString &interfaceName,const QString &instanceName); //解除绑定信号
    void deleSigHasBand(const QString &chnName,quint32 id,const QString &signalName); //每当panelWidgetBase中绑定新的信号时，会将原来绑定的信号删除
    void someIpdeleSigHasBand(const QString &fileName,const QString &interfaceName,const QString &instanceName); //解除绑定信号
    //clock组件使用的信号
    void StartSendData(bool);
    void sigReloadCustomComponent();

private:
    static bool m_isExport;
    static QString m_proPath;
};

class BlockSignalsGuard
{
public:
    BlockSignalsGuard(QObject *obj): m_obj(obj) { obj->blockSignals(true); }
    ~BlockSignalsGuard() { m_obj->blockSignals(false); }
private:
    QObject *m_obj = nullptr;
};

