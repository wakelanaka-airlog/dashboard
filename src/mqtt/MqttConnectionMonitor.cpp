#include "MqttConnectionMonitor.h"

#include <utility>

#include <QByteArray>
#include <QDebug>
#include <QMetaObject>

#include "MqttTopic.h"
#include "calibration/CalibrationPayload.h"

namespace
{
    constexpr int kKeepaliveSeconds = 15;
    constexpr int kReconnectDelayMinSeconds = 1;
    constexpr int kReconnectDelayMaxSeconds = 30;
    constexpr const char* kStationStatusTopicFilter = "wakelanaka-airlog/air-node/+/status";
    constexpr const char* kStationMeasurementTopicFilter = "wakelanaka-airlog/air-node/+/measurement";
    constexpr const char* kStationCalibrationTopicFilter = "wakelanaka-airlog/air-node/+/calibration";
    constexpr int kCalibrationCommandQos = 1;
    constexpr int kStationSubscribeQos = 1;
    constexpr const char* kOnlinePayload = "online";

    struct MosquittoLibraryGuard
    {
        MosquittoLibraryGuard() { mosquitto_lib_init(); }
        ~MosquittoLibraryGuard() { mosquitto_lib_cleanup(); }
    };

    void ensureMosquittoLibraryInitialized()
    {
        static MosquittoLibraryGuard guard;
    }
}

MqttConnectionMonitor::MqttConnectionMonitor(MqttBrokerConfig config, QObject* parent)
    : QObject(parent)
      , m_config(std::move(config))
{
}

MqttConnectionMonitor::~MqttConnectionMonitor()
{
    if (m_mosq)
    {
        mosquitto_loop_stop(m_mosq, true);
        mosquitto_destroy(m_mosq);
    }
}

bool MqttConnectionMonitor::online() const
{
    return m_online;
}

void MqttConnectionMonitor::start()
{
    if (!m_config.isValid())
    {
        qWarning() << "MqttConnectionMonitor: MQTT_BROKER_URL is unset or invalid - MQTT "
            "connectivity check disabled, indicator will stay \"MQTT OFFLINE\"";
        return;
    }

    ensureMosquittoLibraryInitialized();

    m_mosq = mosquitto_new(nullptr, true, this);
    if (!m_mosq)
    {
        qWarning() << "MqttConnectionMonitor: mosquitto_new() failed (out of memory?)";
        return;
    }

    if (m_config.hasCredentials())
    {
        const QByteArray username = m_config.username.toUtf8();
        const QByteArray password = m_config.password.toUtf8();
        mosquitto_username_pw_set(m_mosq, username.constData(), password.constData());
    }

    mosquitto_connect_callback_set(m_mosq, &MqttConnectionMonitor::handleConnect);
    mosquitto_disconnect_callback_set(m_mosq, &MqttConnectionMonitor::handleDisconnect);
    mosquitto_log_callback_set(m_mosq, &MqttConnectionMonitor::handleLog);
    mosquitto_message_callback_set(m_mosq, &MqttConnectionMonitor::handleMessage);
    mosquitto_reconnect_delay_set(m_mosq, kReconnectDelayMinSeconds, kReconnectDelayMaxSeconds, true);

    qInfo().noquote() << QStringLiteral("MqttConnectionMonitor: connecting to %1:%2 (%3)")
                         .arg(m_config.host)
                         .arg(m_config.port)
                         .arg(m_config.hasCredentials()
                                  ? QStringLiteral("with credentials")
                                  : QStringLiteral("no credentials"));

    const QByteArray host = m_config.host.toUtf8();
    const int rc = mosquitto_connect_async(m_mosq, host.constData(), m_config.port, kKeepaliveSeconds);
    if (rc != MOSQ_ERR_SUCCESS)
    {
        qWarning() << "MqttConnectionMonitor: mosquitto_connect_async() failed:" << mosquitto_strerror(rc)
            << "- will keep retrying in the background";
    }
    mosquitto_loop_start(m_mosq);
}

bool MqttConnectionMonitor::connectAccepted(int resultCode)
{
    return resultCode == 0;
}

void MqttConnectionMonitor::handleConnect(mosquitto* mosq, void* userData, int resultCode)
{
    auto* self = static_cast<MqttConnectionMonitor*>(userData);
    const bool accepted = connectAccepted(resultCode);
    if (accepted)
    {
        qInfo() << "MqttConnectionMonitor: connected to MQTT broker";
        mosquitto_subscribe(mosq, nullptr, kStationStatusTopicFilter, kStationSubscribeQos);
        mosquitto_subscribe(mosq, nullptr, kStationMeasurementTopicFilter, kStationSubscribeQos);
        mosquitto_subscribe(mosq, nullptr, kStationCalibrationTopicFilter, kStationSubscribeQos);
    }
    else
    {
        qWarning() << "MqttConnectionMonitor: broker rejected the connection:" << mosquitto_connack_string(resultCode);
    }
    QMetaObject::invokeMethod(self, [self, accepted] { self->setOnline(accepted); });
}

