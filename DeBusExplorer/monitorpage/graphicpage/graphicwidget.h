#ifndef GRAPHICWIDGET_H
#define GRAPHICWIDGET_H

#include <QWidget>
#include <QMap>
#include <QLabel>
#include <qcustomplot.h>
#include "periodicmsgreceiver.h"
#include "Debus_SomeIpDefine.h"

class QTableWidget;
class QStackedWidget;
class QScrollArea;
class QMenu;
class QToolButton;

class QCustomPlot;
class QCPRange;
class QCPMarginGroup;
class QCPAxisRect;
class QCPGraph;
class QCPItemStraightLine;
class BusDataFrame;
class SigValueInfo;
class SigInfo;

//界面中对应的“信号图标”窗口
//主要功能：根据收到的BusDataFrame来进行折线图的绘制
class Cpp;
class GraphicWidget : public QWidget
{
    Q_OBJECT
    enum CursorType {
        NoCursor,
        MeasurementCursor,
        DifferenceCursor
    };

public:
    GraphicWidget(QWidget *parent = nullptr);

    QList<QPair<QString,QString>> getChannelAndSignals();
    bool addSignal(const QString &chnName, const SigInfo &sigInfo);
    void showTextFile(QMouseEvent *event);
    QCPAxisRect* getMouseInRect(int x, int y);
    QCPGraph::LineStyle getLineStyleButtonIcon();
    QCPScatterStyle::ScatterShape getDotStyleButtonIcon();
    void setLineStyle(const int keyEnumValue);
    void setDotStyle(const int keyEnumValue);

private:
    void removeSignal(int row);
    void addCoordinatePoint(const QString realName,const SigValueInfo &sigInfo,double timeStamp);

    void addTableRow(int row,const QColor &color,const QString &chnName,const QString sigName,const QString &minStr,const QString &maxStr,const QString &fileName="", std::shared_ptr<Cpp> cppStruct=nullptr);
    void addAxisRect(int row,const QColor &color,const QString &chnName,const QString sigName,const QMap<int,QString> &sigMap);

    void clearPlot();
    void updatePlot();
    void resetAxisRectToMultiaxis();
    void resetAxisRectToUniaxial();
    void displayLatestData(qint64 currentX);

    void createCursorItem(QCPItemStraightLine* &line,QCustomPlot *plot,const QColor &color);
    void removeCursorItem(QCPItemStraightLine* &line);
    void setCursorCoords(QCPItemStraightLine *line,double value);
    void updateCursor();

    void addLineStyleAction(QMenu *);
    void addDotStyleAction(QMenu *);
    void setLineStyleButtonIcon();
    void setDotStyleButtonIcon();

private slots:
    void onAddActTriggered();
    void onDelActTriggered();
    void onDelSigTriggered();
    void onFindActTriggered();

    void onUniaxialActTriggered();
    void onMultiaxisActActTriggered();
    void onSingalaxisActActTriggered();

    void xAxisSync(const QCPRange &range);
    void switchCursorType();

    void onPlotMousePress(QMouseEvent*);
    void onPlotMouseRelease(QMouseEvent*);
    void onPlotMouseMove(QMouseEvent *);
    void rangeChangedTrigger(const QCPRange &newRange);
    void mouseWheelTrigger(QWheelEvent *event);

    void onTableWidgetCustomContextMenu(const QPoint &pos);
    void onTableWidgetClicked(const QModelIndex &index);

    void onDataFrameReadyRead(const PDataFrames &dataframes);
    void onSomeipFrameReadyRead(ServiceId serviceId, MethodId method, const QString& fieldName,int status);
    void lineStyleChanged();
    void dotStyleChanged();

private:
    QTableWidget *m_tableWidget;
    QCustomPlot *m_displayPlot;
    QCustomPlot *m_customPlot;
    QCPMarginGroup *m_marginGroup;
    QLabel *m_lbAxisInfo;
    QLabel *m_preTime;
    QLabel *m_backTime;

    QScrollArea *m_scrollArea;
    QStackedWidget *m_stackedWidget;

    QAction *m_stopAct;
    QToolButton *m_cursorBtn;
    QToolButton *m_axisBtn;
    QToolButton *m_lineBtn;
    QToolButton *m_dotBth;

    int m_lastX;
    bool m_multiaxisMode;
    QMenu *m_menu;
    //key统一为 帧名称-信号名称
    QMap<QString,QCPAxisRect*> m_axisRectMap;
    QMap<QString,QCPGraph*> m_graphMap;
    QMap<QCPGraph *, QCPItemTracer *> m_tracer;
    QMap<QCPGraph *, QCPItemText *> m_coordTexts;
    QMap<QString,double> m_valueMap;
    QMap<QString/*pathname*/, QTableWidgetItem*> m_valueToItemMap;

    //游标
    CursorType m_cursorType;
    QCPItemStraightLine *m_line1V;
    QCPItemStraightLine *m_line2V;
    QCPItemText *m_tipText = nullptr;

    double m_divDouble;
    double m_oldXVal = 0;
    double m_newXVal;
    inline void setNoCursorText();
    inline void setDiffCursorText();

    QCPGraph::LineStyle m_lineStyle = QCPGraph::lsLine;
    QCPScatterStyle::ScatterShape m_dotStyle = QCPScatterStyle::ssDisc;

    QMap<QString, QCPGraph::LineStyle> m_lineStyleMap = {
        {"None", QCPGraph::lsNone},
        {"Line", QCPGraph::lsLine},
        {"StepLeft", QCPGraph::lsStepLeft},
        {"StepRight", QCPGraph::lsStepRight},
        {"StepCenter", QCPGraph::lsStepCenter},
        {"Impulse", QCPGraph::lsImpulse}
    };
    QMap<QString, QCPScatterStyle::ScatterShape> m_dotStyleMap = {
        {"Cross", QCPScatterStyle::ssCross},
        {"Plus", QCPScatterStyle::ssPlus},
        {"Circle", QCPScatterStyle::ssCircle},
        {"Disc", QCPScatterStyle::ssDisc},
        {"Square", QCPScatterStyle::ssSquare},
        {"Diamond", QCPScatterStyle::ssDiamond},
        {"Triangle", QCPScatterStyle::ssTriangle},
        {"Custom", QCPScatterStyle::ssCustom}
    };
};

#endif // GRAPHICWIDGET_H
