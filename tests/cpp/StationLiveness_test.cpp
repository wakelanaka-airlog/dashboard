#include <QTest>

#include "models/StationLiveness.h"

class StationLiveness_test : public QObject
{
    Q_OBJECT

private slots:
    void formatLastSeenTextForInvalidLastSeen()
    {
        QCOMPARE(StationLiveness::formatLastSeenText(QDateTime(), QDateTime::currentDateTimeUtc()),
                 QStringLiteral("never"));
    }

    void formatLastSeenTextUsesSecondsMinutesHours()
    {
        const QDateTime now = QDateTime::currentDateTimeUtc();
        QCOMPARE(StationLiveness::formatLastSeenText(now.addSecs(-4), now), QStringLiteral("4s ago"));
        QCOMPARE(StationLiveness::formatLastSeenText(now.addSecs(-14 * 60), now), QStringLiteral("14m ago"));
        QCOMPARE(StationLiveness::formatLastSeenText(now.addSecs(-3 * 3600), now), QStringLiteral("3h ago"));
    }

    void applyLivenessFillsOnlineAndLastSeenTextByLocation()
    {
        ClimateStation station;
        station.location = QStringLiteral("living_room");

        const QDateTime now = QDateTime::currentDateTimeUtc();
        QHash<QString, bool> onlineByRoom;
        onlineByRoom.insert(QStringLiteral("living_room"), true);
        QHash<QString, QDateTime> lastSeenByRoom;
        lastSeenByRoom.insert(QStringLiteral("living_room"), now.addSecs(-5));

        const QVector<ClimateStation> result = StationLiveness::applyLiveness(
            {station}, onlineByRoom, lastSeenByRoom, true, now);

        QCOMPARE(result.size(), 1);
        QVERIFY(result.first().online);
        QCOMPARE(result.first().lastSeenText, QStringLiteral("5s ago"));
    }

    void applyLivenessReflectsOfflineStatusEvenIfRecentlySeen()
    {
        ClimateStation station;
        station.location = QStringLiteral("living_room");

        const QDateTime now = QDateTime::currentDateTimeUtc();
        QHash<QString, bool> onlineByRoom;
        onlineByRoom.insert(QStringLiteral("living_room"), false);
        QHash<QString, QDateTime> lastSeenByRoom;
        lastSeenByRoom.insert(QStringLiteral("living_room"), now);

        const QVector<ClimateStation> result = StationLiveness::applyLiveness(
            {station}, onlineByRoom, lastSeenByRoom, true, now);

        QVERIFY(!result.first().online);
        QCOMPARE(result.first().lastSeenText, QStringLiteral("0s ago"));
    }

    void applyLivenessLeavesUnseenRoomsOffline()
    {
        ClimateStation station;
        station.location = QStringLiteral("bedroom");

        const QVector<ClimateStation> result = StationLiveness::applyLiveness(
            {station}, {}, {}, true, QDateTime::currentDateTimeUtc());

        QCOMPARE(result.size(), 1);
        QVERIFY(!result.first().online);
        QCOMPARE(result.first().lastSeenText, QStringLiteral("never"));
    }

    void applyLivenessMarksEveryStationOfflineWhileBrokerIsDisconnected()
    {
        // Without the broker the per-room status is stale - a node switched
        // off meanwhile would otherwise still look online.
        ClimateStation livingRoom;
        livingRoom.location = QStringLiteral("living_room");
        ClimateStation bedroom;
        bedroom.location = QStringLiteral("bedroom");
        QHash<QString, bool> onlineByRoom;
        onlineByRoom.insert(QStringLiteral("living_room"), true);
        onlineByRoom.insert(QStringLiteral("bedroom"), true);

        const QVector<ClimateStation> result = StationLiveness::applyLiveness(
            {livingRoom, bedroom}, onlineByRoom, {}, false, QDateTime::currentDateTimeUtc());

        QVERIFY(!result.at(0).online);
        QVERIFY(!result.at(1).online);
    }

    void applyLivenessKeepsLastSeenTextWhileBrokerIsDisconnected()
    {
        ClimateStation station;
        station.location = QStringLiteral("living_room");
        const QDateTime now = QDateTime::currentDateTimeUtc();
        QHash<QString, QDateTime> lastSeenByRoom;
        lastSeenByRoom.insert(QStringLiteral("living_room"), now.addSecs(-3 * 60));

        const QVector<ClimateStation> result = StationLiveness::applyLiveness(
            {station}, {{QStringLiteral("living_room"), true}}, lastSeenByRoom, false, now);

        QCOMPARE(result.first().lastSeenText, QStringLiteral("3m ago"));
    }
};

QTEST_MAIN(StationLiveness_test)
#include "StationLiveness_test.moc"
