#include <QTest>

#include "mqtt/MqttTopic.h"

class MqttTopic_test : public QObject
{
    Q_OBJECT

private slots:
    void extractsRoomFromWellFormedStatusTopic()
    {
        QCOMPARE(MqttTopic::roomFromStatusTopic(QStringLiteral("wakelanaka-airlog/air-node/living_room/status")),
                 QStringLiteral("living_room"));
    }

    void rejectsWrongSegmentCount()
    {
        QVERIFY(MqttTopic::roomFromStatusTopic(QStringLiteral("wakelanaka-airlog/air-node/status")).isEmpty());
        QVERIFY(MqttTopic::roomFromStatusTopic(QStringLiteral("wakelanaka-airlog/air-node/living_room/status/extra"))
            .isEmpty());
    }

    void rejectsWrongPrefix()
    {
        QVERIFY(MqttTopic::roomFromStatusTopic(QStringLiteral("other-project/air-node/living_room/status")).isEmpty());
    }

    void rejectsWrongDeviceSegment()
    {
        QVERIFY(
            MqttTopic::roomFromStatusTopic(QStringLiteral("wakelanaka-airlog/soil-node/living_room/status")).isEmpty());
    }

    void rejectsWrongSuffix()
    {
        QVERIFY(MqttTopic::roomFromStatusTopic(QStringLiteral("wakelanaka-airlog/air-node/living_room/measurement"))
            .isEmpty());
    }

    void extractsRoomFromWellFormedMeasurementTopic()
    {
        QCOMPARE(
            MqttTopic::roomFromMeasurementTopic(QStringLiteral("wakelanaka-airlog/air-node/living_room/measurement")),
            QStringLiteral("living_room"));
    }

    void extractsRoomFromWellFormedCalibrationResultTopic()
    {
        QCOMPARE(MqttTopic::roomFromCalibrationResultTopic(
                     QStringLiteral("wakelanaka-airlog/air-node/bedroom/calibration")),
                 QStringLiteral("bedroom"));
    }

    void calibrationResultParserRejectsStatusTopic()
    {
        QVERIFY(MqttTopic::roomFromCalibrationResultTopic(QStringLiteral("wakelanaka-airlog/air-node/bedroom/status"))
            .isEmpty());
    }

    void buildsCalibrationCommandTopicMatchingAirNode()
    {
        // Must match air-node's AirNodeTopic::calibrationCommandTopic().
        QCOMPARE(MqttTopic::calibrationCommandTopic(QStringLiteral("bedroom")),
                 QStringLiteral("wakelanaka-airlog/air-node/bedroom/command/calibrate"));
    }

    void calibrationCommandTopicRejectsRoomsThatWouldEscapeTheirTopic()
    {
        QVERIFY(MqttTopic::calibrationCommandTopic(QString()).isEmpty());
        QVERIFY(MqttTopic::calibrationCommandTopic(QStringLiteral("bed/room")).isEmpty());
        QVERIFY(MqttTopic::calibrationCommandTopic(QStringLiteral("+")).isEmpty());
        QVERIFY(MqttTopic::calibrationCommandTopic(QStringLiteral("#")).isEmpty());
    }

    void measurementParserRejectsStatusTopic()
    {
        QVERIFY(MqttTopic::roomFromMeasurementTopic(QStringLiteral("wakelanaka-airlog/air-node/living_room/status"))
            .isEmpty());
    }
};

QTEST_MAIN(MqttTopic_test)
#include "MqttTopic_test.moc"
