#include <QSignalSpy>
#include <QTest>

#include "restapi/OutdoorRestClient.h"

class OutdoorRestClient_test : public QObject
{
    Q_OBJECT

private slots:
    void parsesLatestOutdoorReading()
    {
        const QByteArray json = R"({"time": "2026-12-22T14:00:00+01:00", "temperature_celsius": 4.2,
            "humidity_percent": 81.0, "weather_code": 3, "is_day": true})";

        const std::optional<OutdoorWeather> weather = OutdoorRestClient::parseLatestResponse(json);

        QVERIFY(weather.has_value());
        QCOMPARE(weather->time.toUTC(), QDateTime(QDate(2026, 12, 22), QTime(13, 0), QTimeZone::UTC));
        QCOMPARE(weather->temperatureC, 4.2);
        QCOMPARE(weather->humidityPct, 81.0);
        QCOMPARE(weather->weatherCode, 3);
        QCOMPARE(weather->isDay, true);
    }

    void rejectsMalformedResponses_data()
    {
        QTest::addColumn<QByteArray>("json");
        QTest::newRow("not json") << QByteArray("nope");
        QTest::newRow("array") << QByteArray("[]");
        QTest::newRow("404 detail") << QByteArray(R"({"detail": "No outdoor readings yet"})");
        QTest::newRow("bad time") << QByteArray(R"({"time": "x", "temperature_celsius": 4.2,
            "humidity_percent": 81, "weather_code": 3, "is_day": true})");
        QTest::newRow("temperature as string") << QByteArray(R"({"time": "2026-12-22T13:00:00Z",
            "temperature_celsius": "4.2", "humidity_percent": 81, "weather_code": 3, "is_day": true})");
        QTest::newRow("missing humidity") << QByteArray(R"({"time": "2026-12-22T13:00:00Z",
            "temperature_celsius": 4.2, "weather_code": 3, "is_day": true})");
    }

    void rejectsMalformedResponses()
    {
        QFETCH(QByteArray, json);
        QVERIFY(!OutdoorRestClient::parseLatestResponse(json).has_value());
    }

    void fetchWithoutConfiguredUrlReportsFailure()
    {
        OutdoorRestClient client{RestApiConfig{}};
        QSignalSpy failed{&client, &OutdoorRestClient::fetchFailed};

        client.fetchLatest();

        QCOMPARE(failed.count(), 1);
    }
};

QTEST_MAIN(OutdoorRestClient_test)
#include "OutdoorRestClient_test.moc"
