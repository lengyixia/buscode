#pragma once

#include <QWidget>
#include "PanelWidgetBase.h"
#include"lasaLog.h"
namespace Ui {
class ImageItem;
}

class ImageItem : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit ImageItem(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    ~ImageItem();


    void loadCfg(const PAttriArray &attri) override;
    void saveCfg(PAttriArray& attri) override;
    void setMap(QString name,const QString& path);
    virtual void copyControl(PanelWidgetBase* control) override;
private slots:
    void imageshow(const int &value);
private:
    Ui::ImageItem *ui;
    static int sm_widgetCount;
    QString m_path;
    QString m_picture;
    QStringList m_list;
    int m_number;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    void setvalue(const SigValueInfo& value) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    virtual void refreshBySysVar() override;
    int m_value;
    QMap<int, QString> PathMap;
    QMap<QString,QString> PictureMap;
    QMap<QString,QString> ComboMap;

    QHash<QString,QMap<QString,QString>> mmap;  //<信号名，<路径,数字>>
};


