#pragma once

#include <QWidget>
#include "PanelWidgetBase.h"

namespace Ui {
class ImageItem;
}

class ImageItem : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString Image READ getPath WRITE setPath MEMBER m_path)

public:
    explicit ImageItem(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~ImageItem();

    QString getPath() const
    {
        return m_path;
    }


    void setPath(QString path)
    {
        m_path = path;
        imageshow(path);

    }

protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void imageshow(const QString &path);
private:
    Ui::ImageItem *ui;
    static int sm_widgetCount;
    QString m_path;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
};


