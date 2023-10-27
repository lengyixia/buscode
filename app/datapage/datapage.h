#ifndef DATAPAGE_H
#define DATAPAGE_H

#include <QWidget>
#include "monitorfilterdata.h"
#include "wizbus_basic.h"
class LogViewThread;
class QLabel;
class MonitorModel;
class MonitorProxyModel;
class FilterTreeWidget;

namespace Ui {
class DataPage;
}

class DataPage : public QWidget
{
    Q_OBJECT

public:
    explicit DataPage(QWidget *parent = nullptr);
    ~DataPage();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void initLoadControl();
    void initDataView();

    void startLoadAnimation();
    void stopLoadAnimation();

    void setPageControl();
    void setCurPageIdx(int idx);

private slots:
    void onGetLogPage(int page);
    void onStopParse(const QList<QVariant> &datas,bool ok,const QString &reason);
    //void onUpdateProgress(int value);
    void onUpdateLabel();
    void onFilterDataChange();

    void on_openBtn_clicked();

    void on_filterBtn_clicked();

    void on_preBtn_clicked();

    void on_postBtn_clicked();

    void on_pageComboBox_currentIndexChanged(int index);

private:
    Ui::DataPage *ui;
    QLabel *m_loadLabel = nullptr;
    QTimer *m_loadTimer = nullptr;
    int m_pointCount = 0;
    LogViewThread *m_logViewThread = nullptr;

    MonitorFilterData m_filterData;
    MonitorModel *m_showModel = nullptr;
    MonitorProxyModel *m_proxyModel = nullptr;
    FilterTreeWidget *m_filterTreeWidget = nullptr;

    int m_LogPageIdx = 0;
    int m_allLogPage = 0;
};

#endif // DATAPAGE_H
