#ifndef NODEDISPLAYWIDGET_H
#define NODEDISPLAYWIDGET_H

#include <QWidget>

//仿真页面节点中，文本下方和竖线上放的区域
//主要功能：实现了点击等功能
class NodeDisplayWidget : public QWidget
{
    Q_OBJECT
public:
    NodeDisplayWidget(const QString &bkPixPath,QWidget *parent = nullptr);

    void setBkPixmap(const QString &bkPixPath);
    bool eventFilter(QObject *watched,QEvent *event) override;

signals:
    void leftButtonClicked();
    void rightButtonClicked();
    void leftButtonDoubleClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QScopedPointer<QPixmap> m_bkPixmap;
};

#endif // NODEDISPLAYWIDGET_H
