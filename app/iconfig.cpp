#include "iconfig.h"
#include "utils/misc.h"

#include <QFile>
#include <QFileInfo>
/// @date: 2023.08.30 change by name
/// @brief:
const char *Iconfig::m_rootSectionName = "RootConfig";

Iconfig::Iconfig(const QString &fileName)
{
    if(!fileName.isNull() && QFile(fileName).exists()) {
        m_settings.reset(new QSettings(fileName, QSettings::IniFormat));
        m_settingsFileAbsPath = QFileInfo(fileName).absolutePath() + "/";
    }
	loadPreDefinedConfig();
}

Iconfig::~Iconfig()
{

}

QString Iconfig::readIniString(QString section, QString user_key)
{
    return m_settings->value(section + "/" + user_key).toString();
}

void Iconfig::writeIniString(QString section, QString user_key, QString value)
{
    if(!m_settings.isNull()) {
		mutex.lock();
        m_settings->setValue(section + "/" + user_key, value);
		mutex.unlock();
	}
}

void Iconfig::getSectionValues(QMap<QString, QString> &lines)
{
    /*
    QStringList allKeys = m_settings->allKeys();
	QStringList l1, l2;
	QString last;

	for(int i = 0; i < allKeys.size(); i++) {
		QStringList cut = allKeys[i].split('/');

		if(cut[0] != last) {
			l1 << cut[0];
			last = cut[0];
			l2 << cut[1];
        } else if(!l2.contains(cut[1])){//add tmply,
			l2 << cut[1];
		}
	}

	for(int i = 0; i < l2.size(); i++) {
        if(l1.contains(l2[i])) {
            l1.removeOne(l2[i]);
        }
	}

    for(int i = 0; i < l1.size(); i++) {
        lines.insert(l1[i], "1");
    }
    */
    //改为
    QStringList grouplist=m_settings->childGroups();
    QStringList keylist;
    foreach(auto group,grouplist)
    {
      m_settings->beginGroup(group);
      keylist<<m_settings->childKeys();
      m_settings->endGroup();
    }
    foreach(auto group,grouplist)
    {
        if(!keylist.contains(group))
          lines[group]="1";
    }
}

void Iconfig::getSectionValues(QString sectionName, QMap<QString, QString> &lines)
{
    QStringList allKeys = m_settings->allKeys();

    if(sectionName == m_rootSectionName) {
        getSectionValues(lines);
        return;
    }

	for(int i = 0; i < allKeys.size(); i++) {
		QStringList cut = allKeys[i].split('/');
        if(cut[0] == sectionName) {
            lines.insert(cut[1], readIniString(sectionName, cut[1]));
        }
	}
}

void Iconfig::loadPreDefinedConfig()
{
    m_rootSection = new IniNode(this, m_rootSectionName,nullptr,QString::number((m_settings == nullptr ? 1 : 0)));
	modifyFlag = 0;
}

void Iconfig::savePreDefinedConfig(QString filename, bool isExport)
{
    if(!filename.isEmpty())
    {
        m_settingsFileAbsPath = QFileInfo(filename).absolutePath() + "/";
        //内存泄漏了
//        m_settings = new QSettings(*filename, QSettings::IniFormat);
       m_settings.reset(new QSettings(filename, QSettings::IniFormat)) ;
    }
    m_settings->clear();
    qInfo()<<"******start to write config file";
    m_rootSection->saveToFile(this, QString(), isExport);
	modifyFlag = 0;
}

void Iconfig::exportProject(const QString &fileName)
{
    if(!fileName.isEmpty()) {
//        m_settings = new QSettings(fileName, QSettings::IniFormat);
        m_settings.reset(new QSettings(fileName, QSettings::IniFormat));
    }

    m_settings->clear();
}

const QMap<QString, IniNode *> &IniNode::subSection() const
{
    return m_subSection;
}

IniNode::IniNode(Iconfig *pConfig, QString sectionName, IniNode *pare, QString value)
    : m_pConfig(pConfig),
      m_sectionName(sectionName),   
      m_enabledOrValue(value),parent(pare)
{
    if((pConfig != NULL) && (!pConfig->isNull())) {
        QMap<QString, QString> sections;
        pConfig->getSectionValues(m_sectionName, sections);

        if(sections.size() != 0) {
            QMap<QString, QString>::const_iterator iter = sections.constBegin();
            while (iter != sections.constEnd()) {
                m_subSection.insert(iter.key(), new IniNode(pConfig, iter.key(),this, iter.value()));
                iter++;
            }
		}
    }
}

