#ifndef HEXTABLEVIEW_H
#define HEXTABLEVIEW_H

#include <QStyledItemDelegate>
#include <QLineEdit>
#include <QTableView>

class HexItemModel;

class HexValidator : public QValidator
{
        Q_OBJECT
    public:
        explicit HexValidator(int size, QObject *parent = nullptr);
        State validate(QString & input, int & pos) const;
    private:
        Q_DISABLE_COPY(HexValidator)
        int maxSize;
};

class HexLineEdit : public QLineEdit
{
        Q_OBJECT
    public:
        explicit HexLineEdit(QWidget *parent = nullptr);
    signals:
        void inputValid();
    private slots:
        void onInputChanged();
    private:
        Q_DISABLE_COPY(HexLineEdit)
        void keyPressEvent(QKeyEvent * event);
};

class HexDelegate : public QStyledItemDelegate
{
        Q_OBJECT
    public:
        explicit HexDelegate(int hexColumncount, QObject *parent = nullptr);
        ~HexDelegate();
        QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem & /* Unused */, const QModelIndex & /* Unused */) const;
        void setEditorData(QWidget *editor, const QModelIndex &index) const;
        void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;
        void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex & /* Unused */) const;
        void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const ;
        QSize sizeHint(const QStyleOptionViewItem & option, const QModelIndex & index) const;
//        void clearSelected();
//        void selectAll();
        void setHexModel(HexItemModel *hexModel);
    public slots:
//        void setColumnCount(int val);
        void onEditorValid();
    private:
        Q_DISABLE_COPY(HexDelegate)



        QSize m_hexCellSize;
        int m_hexColumnCount;
        HexItemModel *m_hexModel;

        //friend class HexSelectionModel;
};

class HexTableView : public QTableView
{
public:
    explicit HexTableView(QWidget *parent = Q_NULLPTR);
    ~HexTableView();

protected:
    void keyPressEvent(QKeyEvent *event);
};

#endif // HEXTABLEVIEW_H
