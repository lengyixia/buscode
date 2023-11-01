//#ifndef GRAPHICWINDOW_H
//#define GRAPHICWINDOW_H

//#include "qcustomplot.h"
//#include <QWheelEvent>
//#include "indexallocater.h"
//#include "saveconfiginterface.h"

//static QString signame = "";

//class SizeSigScrollArea : public QScrollArea
//{
//    Q_OBJECT
//public:
//    SizeSigScrollArea(QWidget *parent = nullptr);
//signals:
//    void newHeight(int height);
//protected:
//    void resizeEvent(QResizeEvent *) override;
//};

//enum GraphicWindowMode {
//    eSingleMode,
//    eAllMode,
//    eSeparateMode
//};

//struct RectRangeInfo {
//    double xAxisLower;
//    double xAxisUpper;
//    double yAxisLower;
//    double yAxisUpper;
//};

//class QCPGraphIndexManager {
//public :
//    explicit QCPGraphIndexManager(int size) {
//        mIndexContainer.resize(size);
//    }
//    int getAvailableIndex(QString name) {
//        auto iter = mGraphColorIndex.cbegin();
//        while (iter != mGraphColorIndex.cend()) {
//            if (iter.key() == name) {
//                return iter.value();
//            }
//            iter++;
//        }
//        int index = findFirstMinIndex();
//        if (index != -1) {
//            mIndexContainer[index]++;
//            mGraphColorIndex[name] = index;
//        }

//        return index;
//    }

//    void removeIndex(QString name) {
//        int index = mGraphColorIndex[name];
//        mGraphColorIndex.remove(name);
//        if (index >= 0 && index < mIndexContainer.size()) {
//            mIndexContainer[index]--;
//        }
//    }

//    int returnIndex(QString name) {
//        return mGraphColorIndex[name];
//    }

//private:
//    QVector<int> mIndexContainer;
//    QMap<QString, int> mGraphColorIndex;
//    int findFirstMinIndex() {  //find the minimum value, and return the index
//        int min = std::numeric_limits<int>::max();
//        int index = -1;
//        for (int i = 0; i < mIndexContainer.size(); i++) {
//            if (mIndexContainer.at(i) < min) {
//                min = mIndexContainer.at(i);
//                index = i;
//            }
//        }
//        return index;
//    }
//};

//enum ValueType {
//    ValueContinuous,
//    ValueDiscrete
//};

//enum CursorType {
//    NoCursor,
//    MeasurementCursor,
//    DifferenceCursor
//};

//struct SignalInformation {
//    QString m_sigName;
//    QStringList m_valueList;
//    QString m_unit;
//    double m_minPhyValue;
//    double m_maxPhyValue;
//};

//struct SignalValueChangeAttri {
//    ValueType valuetype;
//    SignalInformation sigInfo;
//    QSharedPointer<XFrameData> xframe;  //signal's frame
//};

//struct AxisRectRange {
//    QPoint topLeft;
//    int width;
//    int height;  //pixel
//};

//class GraphicValueChangeDialog;
//class QAction;
//class GraphicValueChangeDialog;
//class GraphicWindow : public MdiWindow
//{
//    Q_OBJECT

//public:
//    explicit GraphicWindow(IProject *, int, QString n="GraphicWindow");
//    virtual ~GraphicWindow();
//    static const QString graphicWindow;
//    void saveSettings() override {}
//    static IndexAllocater m_indexAllocater;
//    virtual void returnIndex() override;

//    //QString signame = "";
//public slots:
//    void addselectSignal(QString) override;

//private slots:
//    void customMenuRequested(QPoint pos) override;
//    void slotCreateAxis();
//    QCPAxisRect *createAxis(const QString *n = NULL);
//    void slotRemoveAxis();
//    void realtimeMove();
//    void realtimeMove(quint64 timeStamp);
//    void setPause();
//    void signalValueChange();
//    void mouseReleaseTrigger(QMouseEvent *event);
//    void moveLocation(QMouseEvent *event);
//    void mousePressedTrigger(QMouseEvent *event);
//    void mouseWheelTrigger(QWheelEvent *event);
//    void lineStyleChanged();
//    void dotStyleChanged();
//    void switchCursorType();
//    void rangeChangedTrigger(const QCPRange &newRange);
//    void changeLineAxis(QCPAxisRect *rect);

//    void switchDisplay();
//    void switchMode();
//    void singleSignalSelected(const QModelIndex &index);
//    void switchSignalsState(void);

//    void changeSignalName(QTableWidgetItem *item);
////    void showToolTip(QMouseEvent *event,const QVariant &details);

//private:
//    int m_bus;
//    QCustomPlot *m_plot = nullptr;
//    QCPAxisRect *m_axisRect = nullptr;
//    QSplitter *m_spliter = nullptr;
//    QTableWidget *m_signalList = nullptr;
//    QLabel *m_lbAxisInfo = nullptr;
//    QToolButton *lineStyleToolButton = nullptr;

//    //用于限制图表的高度
//    static const int m_minimumHeight = 150;
//    SizeSigScrollArea *m_graphicArea = nullptr;
//    void resetGraphicSize(int h);

