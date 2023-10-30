#ifndef BUSLOADROW_H
#define BUSLOADROW_H

#include <QWidget>
class QLabel;
class QProgressBar;

class BusLoadRow : public QWidget
{
public:
    BusLoadRow(const QString &chnName,QWidget *parent = nullptr);

    void setValue(double value);
    int getValue();

private:
    QLabel *m_nameLabel = nullptr;
    QProgressBar *m_progressBar = nullptr;
};

#endif // BUSLOADROW_H
