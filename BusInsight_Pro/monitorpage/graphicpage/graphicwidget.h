#ifndef GRAPHICWIDGET_H
#define GRAPHICWIDGET_H

#include <QWidget>
#include <QMap>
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
class BusDataFrame;
class SigValueInfo;

class GraphicWidget : public QWidget
{
    Q_OBJECT
public:
    GraphicWidget(QWidget *parent = nullptr);

    void addSignal(const QString &chnName,const QString &sigName);
    void removeSignal(int row);

    void addCoordinatePoint(const QString realName,const SigValueInfo &sigInfo,double timeStamp);

private:
    void addTableRow(int row,const QColor &color,const QString &chnName,const QString sigName,const QString &minStr,const QString &maxStr);
    void addAxisRect(int row,const QColor &color,const QString &chnName,const QString sigName,const QMap<int,QString> &sigMap);

    void clearPlot();
    void updatePlot();
    void resetAxisRectToMultiaxis();
    void resetAxisRectToUniaxial();

private slots:
    void onAddActTriggered();
    void onStopActTriggered(bool checked);

    void onUniaxialActTriggered();
    void onMultiaxisActActTriggered();

    void xAxisSync(const QCPRange &range);

    void onTableWidgetCustomContextMenu(const QPoint &pos);
    void onTableWidgetClicked(const QModelIndex &index);

    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

private:
    QTableWidget *m_tableWidget;
    QCustomPlot *m_customPlot;
    QCPMarginGroup *m_marginGroup;

    QScrollArea *m_scrollArea;
    QStackedWidget *m_stackedWidget;

    QToolButton *m_axisBtn;

    bool m_pause;
    bool m_multiaxisMode;
    QMenu *m_menu;
    QMap<QString,QCPAxisRect*> m_axisRectMap;
    QMap<QString,QCPGraph*> m_graphMap;
};

#endif // GRAPHICWIDGET_H
