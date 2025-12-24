#ifndef ICONFIG_H
#define ICONFIG_H

#include <QSettings>
#include <QDebug>
#include <QMap>
#include <QMutex>
/// @date: 2023.08.30 change by name
/// @brief:
class Iconfig;

class IniNode {

private:
    Iconfig *m_pConfig;
    QString m_sectionName, m_enabledOrValue;
    QMap <QString, IniNode*> m_subSection;
  //父亲节点
    IniNode* parent;
public:
    IniNode(Iconfig*, QString,IniNode* parent, QString v = "0");
    IniNode(Iconfig*,QString,bool loadconfig,IniNode*parent ,QString v = "0");//控制是否从config加载数据
    IniNode(){}
	void dump(int l = 0);

    void setParent(IniNode* pare){parent=pare;}

	void getChildName(QStringList &);
    QString name() {return m_sectionName;}
    QString data() {return m_enabledOrValue;}
    int count() {return m_subSection.size();}
    //此函数有个问题,新生成的Node会自动读取IConfig中数据，导致有些节点删除不掉
    IniNode &operator [](QString);
    void insertSection(const QString&,const QString& value="V");
    QString operator()() {return m_enabledOrValue;}
    IniNode& operator= (QString);
    void clearBlock(QString *target = NULL,bool dis=false);
	void reName(QString, QString);
    void saveToFile(Iconfig *, QString, bool isExport = false);

    void removeChild(QString name){m_subSection.remove(name);};

    void removeMyself();
    friend class Iconfig;
    const QMap<QString, IniNode *> &subSection() const;
};

typedef QSharedPointer<QSettings> MSetting;
class Iconfig
{
private:
//    QSettings *m_settings = nullptr;
    MSetting m_settings;
    QString m_settingsFileAbsPath;
	QMutex mutex;

    //存储所有配置参数的树
    IniNode *m_rootSection;
	int modifyFlag = 0;

	QString readIniString(QString, QString);
	QString getValueFast(QString b, QString k){return readIniString(b, k);}
	void getSectionValues(QMap <QString, QString> &);
	void loadPreDefinedConfig();


public:
    static const char *m_rootSectionName;

    Iconfig(const QString &fileName);
	~Iconfig();
    bool isNull() {return (m_settings ? false : true);}
    QString getAbsolutePath() {return m_settingsFileAbsPath;}

	void writeIniString(QString, QString, QString);
	void getSectionValues(QString, QMap <QString, QString> &);
    IniNode &getConf(QString n) {return (*m_rootSection)[QString(n)];}
    void savePreDefinedConfig(QString, bool isExport = false);
    void exportProject(const QString &fileName);
	void setModify(int s) {if(s != modifyFlag) modifyFlag = s;}
	int isModified() {return modifyFlag;}
    void dump(){if(m_rootSection) m_rootSection->dump();}
};

#endif
