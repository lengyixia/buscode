#include "PanelWidgetBase.h"
#include<QDebug>


PanelWidgetBase::PanelWidgetBase(ModuleType type, QWidget *parent)
    :QWidget(parent),propertyDialog(nullptr)
{

}

void PanelWidgetBase::onDataChanged(const int &data)
{

}
