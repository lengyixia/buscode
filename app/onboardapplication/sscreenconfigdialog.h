#ifndef SSCREENCONFIGDIALOG_H
#define SSCREENCONFIGDIALOG_H

#include <QDialog>
#include "libqtdbc/inc/DBC.h"

#define SSWIDGET_HOTKEY_MAXNUM  20
#define SSWIDGET_CHKBOX_MAXNUM  21
#define SSWIDGET_SLIDER_MAXNUM  5

// signal/message items must bigger than widget, so that we can add first then delete
#define SSSIGNAL_MAXNUM         (SSWIDGET_HOTKEY_MAXNUM+SSWIDGET_CHKBOX_MAXNUM+SSWIDGET_SLIDER_MAXNUM+1)
#define SSMESSAGE_MAXNUM        SSSIGNAL_MAXNUM

#define SSMONITOR_ITEM_MAXNUM   24

class IProject;
class SScreenItemDialog;
class SScreenMntItemDialog;

namespace Ui {
class SScreenConfigDialog;
}

class ScSignal
{
public:
    ScSignal() : startBit(0), bitSize(0), byteOrder(0), valueType(0), factor(0),
                 offset(0), minValue(0), maxValue(0), pSignal(NULL)
    {}
    bool isValid() const {return bitSize != 0;}
    //quint8 index;
    quint8 startBit;
    quint8 bitSize;
    quint8 byteOrder;
    quint8 valueType;   // 0 unsigned, 1 signed
    double factor;
    double offset;
    double minValue;
    double maxValue;
    const Vector::DBC::Signal *pSignal;
};

class ScMessage
{
public:
    bool isValid() const {return id != 0;}
    //quint8 index;
    quint16 cycleTime;
    quint16 delayTime;
    QByteArray fullData; // include 50/58 header, message id ...
    quint8 bus;
    quint32 id;
    quint8 size;
    bool isFD;
    QByteArray data;
    const Vector::DBC::Message *pMsg;
};

class ScWidget {
public:
#define SC_INVALID_INDEX 0xFF
    enum SetDefaultType{
        DefaultNone = 0,
        DefaultOff,
        DefaultOn
    };
    ScWidget():alias(),active(0),setDefault(DefaultNone),
        sigIndex(SC_INVALID_INDEX),msgIndex(SC_INVALID_INDEX),
        rawValue(0),rawValueOff(0),phyValue(0),phyValueOff(0)
    {}
    bool isValid() const
    {
        return !alias.isEmpty() &&
                (sigIndex != SC_INVALID_INDEX) &&
                (msgIndex != SC_INVALID_INDEX);
    }
    //quint8 index;
    QString alias;
    bool active;
    quint8 setDefault;
    quint8 sigIndex;
    quint8 msgIndex;
    quint64 rawValue;
    quint64 rawValueOff;
    double phyValue;
    double phyValueOff;
};

class ScMonitorItem {
public:
    enum {
        COL_ENABLE 	= 0,
        COL_NAME	= 1,
        COL_ID      = 2,
        COL_INF     = 3,
        COL_COUNT
    };

    ScMonitorItem()
        : enable(false), alias(), bus(0)
        , startBit(0), bitSize(0), byteOrder(0), valueType(0), factor(0)
        , offset(0), msgId(0), pSignal(NULL)
    {}
    bool isValid() const {return bitSize != 0;}

    //quint8 index;
    bool enable;
    QString alias;
    quint8 bus;
    quint8 startBit;
    quint8 bitSize;
    quint8 byteOrder;
    quint8 valueType;   // 0 unsigned, 1 signed
    double factor;
    double offset;
    quint32 msgId;
    const Vector::DBC::Message *pMsg;
    const Vector::DBC::Signal *pSignal;
};

class SScreenConfigDialog : public QDialog
{
    Q_OBJECT

public:
    enum QueryFlags {
        eQuerySSNone    = 0x00,
        eQuerySSWidgets = 0x01,
        eQuerySSMonitor = 0x02,
        eQueryAll       = eQuerySSWidgets|eQuerySSMonitor
    };

    explicit SScreenConfigDialog(/*IProject *pro, */QWidget *parent = 0);
    ~SScreenConfigDialog();
    void initAndShow(QueryFlags flags = eQueryAll);
    void updateMonitorItems();
    QVector<ScWidget> *getHotkeys() {return &m_hotkeys;}
    QVector<ScWidget> *getChkboxs() {return &m_chkboxs;}
    QVector<ScWidget> *getSliders() {return &m_sliders;}
    QVector<ScSignal> *getScSignals() {return &m_signals;}
    QVector<ScMessage> *getScMessages() {return &m_messages;}
    QVector<ScMonitorItem> *getScMonitorItems() {return &m_monitorSignals;}

public slots:
    void handleCmdResponse(const QByteArray &);

protected:

private slots:
    void screenWidgetClicked(int param);
    void on_pbCancel_clicked();
    void on_tblMonitor_cellDoubleClicked(int row, int column);

private:
    void initSScreenWidgets();
    void initSScreenMonitor();
    void querySScreenConfig(QueryFlags flags = eQueryAll);
    void initMonitorTable();
    void resetMonitorTable();
    void fillMonitorTable();
    void querySScreenMonitorConfig();

    Ui::SScreenConfigDialog *ui;
	IProject *m_pro;
    SScreenItemDialog *m_sscreenItemDialog = NULL;
    QVector<ScWidget> m_hotkeys;
    QVector<ScWidget> m_chkboxs;
    QVector<ScWidget> m_sliders;
    QVector<ScMessage> m_messages;
    QVector<ScSignal> m_signals;
    bool m_isQueryResponseTimeout = false;
    QMap<int, QPushButton *> m_hotkeyMap;
    QMap<int, QPushButton *> m_chkboxMap;
    QMap<int, QPushButton *> m_sliderMap;
    SScreenMntItemDialog *m_sscreenMntItemDialog = NULL;
    QVector<ScMonitorItem> m_monitorSignals;
};

#endif // SSCREENCONFIGDIALOG_H
