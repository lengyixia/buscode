#pragma once
#include<QTimer>
#include <QWidget>
#include "PanelPropertyEditorDialog.h"
#include "GlobalDefine.h"

class PanelWidgetBase:public QWidget
{

    Q_PROPERTY(QString name READ getName WRITE setName NOTIFY nameChanged );
public:
    explicit PanelWidgetBase(ModuleType type,QWidget *parent = nullptr);

    QString getName() const
    {
        return m_name;
    }

public slots:
    void setName(QString name)
    {
        if (m_name == name)
            return;

        m_name = name;
        emit nameChanged(m_name);
    }

private:
    QTimer m_timer;
    int m_data=0;


    QString m_name;

protected:
   virtual void mousePressEvent(QMouseEvent *event)=0;
   PanelPropertyEditorDialog* propertyDialog;

private slots:
    void onDataChanged(const int &data);
    void setModuleName(const QString& nm);

signals:
    void dataChanged(const int &data);

    void nameChanged(QString name);
};

