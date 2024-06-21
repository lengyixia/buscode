#include "LightDisplay.h"

LightDisplay::LightDisplay():PanelWidgetBase(LIGHT)
{

}

void LightDisplay::mousePressEvent(QMouseEvent *event)
{
    propertyDialog=new PanelPropertyEditorDialog(LIGHT,this);
    propertyDialog->addStr("name",getName());
    propertyDialog->addStr("SignalName",getSignalName());
    propertyDialog->show();

    propertyDialog->setAttribute(Qt::WA_DeleteOnClose);

}
