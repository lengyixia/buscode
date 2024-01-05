#include "hextableview.h"

#include <QKeyEvent>
#include <QDebug>
#include <QApplication>
#include <QClipboard>

HexValidator::HexValidator(int size, QObject *parent)
    : QValidator(parent)
{
    maxSize = size < 0 ? 0 : size;
}

QValidator::State HexValidator::validate(QString &input, int &) const
{
    if (input.isEmpty() || input.size() < maxSize)
        return QValidator::Intermediate;

    if (input.size() > maxSize)
        return QValidator::Invalid;

    // we don't need to verify if these are hex characters, as the filter should already prevent invalid char

    return QValidator::Acceptable;
}

HexLineEdit::HexLineEdit(QWidget *parent)
    : QLineEdit(parent)
{
    setInputMask("HH");
    setFrame(false);
    HexValidator *validator = new(std::nothrow) HexValidator(maxLength(),parent);
    if (validator == nullptr) {
        qFatal("Cannot allocate memory for HexValidator X{");
    } else {
        setValidator(validator);
    }
    connect(this, &HexLineEdit::textEdited, this, &HexLineEdit::onInputChanged);
}

void HexLineEdit::onInputChanged()
{
    if (hasAcceptableInput()) {
        emit inputValid();
    }
}

void HexLineEdit::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Up || event->key() == Qt::Key_Down)
        event->accept();
    else
        QLineEdit::keyPressEvent(event);
}

HexDelegate::HexDelegate(int hexColumnCount, QObject *parent)
    : QStyledItemDelegate (parent)
    , m_hexCellSize(32, 32)
{
    m_hexColumnCount = hexColumnCount;
    m_hexModel = nullptr;
}

HexDelegate::~HexDelegate()
{
    m_hexModel = nullptr;
}

void HexDelegate::setHexModel(HexItemModel *hexModel)
{
    m_hexModel = hexModel;
}

QWidget *HexDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem & /* Unused */, const QModelIndex & /* Unused */) const
{
    HexLineEdit *editor = new(std::nothrow) HexLineEdit(parent);
    if (editor == nullptr) {
        qFatal("Cannot allocate memory for delegate editor X{");
    }
    connect(editor, &HexLineEdit::inputValid, this, &HexDelegate::onEditorValid);
    return editor;
}

void HexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QLineEdit * weditor = static_cast<QLineEdit *>(editor);
    if (weditor != nullptr)
        weditor->setText(index.model()->data(index, Qt::DisplayRole).toString());
    else
        qCritical() << tr("[HexDelegate::setEditorData] cast to nullptr");
}

void HexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QLineEdit * weditor = static_cast<QLineEdit *>(editor);
    if (weditor != nullptr)
        model->setData(index, weditor->text(), Qt::EditRole);
    else
        qCritical() << tr("[HexDelegate::setModelData] cast to nullptr");
}

void HexDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex & /* Unused */) const
{
    editor->setGeometry(option.rect);
}

void HexDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QStyledItemDelegate::paint(painter, option, index);
}

QSize HexDelegate::sizeHint(const QStyleOptionViewItem & /*unused*/, const QModelIndex & index) const
{
    return m_hexCellSize;
}

void HexDelegate::onEditorValid()
{
    QLineEdit * editor = static_cast<QLineEdit *>(sender());
    emit commitData(editor);
    emit closeEditor(editor, QAbstractItemDelegate::EditNextItem);
}

HexTableView::HexTableView(QWidget *parent)
    :QTableView(parent)
{

}

HexTableView::~HexTableView()
{

}

void HexTableView::keyPressEvent(QKeyEvent *event)
{
    QModelIndexList selectedRows = selectionModel()->selectedRows();
    // at least one entire row selected
//    if(!selectedRows.isEmpty()){
//        if(event->key() == Qt::Key_Insert)
//            model()->insertRows(selectedRows.at(0).row(),
//                                selectedRows.size());
//        else if(event->key() == Qt::Key_Delete)
//            model()->removeRows(selectedRows.at(0).row(),
//                                selectedRows.size());
//    }

    // at least one cell selected
    if(!selectedIndexes().isEmpty()){
        if(event->key() == Qt::Key_Delete){
            foreach (QModelIndex index, selectedIndexes())
                model()->setData(index, QString());
        } else if(event->matches(QKeySequence::Copy)){
            QString text;
            QItemSelectionRange range = selectionModel()->selection().first();
            for (auto i = range.top(); i <= range.bottom(); ++i)
            {
                QStringList rowContents;
                for (auto j = range.left(); j <= range.right(); ++j)
                    rowContents << model()->index(i,j).data().toString();
                text += rowContents.join("\t");
                text += "\n";
            }
            QApplication::clipboard()->setText(text);
        } else if(event->matches(QKeySequence::Paste)) {
            QString text = QApplication::clipboard()->text();
            QString byteContents = text.simplified().replace(" ", "");
            QByteArray ba = QByteArray::fromHex(byteContents.toLatin1());

            QModelIndex initIndex = selectedIndexes().at(0);
            auto initRow = initIndex.row();
            auto initCol = initIndex.column();
            auto colCount = model()->columnCount();
            for (auto i = 0; i < ba.count(); i++) {
                int col = (initCol + i) % colCount;
                int row = initRow + i/colCount;
                model()->setData(model()->index(row, col),
                                 QString("%1").arg(static_cast<quint8>(ba.at(i)), 2, 16, QChar('0')));
            }
        } else {
            QTableView::keyPressEvent(event);
        }
    }
}
