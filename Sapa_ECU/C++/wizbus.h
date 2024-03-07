#ifndef WIZBUS_H
#define WIZBUS_H

#include <QObject>

class Wizbus : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList ports READ ports WRITE setPorts NOTIFY portsChanged)
    Q_PROPERTY(bool openState READ openState WRITE setOpenState NOTIFY openStateChanged)
    Q_PROPERTY(bool simulationRunning READ simulationRunning WRITE setSimulationRunning NOTIFY simulationRunningChanged)
    Q_PROPERTY(int allSendBytes READ allSendBytes WRITE setAllSendBytes NOTIFY allSendBytesChanged)
    Q_PROPERTY(bool isoTpEnable READ isoTpEnable WRITE setIsoTpEnable NOTIFY isoTpEnableChanged)
public:
    explicit Wizbus(QObject *parent = nullptr);
    explicit Wizbus(QStringList m_ports) : m_ports(std::move(m_ports)) {}
    QStringList ports() const;

    Q_INVOKABLE void getAllPort();
    Q_INVOKABLE void openPort(const QString& port);
    Q_INVOKABLE void setCanfdEnable(const QString& port,bool enable,const QString& str);
    Q_INVOKABLE void closePort();
    Q_INVOKABLE void startSimulation();
    Q_INVOKABLE void stopSimulation();
    Q_INVOKABLE void sendResponse(const QString& response, bool brs);
    Q_INVOKABLE void sendSetId(const QString& request,const QString& response);

    bool openState() const;
    void setOpenState(bool newOpenState);

    bool simulationRunning() const;
    void setSimulationRunning(bool newSimulationRunning);

    int allSendBytes() const;
    void setAllSendBytes(int newAllSendBytes);

    bool isoTpEnable() const;
    void setIsoTpEnable(bool newIsoTpEnable);

signals:
    void portsChanged();
    void openStateChanged();
    void recievedRequest(const QString& request);
    void simulationRunningChanged();
    void simulationFinished();

    void allSendBytesChanged();
    void lastSendResponse(const QString& resp);
    void isoTpEnableChanged();

private:
    QStringList m_ports;
    QString currentOpenPort;
    void setPorts(const QStringList &newPorts);
    bool m_openState=false;
    bool m_simulationRunning=false;
    void runSimulation();
    int m_allSendBytes=0;
    bool m_isoTpEnable=false;

};

#endif // WIZBUS_H
