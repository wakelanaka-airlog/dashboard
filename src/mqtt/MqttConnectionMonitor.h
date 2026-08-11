#pragma once

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QString>

#include <mosquitto.h>

#include "MqttBrokerConfig.h"

class MqttConnectionMonitor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool online READ online NOTIFY onlineChanged)

public:
    explicit MqttConnectionMonitor(MqttBrokerConfig config, QObject* parent = nullptr);
    ~MqttConnectionMonitor() override;

    bool online() const;

    void start();

    static bool connectAccepted(int resultCode);

    QHash<QString, bool> onlineByRoom() const;

    QHash<QString, QDateTime> lastSeenByRoom() const;

signals:
    void onlineChanged();

    void roomSeen(const QString& room);

private:
    static void handleConnect(mosquitto* mosq, void* userData, int resultCode);
    static void handleDisconnect(mosquitto* mosq, void* userData, int resultCode);
    static void handleLog(mosquitto* mosq, void* userData, int level, const char* str);
    static void handleMessage(mosquitto* mosq, void* userData, const mosquitto_message* message);

    void setOnline(bool online);
    void recordRoomStatus(const QString& room, bool online);

    MqttBrokerConfig m_config;
    mosquitto* m_mosq = nullptr;
    bool m_online = false;
    QHash<QString, bool> m_onlineByRoom;
    QHash<QString, QDateTime> m_lastSeenByRoom;
};
