#pragma once

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QString>

#include <mosquitto.h>

#include "MqttBrokerConfig.h"
#include "calibration/CalibrationCommandSender.h"
#include "calibration/CalibrationResult.h"

class MqttConnectionMonitor : public QObject, public CalibrationCommandSender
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

    static void handleMessage(mosquitto* mosq, void* userData, const mosquitto_message* message);

    // Losing the broker forgets every room's online/offline status (kept
    // lastSeen): after a reconnect a room is online only once the broker
    // re-sends its retained status.
    static void handleDisconnect(mosquitto* mosq, void* userData, int resultCode);

    // Publishes the target (QoS 1, never retained - a retained command would
    // re-run on every node reconnect). False if not connected or invalid.
    bool sendCalibrationCommand(const QString& room, int targetCo2Ppm) override;

signals:
    void onlineChanged();

    void roomSeen(const QString& room);

    void calibrationResultReceived(const QString& room, const CalibrationResult& result);

private:
    static void handleConnect(mosquitto* mosq, void* userData, int resultCode);
    static void handleLog(mosquitto* mosq, void* userData, int level, const char* str);

    void setOnline(bool online);
    void recordRoomStatus(const QString& room, bool online);
    void recordRoomSeen(const QString& room);

    MqttBrokerConfig m_config;
    mosquitto* m_mosq = nullptr;
    bool m_online = false;
    QHash<QString, bool> m_onlineByRoom;
    QHash<QString, QDateTime> m_lastSeenByRoom;
};
