#ifndef SIZESIGSCROLLAREA_H
#define SIZESIGSCROLLAREA_H

#include <QScrollArea>

class SizeSigScrollArea : public QScrollArea
{
    Q_OBJECT
public:
    SizeSigScrollArea(QWidget *parent = nullptr);
signals:
    void newHeight(int height);
protected:
    void resizeEvent(QResizeEvent *) override;
};

#endif // SIZESIGSCROLLAREA_H
