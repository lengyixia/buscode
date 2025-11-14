#include "xmodule.h"
#include <QDebug>
/// @date: 2023.08.30 change by name
/// @brief:
using namespace WizbusPorject;

Module::Module(const QString & name, ModuleType t)
    :m_ModuleName(name),m_ModuleType(t)
{

}

Module::~Module()
{
}

PAttriArray Module::creatAttribudeArray(const QString &name)
{
    if(name.isEmpty())
        return nullptr;
    PAttriArray child =nullptr;
    try{
        child.reset(new AttriArray(name));
        SubItemsMap<<qMakePair(name,child);
        hasChange=true;
        return child;
    }
    catch(std::bad_alloc)
    {
        return child;
    }
}

PAttriArray Module::getAttribudeArray(const QString &name) const
{
    for(auto& p:SubItemsMap)
        if(p.first==name)
            return p.second;
    return nullptr;
}

void Module::rmAttribudeArray(const QString &name)
{
    for(auto iter=SubItemsMap.begin();iter!=SubItemsMap.end();iter++)
    {
        if(iter->first==name)
        {
            SubItemsMap.erase(iter);
            hasChange=true;
            break;
        }
    }
}

QString Module::getModuleName() const
{
    return m_ModuleName;
}

ModuleType Module::getModuletype() const
{
    return m_ModuleType;
}

const QList<ChildPair> &Module::getAttriMap() const
{
    return SubItemsMap;
}

void Module::saveConfig(QDomDocument &doc, QDomElement &element)
{
    auto nm=doc.createElement("modulename");
    auto namet=doc.createTextNode(m_ModuleName);
    nm.appendChild(namet);
    element.appendChild(nm);
    auto tp=doc.createElement("moduletype");
    auto tpt=doc.createTextNode(QString::number(m_ModuleType));
    tp.appendChild(tpt);
    element.appendChild(tp);
    if(SubItemsMap.isEmpty())
        return;
    auto arr=doc.createElement("SubItems");
    for(auto& p:SubItemsMap)
    {       
        p.second->saveConfig(doc,arr);
        element.appendChild(arr);
    }
}

void Module::loadConfig(const QDomElement &element)
{
    auto SubItems=element.firstChildElement("SubItems");
    if(SubItems.isNull())
        return;
    auto item=SubItems.firstChildElement("SubItem");
    while(!item.isNull())
    {
        auto name=item.firstChildElement("ItemName").text();
        auto Attr=creatAttribudeArray(name);
        if(!Attr)
        {
            return;
        }
        Attr->loadConfig(item);
        item=item.nextSiblingElement("SubItem");
    }
    hasChange=false;
}

bool Module::getHasChaged()
{
    if(hasChange)
        return true;
    for(auto& con:SubItemsMap)
    {
        if(con.second->getHasChanged())
            return true;
    }
    return false;
}

AttriArray::AttriArray(const QString &name):arrayName(name)
{

}

void AttriArray::setAttribute(const QVariant &key, const QVariant &value)
{
    attriMap[key.toString()]=value;
    changed=true;
}

void AttriArray::rmAttribute(const QVariant &key)
{
    int num=attriMap.remove(key.toString());
    changed=bool(num);
}

PAttriArray AttriArray::addChild(const QString& name)
{
  if(name.isEmpty())
      return nullptr;
  PAttriArray child =nullptr;
  try{
      child.reset(new AttriArray(name));
      children.append(qMakePair(name,child));
      changed=true;
      return child;
  }
  catch(std::bad_alloc)
  {
      return child;
  }
}

PAttriArray AttriArray::getChild(const QString &name) const
{
    for(auto be=children.begin();be!=children.end();be++)
        if(be->first==name)
            return be->second;
    return nullptr;
}

void AttriArray::rmChild(const QString &name)
{
    for(auto be=children.begin();be!=children.end();be++)
        if(be->first==name)
        {
            children.erase(be);
            changed=true;
            break;
        }
}

void AttriArray::saveConfig(QDomDocument &doc, QDomElement &element) const
{
  auto item=doc.createElement("SubItem");
  element.appendChild(item);

  auto nameItem=doc.createElement("ItemName");
  auto nmt=doc.createTextNode(arrayName);
  nameItem.appendChild(nmt);
  item.appendChild(nameItem);

  if(!attriMap.isEmpty())
  {
      auto attibutes=doc.createElement("Attribudes");

      for(auto iter=attriMap.begin();iter!=attriMap.end();iter++)
      {
          attibutes.setAttribute(iter.key(),iter.value().toString());
      }
      item.appendChild(attibutes);
  }

  if(!children.isEmpty())
  {
      auto chr=doc.createElement("SubItems");
      for(auto i=children.begin();i!=children.end();i++){
          i->second->saveConfig(doc,chr);
      }
      item.appendChild(chr);
  }
}

void AttriArray::loadConfig(const QDomElement &element)
{
  auto Attribudes=element.firstChildElement("Attribudes");
  auto attrList=Attribudes.attributes();
  for(int i=0;i<attrList.size();i++) //读取所有属性
  {
      auto node= attrList.item(i);
      attriMap[node.nodeName()]=node.nodeValue();
  }

  auto SubItems=element.firstChildElement("SubItems");
  if(!SubItems.isNull())
  {
      auto SubItem=SubItems.firstChildElement("SubItem");
      while(!SubItem.isNull())
      {
        auto name=SubItem.firstChildElement("ItemName").text();
        auto ch=addChild(name);
        if(ch)
          {
              ch->loadConfig(SubItem);
          }
        SubItem=SubItem.nextSiblingElement("SubItem");
      }
  }
  changed=false;
}

bool AttriArray::getHasChanged() const
{
  if(changed)
      return true;
  for(auto& child:children)
  {
      if(child.second->getHasChanged())
            return true;
  }
  return false;
}

QString AttriArray::getName() const
{
    return arrayName;
}

void AttriArray::setName(const QString &name)
{
    arrayName=name;
}

QVariant AttriArray::getAttriValue(const QString &AttriName)
{       
  return attriMap.value(AttriName);
}

const QVariantMap &AttriArray::getAttriMap() const
{
  return attriMap;
}

const QList<ChildPair> &AttriArray::getChildren() const
{
  return children;
}


