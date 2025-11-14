#ifndef HEXEDITDIALOG_H
#define HEXEDITDIALOG_H

#include <QDialog>
class HexItemModel;

enum ChannelType{
    CAN,LIN,FLEXRAY
};

namespace Ui {
class HexEditDialog;
}

class HexEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit HexEditDialog(QByteArray *byteSource,ChannelType type,bool isFd,QWidget *parent = nullptr);
    ~HexEditDialog();

signals:
    void dataChanged();
    void modelSourceArrayChanged();
    void modelSourceArraySizeChanged(int size);

private slots:
    void on_lineEdit_returnPressed();

private:
    Ui::HexEditDialog *ui;
    HexItemModel *m_hexItemModel;
    bool m_isFd=false;
    ChannelType m_type;
    void fillHexDataTable(const QString& data);
    bool fillModelSourceByteArray(QString& sourceStr,QByteArray& souceByteArray);
    bool fillModelSourceByteArrayContainsDot(QString& sourceStr,QByteArray& souceByteArray);
    bool fillModelSourceByteArrayContainsSpace(QString& sourceStr,QByteArray& souceByteArray);
    void configColumnWidth();
    bool checkFdLength(int length);
    void fillLineEdit(QByteArray *byteArray);
};

#endif // HEXEDITDIALOG_H
