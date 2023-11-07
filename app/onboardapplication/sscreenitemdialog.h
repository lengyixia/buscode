#ifndef SSCREENITEMDIALOG_H
#define SSCREENITEMDIALOG_H

#include <QDialog>
#include <QList>

#include "libqtdbc/inc/DBC.h"

namespace Ui {
class SScreenItemDialog;
}

class IProject;
class SScreenConfigDialog;
class ScWidget;
class ScSignal;
class ScMessage;
class QComboBox;

class SScreenItemDialog : public QDialog
{
    Q_OBJECT

public:
    enum SSWidgetType {
        SSWidgetUnknown = 0x00,
        SSWidgetHotkey = 0x01,
        SSWidgetCheckBox = 0x02,
        SSWidgetSlider = 0x03
    };
    explicit SScreenItemDialog(IProject *pro, QWidget *parent = 0);
    ~SScreenItemDialog();
    void initShow(int type, int id);

signals:
    void widgetChanged();

private slots:
    void on_pbDbcSignal_clicked();
    void hotkey_cbValue_textEdited(const QString &arg1);
    void on_leMsgRawData_textEdited(const QString &arg1);
    void on_hotkey_ckValue_stateChanged(int arg1);
    void on_spMsgDlc_valueChanged(int arg1);
    void on_chkbox_ckOnValue_stateChanged(int arg1);
    void on_chkbox_ckOffValue_stateChanged(int arg1);
    void chkbox_cbOnValue_textEdited(const QString &arg1);
    void chkbox_cbOffValue_textEdited(const QString &arg1);
    void on_pbClear_clicked();
    void on_pbOk_clicked();
    void on_pbCancel_clicked();

private:
    bool fillFieldsBySignal(QString &sigName, quint32 msgId);
    QByteArray getMsgDefaultData(quint32 msgId, int dataLen, Vector::DBC::Network *pNetwork);
    double getSigDefaultValue(quint32 msgId, int dataLen, quint8 startBit,
                                double sigFactor, double sigOffset,
                                Vector::DBC::Network *pNetwork);
	bool ssWidgetSaveSettings();
    bool isDbExist() const;
    QVector<ScWidget> *getCurrentWidgets();
    void reloadUI(int type, int id);
    bool setComboBoxItems(const Vector::DBC::Signal *pSignal, QComboBox *cb);
    const Vector::DBC::Signal *getSignalInMsg(quint8 startBit, quint8 bitSize, const Vector::DBC::Message *pMsg);
    ScSignal *getScSignal(quint8 startBit, quint8 bitSize, quint8 *index);
    ScSignal *updateScSignal(quint8 index, quint8 startBit, quint8 bitSize, quint8 byteOrder,
                            quint8 valueType, double factor, double offset,
                            double minValue,double maxValue);
    ScSignal *addScSignal(quint8 *index, quint8 startBit, quint8 bitSize, quint8 byteOrder,
                          quint8 valueType, double factor, double offset,
                          double minValue, double maxValue);
    bool isScSignalReferenced(quint8 index);
    void deleteScSignal(quint8 index);
    ScMessage *updateScMessage(quint8 index, quint16 cycleTime,
                               quint16 delayTime, quint8 bus, quint32 id,
                               quint8 size, QByteArray &data, bool isFD);
    ScMessage *addScMessage(quint8 *index, quint16 cycleTime,
                            quint16 delayTime, quint8 bus, quint32 id,
                            quint8 size, QByteArray &data, bool isFD);
    bool isScMessageReferenced(quint8 index);
    void deleteScMessage(quint8 index);
    ScWidget *updateScWidget(QString alias, quint8 sigIndex, quint8 msgIndex, double phyValue,
                             quint8 setDefault, double factor, double offset, double phyValueOff = 0);
    void initComboBoxValue(QComboBox *cb, const QString &text, const Vector::DBC::Signal *pSignal);
    void setComboBoxValue(QComboBox *cb, const QString &text);
    double getComboBoxValue(QComboBox *cb);
    void sigValueUpdate(double phyValue, bool isSet = false);
    ScSignal *getFreeScSignal(quint8 *index);
    ScMessage *getFreeScMessage(quint8 *index);
    ScMessage *getScMessage(quint32 id, quint8 *index);
    void lmUpdateScSignal(quint8 index, quint8 startBit, quint8 bitSize, quint8 byteOrder,
                          quint8 valueType, double factor, double offset,
                          quint64 minRawValue, quint64 maxRawValue);
    void lmDeleteScSignal(quint8 index);
    void lmUpdateScMessage(quint8 index, quint16 cycleTime, quint16 delayTime, QByteArray &data);
    void lmDeleteScMessage(quint8 index);
    void lmUpdateScHotkey(
            quint8 index, QString alias, quint8 sigIndex, quint8 msgIndex,
            quint64 rawValue, quint8 setDefault
            );
    void lmUpdateScChkbox(
            quint8 index, QString alias, quint8 sigIndex, quint8 msgIndex,
            quint64 rawValue, quint8 setDefault, quint64 rawValueOff
            );
    void lmUpdateScSlider(
            quint8 index, QString alias, quint8 sigIndex, quint8 msgIndex,
            quint64 rawValue, quint8 setDefault, quint8 scale
            );
    void resetUIContent();

    Ui::SScreenItemDialog *ui;
	IProject *m_pro;
	SScreenConfigDialog *m_ssc;
    QList<QWidget *> m_listWidgetHotkey;
    QList<QWidget *> m_listWidgetChkbox;
    QList<QWidget *> m_listWidgetSlider;
    int m_type;
    int m_index;
    ScWidget *m_pScWidget = NULL;
    ScSignal *m_pScSignal = NULL;
    ScMessage *m_pScMsg = NULL;
    Vector::DBC::Network *m_pNetwork = NULL;
};

#endif // SSCREENITEMDIALOG_H
