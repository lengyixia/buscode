#ifndef HIERARCHICALHEADERVIEW_H
#define HIERARCHICALHEADERVIEW_H

#include <QHeaderView>

#define HORIZONTAL_HEADER_HEIGHT_HACK

class HierarchicalHeaderView : public QHeaderView
{
    Q_OBJECT

    class private_data;
    private_data* _pd;

    QStyleOptionHeader styleOptionForCell(int logicalIndex) const;

protected:
    void paintSection(QPainter* painter, const QRect& rect, int logicalIndex) const;
    QSize sectionSizeFromContents(int logicalIndex) const;

public:
    enum HeaderDataModelRoles
    {
        HorizontalHeaderDataRole	= Qt::UserRole,
        VerticalHeaderDataRole		= Qt::UserRole+1
    };

    HierarchicalHeaderView(Qt::Orientation orientation, QWidget* parent = 0);
    ~HierarchicalHeaderView();
#ifdef HORIZONTAL_HEADER_HEIGHT_HACK
    QSize sizeHint() const;
#endif
    void setModel(QAbstractItemModel* model);

private slots:
    void on_sectionResized(int logicalIndex);
};

#endif // HIERARCHICALHEADERVIEW_H
