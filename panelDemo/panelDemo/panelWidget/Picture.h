#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include <QGraphicsOpacityEffect>
namespace Ui {
class Picture;
}

class Picture : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString Image READ getPath WRITE setPath MEMBER m_path)
//    Q_PROPERTY(double Transparency READ getDegree WRITE setDegree MEMBER m_degree)

public:
    explicit Picture(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Picture();
    QString getPath() const
    {
        return m_path;
    }


    void setPath(QString path)
    {
        m_path = path;
        pictureshow(path);

    }

//    double getDegree() const
//    {
//        return m_degree;
//    }

//    void setDegree(double degree)
//    {
//        m_degree=degree;
//        transparencyshow(degree);
//    }

protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void pictureshow(const QString &path);
//    void transparencyshow(const double degree);
private:
    Ui::Picture *ui;
    static int sm_widgetCount;
    QString m_path;
    double m_degree;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    QGraphicsOpacityEffect *effect;
};