//    QMap<QString, QCPGraph::LineStyle> lineStyleMap = {
//        {"None", QCPGraph::lsNone},
//        {"Line", QCPGraph::lsLine},
//        {"StepLeft", QCPGraph::lsStepLeft},
//        {"StepRight", QCPGraph::lsStepRight},
//        {"StepCenter", QCPGraph::lsStepCenter},
//        {"Impulse", QCPGraph::lsImpulse}
//    };
//    QMap<QString, QCPScatterStyle::ScatterShape> dotStyleMap = {
//        {"Cross", QCPScatterStyle::ssCross},
//        {"Plus", QCPScatterStyle::ssPlus},
//        {"Circle", QCPScatterStyle::ssCircle},
//        {"Disc", QCPScatterStyle::ssDisc},
//        {"Square", QCPScatterStyle::ssSquare},
//        {"Diamond", QCPScatterStyle::ssDiamond},
//        {"Triangle", QCPScatterStyle::ssTriangle},
//        {"Custom", QCPScatterStyle::ssCustom}
//    };
////    QAction *pChangeSignal;
//    int colorIndex = -1;
//    QMap<QCPGraph *, int> m_graphMaxValue;
//    double m_divDouble;
//    double m_oldXVal = 0;
//    double m_newXVal;
//    QMap<QCPAxisRect *, AxisRectRange> m_axisRcetsRange;
//    QMap<QCPGraph *, QCPItemTracer *> m_tracers;
//    QMap<QCPGraph *, QCPItemText *> m_coordTexts;
//    QCPItemStraightLine *m_line1V = nullptr;
//    QCPItemStraightLine *m_line2V = nullptr;
//    QCPItemText *m_tipText = nullptr;
//    double line1XVal,line2XVal;
//    CursorType m_cursorType = CursorType::NoCursor;

////    QMap<QString, int> m_sigCount;
//    QMap<QString, QCPGraph *> m_graphs;
//    QMap<QString, QCPAxisRect *> m_axisRects;
//    QMap<QString, QCPAxis *> m_axes;
//    QToolButton *modeToolButton = nullptr;
//    double begin = 0;
//    quint64 beginGridPosition = 0;
//    int elementCount = 0;
////    IniNode &blockGraphicwindow;
//    bool pause = false;
//    double lastPointKey = 0;
//    quint64 lastPointPosition = 0;
//    QAction *actionPause = nullptr;
//    QAction *m_actionSingleMode = nullptr;
//    QAction *m_actionAllMode = nullptr;
//    QAction *m_actionSeparateMode = nullptr;
//    QCPGraphIndexManager *mpGraphIndexManager;
//    static int mIndex;
//    QCPMarginGroup *m_marginGroup;
//    QCPAxisRect *m_baseAxisRect = nullptr;
//    QCPAxisRect *m_synchronizeRect = nullptr;
//    QList<bool> m_signalChecked;
//    GraphicWindowMode m_mode = eSeparateMode;
//    QMutex m_mutex;
//    QHash<QString, QString> m_signalAlias; // (alias, real name)

//    inline void setDiffCursorText();
//    inline void setNoCursorText();
//    QString setSigAncestor(BUS_TYPE bus, QString nodeName, QString frmName, QString sigName);
//    void renewLine();
//    void addLineStyleAction(QMenu *);
//    void addDotStyleAction(QMenu *);

//    void addSignal();


//    void removeSignal();
//    void addSignalName(QString sigName, bool CheckState, QString sigFamily = "");
//    void fillConfig();
//    void addSignalInOneFrame(IniNode &blockGraphicwindowFrame);
//    QString pickupPlotName(int);
//    void setupUi();
//    int getMaxAxisId();
//    void setupToolBar();
//    void setupTimer();
//    bool m_isMainWidget = false;
//    virtual QWidget* createCoreWidget();
//    virtual void appendOneSignal(const QString &sigAncestor, const SigValueInfo &sigInfo, const quint64 timeStamp = 0);
//    QCPAxisRect* getMouseInRect(int x, int y);
//    bool isSignalExist(QStringList sigName,QString& sameName);

//    QCPAxisRect* createAxisRect(int row, QString sigName, int colorIndex = 0,bool addToGraphic=false);
//    void deleteAxisRect(QString sigName);
//    void clearPlot();

//    void getSignalInfo(const QSharedPointer<XFrameData> &fd, const QString &sigName, SignalInformation &sigInfo);
//    void getTicks(const QSharedPointer<XFrameData> &fd, const QString &sigName, QMap<double, QString> &ticks, BUS_TYPE bus);
//    void addValueChangeAttr(const QSharedPointer<XFrameData> &fd, const SignalInformation &sigInfo);
//    void addTicks(const QString &sigName, const QMap<double, QString> &ticks);

//    QString getRealSignalName(QString &name);
//    QString getRealSignalName(int row);

//  //  void changeValue(QString);
//    QList<SignalValueChangeAttri> m_signalValueChangeAttri;
////    QTimer *dataTimer = nullptr;
//    const double m_plotPointSize = 5;
//    QMap<QString, GraphicValueChangeDialog*>m_valueChangedDialogMap;
//};


//#endif // GRAPHICWINDOW_H
