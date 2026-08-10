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
};

QTEST_MAIN(MqttTopic_test)
#include "MqttTopic_test.moc"