void MqttConnectionMonitor::handleDisconnect(mosquitto* mosq, void* userData, const int resultCode)
{
    Q_UNUSED(mosq)
    auto* self = static_cast<MqttConnectionMonitor*>(userData);
    qWarning() << "MqttConnectionMonitor: disconnected from MQTT broker:" << mosquitto_strerror(resultCode);
    QMetaObject::invokeMethod(self, [self] {
        self->m_onlineByRoom.clear();
        self->setOnline(false);
    });
}

void MqttConnectionMonitor::handleLog(mosquitto* mosq, void* userData, const int level, const char* str)
{
    Q_UNUSED(mosq)
    Q_UNUSED(userData)
    if (level == MOSQ_LOG_ERR || level == MOSQ_LOG_WARNING)
        qWarning() << "MqttConnectionMonitor:" << str;
}

void MqttConnectionMonitor::handleMessage(mosquitto* mosq, void* userData, const mosquitto_message* message)
{
    Q_UNUSED(mosq)
    const QString topic = QString::fromUtf8(message->topic);
    auto* self = static_cast<MqttConnectionMonitor*>(userData);

    const QString statusRoom = MqttTopic::roomFromStatusTopic(topic);
    if (!statusRoom.isEmpty())
    {
        const QByteArray payload =
            QByteArray::fromRawData(static_cast<const char*>(message->payload), message->payloadlen);
        const bool online = payload == kOnlinePayload;
        QMetaObject::invokeMethod(self, [self, statusRoom, online] { self->recordRoomStatus(statusRoom, online); });
        return;
    }

    const QString measurementRoom = MqttTopic::roomFromMeasurementTopic(topic);
    if (!measurementRoom.isEmpty())
    {
        QMetaObject::invokeMethod(self, [self, measurementRoom] { self->recordRoomSeen(measurementRoom); });
        return;
    }

    const QString calibrationRoom = MqttTopic::roomFromCalibrationResultTopic(topic);
    if (!calibrationRoom.isEmpty())
    {
        const QByteArray payload(static_cast<const char*>(message->payload), message->payloadlen);
        const auto result = CalibrationPayload::parseResult(payload);
        if (!result)
        {
            qWarning().noquote() << "MqttConnectionMonitor: ignoring malformed calibration result for" << calibrationRoom;
            return;
        }
        const CalibrationResult parsed = *result;
        QMetaObject::invokeMethod(self, [self, calibrationRoom, parsed] {
            emit self->calibrationResultReceived(calibrationRoom, parsed);
        });
    }
}

bool MqttConnectionMonitor::sendCalibrationCommand(const QString& room, const int targetCo2Ppm)
{
    const QByteArray topic = MqttTopic::calibrationCommandTopic(room).toUtf8();
    if (topic.isEmpty() || !CalibrationPayload::isValidTarget(targetCo2Ppm))
        return false;
    if (!m_mosq || !m_online)
        return false;

    const QByteArray payload = CalibrationPayload::commandPayload(targetCo2Ppm);
    const int rc = mosquitto_publish(m_mosq, nullptr, topic.constData(), static_cast<int>(payload.size()),
                                     payload.constData(), kCalibrationCommandQos, false);
    if (rc != MOSQ_ERR_SUCCESS)
    {
        qWarning() << "MqttConnectionMonitor: publishing calibration command failed:" << mosquitto_strerror(rc);
        return false;
    }
    return true;
}

void MqttConnectionMonitor::setOnline(bool online)
{
    if (m_online == online)
        return;
    m_online = online;
    emit onlineChanged();
}

void MqttConnectionMonitor::recordRoomStatus(const QString& room, bool online)
{
    m_onlineByRoom.insert(room, online);
    recordRoomSeen(room);
}

void MqttConnectionMonitor::recordRoomSeen(const QString& room)
{
    m_lastSeenByRoom.insert(room, QDateTime::currentDateTimeUtc());
    emit roomSeen(room);
}

QHash<QString, bool> MqttConnectionMonitor::onlineByRoom() const
{
    return m_onlineByRoom;
}

QHash<QString, QDateTime> MqttConnectionMonitor::lastSeenByRoom() const
{
    return m_lastSeenByRoom;
}
