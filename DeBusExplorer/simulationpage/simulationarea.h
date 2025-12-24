#ifndef SIMULATIONAREA_H
#define SIMULATIONAREA_H

#include <QScrollArea>
#include "channel.h"
#include "rootnode.h"
class CanPredefinedNode;
class VirtualNode;
class FxrPredefinedNode;

//仿真区域，对应者仿真页面中的每一页
//主要功能：控制总线和各个节点的显示位置
class SimulationArea : public QScrollArea
{
    Q_OBJECT
public:
    SimulationArea(const Channel &channel,QWidget *parent = nullptr);

    QList<BusNode*> getVirtualNode();
    //can
    CanPredefinedNode *addEmptyCanEcuNode(const QString &name);
    //lin
    /// @date: 2024.09.03 change by mahg
    /// @brief:返回添加的节点指针
    VirtualNode* addLinNode(const QString &type,const QString &name,const QStringList dataRows);
    //flexray
    /// @date: 2024.09.03 change by mahg
    /// @brief:返回添加的节点指针
    FxrPredefinedNode* addFxrNode(const QString &name,const QStringList dataRows);

    void addVirtualNode(BusNode *virtualNode);
    void delVirtualNode(BusNode *virtualNode);
    void addRealNode(BusNode *realNode);
    QString getChannelName() const;
    QString addNodeFromDb(const QString &nodeNameInDb,const QString &linNodeType="");//linNodeType=slave or schedule

private slots:
    void onAddNodeClicked();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateNodePos(const QSize &size);
    void updateCenterWidget();
    VirtualNode *createCanNode();
    VirtualNode *createLinNode();
    VirtualNode *createFxrNode();

    QString getDbNodeName();


private:
    static const int m_leftMargin = 80;    //离左边的间距
    static const int m_reserveLength = 30;  //第一个节点左边到线左端的距离 和 最后一个节点到线右端的距离
    static const int m_nodeMargin = 40;     //两个节点之间的间距
    static const int m_lineHeight = 8;      //线条的高度

    Channel m_channel;
    QSize m_needSize;                   //展示整个界面需要的大小
    QWidget *m_centerWidget = nullptr;  //中心窗口

    QLabel *m_lineLabel = nullptr;      //显示线条的标签
    RootNode *m_rootNode = nullptr;     //根节点
    //AddNode *m_addNode = nullptr;     //添加节点
    QList<BusNode*> m_virtualNodeList;  //虚拟节点，最后一个一定是添加节点
    QList<BusNode*> m_realNodeList;     //真实节点
};

#endif // SIMULATIONAREA_H
