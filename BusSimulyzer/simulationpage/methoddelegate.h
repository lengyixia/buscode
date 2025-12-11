#ifndef METHODDELEGATE_H
#define METHODDELEGATE_H

#include <QItemDelegate>
class MethodItem;
class Cpp;

class MethodDelegate : public QItemDelegate
{
    Q_OBJECT
public:
    explicit MethodDelegate(QObject *parent = nullptr);
    ~MethodDelegate();


signals:

};

#endif // METHODDELEGATE_H
