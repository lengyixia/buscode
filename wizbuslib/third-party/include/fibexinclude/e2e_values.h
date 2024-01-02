#pragma once
#if 0
#include <QObject>

#include "platform.h"
#include "asam_fibex_export.h"

#include "FBSignal.h"
#include "FBPdu.h"
#include "FBFrame.h"
#include "FBChannel.h"
#include "FBEcu.h"
#include "FBCluster.h"
#include "FBSignalGroup.h"

#include "FXFibex.h"

#include <QObject>

class QDomElement;

namespace ASAM {
namespace FIBEX {

class E2EVariables
{
	QString idx;
	QString name;
	
	QHash<QString, E2EVariables*> m_variables;
}

class DHUE2EValues
{
public:
    DHUE2EValues();

    /**
     * @brief Load Database
     * @param[in] filename File Name
     *
     * Loads database.
     */
    bool load(const QDomElement &element);

public:
    bool ReadValues2Db();

    QHash<QString, E2EVariables*> m_variables;

    const FBCluster *getFirstCluster();
    const FBChannel *getChannelByName(const QString &channelName = "Channel_A");
    const FBEcu *getNodeByName(const QString &nodeName, const QString &channelName = "Channel_A");
    const FBFrame *getFrameByName(const QString &frameName);
    bool createSigByUpdatebit();
private:
    QDomElement *m_domElement;

};

}
}
#endif

