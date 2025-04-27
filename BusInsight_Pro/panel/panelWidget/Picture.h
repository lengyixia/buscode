#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include <QFileInfo>

namespace Ui {
class Picture;
}

class Picture : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString Image READ getPath WRITE setPath MEMBER m_path)

public:
    explicit Picture(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    ~Picture();
    QString getPath() const
    {
        return m_path;
    }


    void setPath(QString path)
    {
        QFileInfo fileInfo(path);
        QString fileName = fileInfo.fileName();
        m_path = path;
        m_picturename=fileName;
        pictureshow(path);

    }
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
//    double getDegree() const
//    {
//        return m_degree;
//    }

//    void setDegree(double degree)
//    {
//        m_degree=degree;
//        transparencyshow(degree);
//    }
    virtual void copyControl(PanelWidgetBase* control) override;

private slots:
    void pictureshow(const QString &path);
private:
    Ui::Picture *ui;
    static int sm_widgetCount;
    QString m_path;
    QString m_picturename;
    QMap<QString,QString> pictmap;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
};

