#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class Picture;
}

class Picture : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString Path READ getPath WRITE setPath MEMBER m_path)

public:
    explicit Picture(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Picture();
    QString getPath() const
    {
        return m_path;
    }

public slots:
    void setPath(QString path)
    {
        m_path = path;
        pictureshow(path);

    }

protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void pictureshow(const QString &path);
private:
    Ui::Picture *ui;
    QString m_path;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    PanelPropertyEditorDialog *pped;
};

