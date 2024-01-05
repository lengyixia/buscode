#include "xmodule.h"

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
    if(name.isEmpty()||m_AttriMap.contains(name))
        return nullptr;
    PAttriArray child =nullptr;
    try{
        child.reset(new AttriArray(name));
        m_AttriMap[name]=child;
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
    return m_AttriMap.value(name);
}

void Module::rmAttribudeArray(const QString &name)
{
   int num= m_AttriMap.remove(name);
    hasChange=(bool)num;
}

QString Module::getModuleName() const
{
    return m_ModuleName;
}

ModuleType Module::getModuletype() const
{
    return m_ModuleType;
}

const QMap<QString, PAttriArray> &Module::getAttriMap() const
{
    return m_AttriMap;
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

    for(auto& p:m_AttriMap)
    {
        auto arr=doc.createElement("attribudeArray");
        p->saveConfig(doc,arr);
        element.appendChild(arr);
    }
}

void Module::loadConfig(const QDomElement &element)
{
    auto attri=element.firstChildElement("attribudeArray");
    while(!attri.isNull())
    {
        auto name=attri.firstChildElement("attriArrayName").text();
        auto Attr=creatAttribudeArray(name);
        if(!Attr)
        {
            return;
        }
        Attr->loadConfig(attri);
        attri=attri.nextSiblingElement("attribudeArray");
    }
    hasChange=false;
}

bool Module::getHasChaged()
{
    if(hasChange)
        return true;
    for(auto& con:m_AttriMap)
    {
        if(con->getHasChanged())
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
      children[name]=child;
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
  return children.value(name);
}

void AttriArray::rmChild(const QString &name)
{
  int num=children.remove(name);
  changed=bool(num);
}

void AttriArray::saveConfig(QDomDocument &doc, QDomElement &element) const
{
  auto nm=doc.createElement("attriArrayName");
  auto nmt=doc.createTextNode(arrayName);
  nm.appendChild(nmt);
  element.appendChild(nm);
  for(auto iter=attriMap.begin();iter!=attriMap.end();iter++)
  {
      element.setAttribute(iter.key(),iter.value().toString());
  }


  auto chr=doc.createElement("children");
  for(auto i=children.begin();i!=children.end();i++){
      auto chd=doc.createElement("child");
      chr.appendChild(chd);
      i.value()->saveConfig(doc,chd);
  }
  element.appendChild(chr);
}

void AttriArray::loadConfig(const QDomElement &element)
{
  auto attrList=element.attributes();
  for(int i=0;i<attrList.size();i++) //读取所有属性
  {
      auto node= attrList.item(i);
      attriMap[node.nodeName()]=node.nodeValue();
  }

  auto chren=element.firstChildElement("children");
  if(!chren.isNull())
  {
      auto child=chren.firstChildElement("child");
      while(!child.isNull())
      {
            auto name=child.firstChildElement("attriArrayName").text();
            auto ch=addChild(name);
            if(ch)
            {
                children[name]=ch;
                ch->loadConfig(child);
            }
            child=child.nextSiblingElement("child");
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
      if(child->getHasChanged())
            return true;
  }
  return false;
}

QString AttriArray::getName() const
{
  return arrayName;
}

const QVariantMap &AttriArray::getAttriMap() const
{
  return attriMap;
}

const QMap<QString, PAttriArray> &AttriArray::getChildren() const
{
  return children;
}


