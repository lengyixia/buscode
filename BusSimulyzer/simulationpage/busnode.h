#ifndef BUSNODE_H
#define BUSNODE_H

#include <QWidget>
#include "nodedisplaywidget.h"
class QLabel;

//仿真页面中所有节点的基类
class BusNode : public QWidget
{
    Q_OBJECT
public:
    enum BusNodeType {RootNode,VirtualNode,RealNode};
    //定义关于节点显示的常量
    static constexpr int m_labHeight = 24;                  //标签高度
    static constexpr QSize m_lineSize = QSize(4,44);        //线条（长方形）大小
    static constexpr QSize m_rootNodeSize = QSize(116,140); //根节点大小
    static constexpr QSize m_normNodeSize = QSize(112,124); //普通节点大小

    //定义关于节点按钮的常量--目前没有按钮
    //static constexpr QSize m_displayBtnSize = QSize(34,34); //按钮大小

    BusNode(BusNodeType bnType,QWidget *parent = nullptr);
    ~BusNode();

    void setName(const QString &name);
    QString getName();
    void setBkPixmap(const QString &bkPixPath);

protected slots:
    virtual void onLeftButtonClicked() {}
    virtual void onRightBUttonClicked() {}
    virtual void onLeftButtonDoubleClicked() {}

protected:
    void initRootNode();
    void initVirtualNode();
    void initRealNode();

    QLabel *m_nameLabel = nullptr;
    NodeDisplayWidget *m_centerWidget = nullptr;
    QLabel *m_lineLabel = nullptr;
};

#endif // BUSNODE_H
