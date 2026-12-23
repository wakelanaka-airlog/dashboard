#include <QSignalSpy>
#include <QTest>

#include "mqtt/MqttConnectionMonitor.h"

namespace
{
    mosquitto_message toMessage(const QByteArray& topic, const QByteArray& payload)
    {
        mosquitto_message message{};
        message.topic = const_cast<char*>(topic.constData());
        message.payload = const_cast<void*>(static_cast<const void*>(payload.constData()));
        message.payloadlen = payload.size();
        return message;
    }
}

class MqttConnectionMonitor_test : public QObject
{
    Q_OBJECT

private slots:
    void connectAcceptedIsTrueOnlyForSuccessReasonCode()
    {
        QCOMPARE(MqttConnectionMonitor::connectAccepted(0), true);
        QCOMPARE(MqttConnectionMonitor::connectAccepted(1), false);
        QCOMPARE(MqttConnectionMonitor::connectAccepted(5), false);
    }

    void startsOffline()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QCOMPARE(monitor.online(), false);
    }

    void startWithoutHostConfiguredStaysOfflineAndDoesNotCrash()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy onlineSpy(&monitor, &MqttConnectionMonitor::onlineChanged);

        monitor.start();

        QCOMPARE(monitor.online(), false);
        QCOMPARE(onlineSpy.count(), 0);
    }

    void handleMessageOnStatusTopicRecordsOnlineAndLastSeen()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        const QByteArray topic = "wakelanaka-airlog/air-node/living_room/status";
        const QByteArray payload = "online";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QCOMPARE(monitor.onlineByRoom().value(QStringLiteral("living_room")), true);
        QVERIFY(monitor.lastSeenByRoom().contains(QStringLiteral("living_room")));
    }

    void disconnectForgetsRoomStatusButKeepsLastSeen()
    {
        // After a reconnect a room only counts as online again once the
        // broker re-sends its retained status - not from the stale entry.
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        const QByteArray topic = "wakelanaka-airlog/air-node/living_room/status";
        const QByteArray payload = "online";
        const mosquitto_message message = toMessage(topic, payload);
        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        MqttConnectionMonitor::handleDisconnect(nullptr, &monitor, 0);

        QVERIFY(monitor.onlineByRoom().isEmpty());
        QVERIFY(monitor.lastSeenByRoom().contains(QStringLiteral("living_room")));
        QVERIFY(!monitor.online());
    }

    void handleMessageOnStatusTopicWithOfflinePayloadRecordsOffline()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        const QByteArray topic = "wakelanaka-airlog/air-node/living_room/status";
        const QByteArray payload = "offline";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QCOMPARE(monitor.onlineByRoom().value(QStringLiteral("living_room"), true), false);
    }

    void handleMessageOnMeasurementTopicRecordsLastSeenButNotOnlineByRoom()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        const QByteArray topic = "wakelanaka-airlog/air-node/living_room/measurement";
        const QByteArray payload = R"({"co2_ppm":612,"temperature_celsius":22.4,"humidity_percent":58.3})";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QVERIFY(monitor.lastSeenByRoom().contains(QStringLiteral("living_room")));
        QVERIFY(!monitor.onlineByRoom().contains(QStringLiteral("living_room")));
    }

    void handleMessageEmitsRoomSeenForBothStatusAndMeasurementTopics()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy roomSeenSpy(&monitor, &MqttConnectionMonitor::roomSeen);

        const QByteArray statusTopic = "wakelanaka-airlog/air-node/living_room/status";
        const QByteArray statusPayload = "online";
        const mosquitto_message statusMessage = toMessage(statusTopic, statusPayload);
        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &statusMessage);

        const QByteArray measurementTopic = "wakelanaka-airlog/air-node/living_room/measurement";
        const QByteArray measurementPayload = "{}";
        const mosquitto_message measurementMessage = toMessage(measurementTopic, measurementPayload);
        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &measurementMessage);

        QCOMPARE(roomSeenSpy.count(), 2);
    }

    void handleMessageOnCalibrationTopicEmitsParsedResult()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy resultSpy(&monitor, &MqttConnectionMonitor::calibrationResultReceived);
        const QByteArray topic = "wakelanaka-airlog/air-node/bedroom/calibration";
        const QByteArray payload =
            R"({"timestamp":1738156800000,"targetCo2Ppm":425,"success":true,"correctionPpm":-50})";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QCOMPARE(resultSpy.count(), 1);
        QCOMPARE(resultSpy.at(0).at(0).toString(), QStringLiteral("bedroom"));
        const auto result = resultSpy.at(0).at(1).value<CalibrationResult>();
        QVERIFY(result.success);
        QCOMPARE(result.correctionPpm, -50);
    }

    void handleMessageOnCalibrationTopicIgnoresMalformedPayload()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy resultSpy(&monitor, &MqttConnectionMonitor::calibrationResultReceived);
        const QByteArray topic = "wakelanaka-airlog/air-node/bedroom/calibration";
        const QByteArray payload = "not json";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QCOMPARE(resultSpy.count(), 0);
    }

    void handleMessageOnCalibrationTopicDoesNotCountAsRoomSeen()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy roomSeenSpy(&monitor, &MqttConnectionMonitor::roomSeen);
        const QByteArray topic = "wakelanaka-airlog/air-node/bedroom/calibration";
        const QByteArray payload = R"({"timestamp":1,"targetCo2Ppm":425,"success":false,"correctionPpm":null})";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QCOMPARE(roomSeenSpy.count(), 0);
    }

    void sendCalibrationCommandFailsWhenNotConnected()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};

        QCOMPARE(monitor.sendCalibrationCommand(QStringLiteral("bedroom"), 425), false);
    }

    void handleMessageOnUnrelatedTopicIsIgnored()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy roomSeenSpy(&monitor, &MqttConnectionMonitor::roomSeen);
        const QByteArray topic = "some/other/topic";
        const QByteArray payload = "irrelevant";
        const mosquitto_message message = toMessage(topic, payload);

        MqttConnectionMonitor::handleMessage(nullptr, &monitor, &message);

        QVERIFY(monitor.onlineByRoom().isEmpty());
        QVERIFY(monitor.lastSeenByRoom().isEmpty());
        QCOMPARE(roomSeenSpy.count(), 0);
    }
};

QTEST_MAIN(MqttConnectionMonitor_test)
#include "MqttConnectionMonitor_test.moc"