IniNode::IniNode(Iconfig *pConfig, QString sectionName, bool loadconfig, IniNode *pare, QString v)
    : m_pConfig(pConfig),
      m_sectionName(sectionName),
      m_enabledOrValue(v),parent(pare)
{
    if(loadconfig)
    {
        if((pConfig != NULL) && (!pConfig->isNull())) {
            QMap<QString, QString> sections;
            pConfig->getSectionValues(m_sectionName, sections);

            if(sections.size() != 0) {
                QMap<QString, QString>::const_iterator iter = sections.constBegin();
                while (iter != sections.constEnd()) {
                    m_subSection.insert(iter.key(), new IniNode(pConfig, iter.key(),this, iter.value()));
                    iter++;
                }
            }
        }
    }

}

void IniNode::getChildName(QStringList &nameList)
{
    QMap <QString, IniNode*>::const_iterator i = m_subSection.constBegin();

    while(i != m_subSection.constEnd()) {
		nameList << i.key();
		i++;
	}
}

void IniNode::saveToFile(Iconfig *iconf, QString upperLevel, bool isExport)
{
    if((upperLevel.isNull() != true) && (upperLevel != Iconfig::m_rootSectionName) && (m_sectionName != Iconfig::m_rootSectionName))
        iconf->writeIniString(upperLevel, m_sectionName, m_enabledOrValue);

    if (isExport) {

        if (QFile::exists(m_enabledOrValue)) {
            appsk::utils::copyFileToDir(m_enabledOrValue, QFileInfo(iconf->getAbsolutePath()).absoluteFilePath());

            if (m_enabledOrValue.endsWith(".sapy")) {
                appsk::utils::copyPyDependentFilesToDir(m_enabledOrValue, QFileInfo(iconf->getAbsolutePath()).absoluteFilePath());
            }
        }
    }

    QMap <QString, IniNode*>::const_iterator i = m_subSection.constBegin();

    while(i != m_subSection.constEnd()) {
        i.value()->saveToFile(iconf, m_sectionName, isExport);
        i++;
    }
}

void IniNode::removeMyself()
{
    clearBlock();
    if(parent)
        parent->removeChild(m_sectionName);
}

void IniNode::dump(int l)
{
    /*
	if(l == 0)
		printf("\n");

	for(int k = 0; k < l; k++)
		printf(" ");

    if(m_subSection.size() != 0)
        printf("[%s = %s]\n", m_sectionName.toLatin1().data(), m_enabledOrValue.toLatin1().data());
	else
        printf("%s = %s\n", m_sectionName.toLatin1().data(), m_enabledOrValue.toLatin1().data());

    QMap <QString, IniNode*>::const_iterator i = m_subSection.constBegin();

    while(i != m_subSection.constEnd()) {
		i.value()->dump(l + 1);
		i++;
	}
    */
}

IniNode& IniNode::operator[](QString n)
{
    if(m_subSection[n] == NULL) {
        IniNode *newSection = new IniNode(this->m_pConfig, n,this, QString());
        m_subSection.insert(n, newSection);
	}
    return *(m_subSection[n]);
}

void IniNode::insertSection(const QString & str, const QString &value)
{
  if(m_subSection.contains(str))
  {
      m_subSection[str]->m_enabledOrValue=value;
      return;
  }
  IniNode *newSection = new IniNode(this->m_pConfig, str,false,this, QString());
  newSection->m_enabledOrValue=value;
  m_subSection.insert(str,newSection);
}

IniNode& IniNode::operator= (QString v)
{
    m_enabledOrValue = v;
    m_pConfig->setModify(1);
	return (*this);
}

void IniNode::clearBlock(QString *target, bool dis)
{
    QMap <QString, IniNode*>::const_iterator i = m_subSection.constBegin();

    while(i != m_subSection.constEnd()) {
		if((target == NULL) || (*target == i.key())) {
			if(i.value()) {
                if(dis)
                    qInfo()<<"!!!!!!!!!!delete:"<<i.key()<<i.value();
                i.value()->clearBlock(NULL,dis);
                m_pConfig->setModify(1);
				delete i.value();
			}
		}
		i++;
    }
    if(dis)
        qInfo()<<m_subSection.keys();
	if(target != NULL)
        m_subSection.remove(*target);
	else
        m_subSection.clear();
    if(dis)
        qInfo()<<m_subSection.keys();
}

void IniNode::reName(QString src, QString dst)
{
    IniNode *c = m_subSection[src];
	QStringList nameList;

	if(c) {
        c->m_sectionName = dst;
        m_subSection.remove(src);
        m_subSection.insert(dst, c);

		c->getChildName(nameList);

		for(int i = 0; i < nameList.size(); i++) {
            if(nameList[i].contains(src)) {
				QString newname = nameList[i];
                m_pConfig->setModify(1);
				newname.replace(src, dst);
				c->reName(nameList[i], newname);
			}
		}
	}
}
