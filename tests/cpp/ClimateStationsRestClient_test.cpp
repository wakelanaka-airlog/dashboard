#include <QTest>

#include "restapi/ClimateStationsRestClient.h"

class ClimateStationsRestClient_test : public QObject
{
    Q_OBJECT

private slots:
    void parsesWellFormedResponse()
    {
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T12:00:00Z", "co2_ppm": 612,
             "temperature_celsius": 22.4, "humidity_percent": 58.3}
        ])";

        const QVector<ClimateStation> stations = ClimateStationsRestClient::parseLatestResponse(json);

        QCOMPARE(stations.size(), 1);
        QCOMPARE(stations.first().location, QStringLiteral("living_room"));
        QCOMPARE(stations.first().name, QStringLiteral("Living Room"));
        QCOMPARE(stations.first().temperatureC, 22.4);
        QCOMPARE(stations.first().co2Ppm, 612);
        QCOMPARE(stations.first().humidityPct, 58);
    }

    void parsesMultipleRooms()
    {
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T12:00:00Z", "co2_ppm": 612,
             "temperature_celsius": 22.4, "humidity_percent": 58.3},
            {"room": "bedroom", "time": "2026-08-09T12:00:05Z", "co2_ppm": 500,
             "temperature_celsius": 20.1, "humidity_percent": 50.0}
        ])";

        QCOMPARE(ClimateStationsRestClient::parseLatestResponse(json).size(), 2);
    }

    void emptyArrayYieldsNoStations()
    {
        QVERIFY(ClimateStationsRestClient::parseLatestResponse("[]").isEmpty());
    }

    void malformedJsonYieldsNoStations()
    {
        QVERIFY(ClimateStationsRestClient::parseLatestResponse("not json").isEmpty());
        QVERIFY(ClimateStationsRestClient::parseLatestResponse("{}").isEmpty());
    }

    void entriesWithoutRoomAreSkipped()
    {
        const QByteArray json = R"([{"time": "2026-08-09T12:00:00Z", "co2_ppm": 612,
             "temperature_celsius": 22.4, "humidity_percent": 58.3}])";

        QVERIFY(ClimateStationsRestClient::parseLatestResponse(json).isEmpty());
    }

    void newlyFetchedStationsDefaultToOfflineUntilLivenessIsApplied()
    {
        const QByteArray json = R"([{"room": "living_room", "time": "2026-08-09T12:00:00Z", "co2_ppm": 612,
             "temperature_celsius": 22.4, "humidity_percent": 58.3}])";

        QVERIFY(!ClimateStationsRestClient::parseLatestResponse(json).first().online);
    }
};

QTEST_MAIN(ClimateStationsRestClient_test)
#include "ClimateStationsRestClient_test.moc"
