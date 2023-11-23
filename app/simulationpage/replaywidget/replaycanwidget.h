#ifndef REPLAYCANWIDGET_H
#define REPLAYCANWIDGET_H

#include <QWidget>
class QComboBox;
class QTableWidget;
class ReplaySendThread;
class BusDataFrame;

namespace Ui {
class ReplayCanWidget;
}

class ReplayCanWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ReplayCanWidget(QWidget *parent = nullptr);
    ~ReplayCanWidget();

private:
    void initTableWidget();
    void setBtnsEnable(bool startEn,bool pauseEn,bool stopEn);

private slots:
    void onReplayOver(bool isPause);
    void onLogDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void setAllComboBox(int cannum);

    void on_pbLoadReplayFile_clicked();

    void on_startBtn_clicked();

    void on_pauseBtn_clicked();

    void on_stopBtn_clicked();

    void on_sliderMultiple_valueChanged(int value);

private:
    Ui::ReplayCanWidget *ui;
    QList<QComboBox*> m_comboBoxList;
    ReplaySendThread *m_sendThread = nullptr;
    bool m_isOnline = false;
};

#endif // REPLAYCANWIDGET_H
