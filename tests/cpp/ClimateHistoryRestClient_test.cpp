#include <QTest>

#include "restapi/ClimateHistoryRestClient.h"

class ClimateHistoryRestClient_test : public QObject
{
    Q_OBJECT

private slots:
    void parsesRealRestapiTimestampFormat()
    {
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T18:10:01.817270Z", "co2_ppm": 712,
             "temperature_celsius": 23.1, "humidity_percent": 44.5}
        ])";

        const QVector<ClimateHistoryPoint> points = ClimateHistoryRestClient::parseHistoryResponse(json);

        QCOMPARE(points.size(), 1);
        QVERIFY(points.first().time.isValid());
        QCOMPARE(points.first().time.timeSpec(), Qt::UTC);
        QCOMPARE(points.first().time.date(), QDate(2026, 8, 9));
        QCOMPARE(points.first().time.time().hour(), 18);
        QCOMPARE(points.first().time.time().minute(), 10);
        QCOMPARE(points.first().time.time().second(), 1);
        QCOMPARE(points.first().temperatureC.avg, 23.1);
        QCOMPARE(points.first().co2Ppm.avg, 712.0);
        QCOMPARE(points.first().humidityPct.avg, 44.5);
    }

    void parsesBucketMinMaxAndSampleCount()
    {
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T18:10:00Z",
             "co2_ppm": 880, "co2_ppm_min": 500, "co2_ppm_max": 1600,
             "temperature_celsius": 21.5, "temperature_celsius_min": 20.0, "temperature_celsius_max": 23.5,
             "humidity_percent": 43.0, "humidity_percent_min": 40.0, "humidity_percent_max": 47.0,
             "sample_count": 3}
        ])";

        const QVector<ClimateHistoryPoint> points = ClimateHistoryRestClient::parseHistoryResponse(json);

        QCOMPARE(points.size(), 1);
        const ClimateHistoryPoint& point = points.first();
        QCOMPARE(point.co2Ppm.avg, 880.0);
        QCOMPARE(point.co2Ppm.min, 500.0);
        QCOMPARE(point.co2Ppm.max, 1600.0);
        QCOMPARE(point.temperatureC.min, 20.0);
        QCOMPARE(point.temperatureC.max, 23.5);
        QCOMPARE(point.humidityPct.min, 40.0);
        QCOMPARE(point.humidityPct.max, 47.0);
        QCOMPARE(point.sampleCount, 3);
    }

    void missingMinMaxFallsBackToTheAverage()
    {
        // A REST API from before min/max per bucket - the chart still works,
        // just without a band.
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T18:10:00Z", "co2_ppm": 712,
             "temperature_celsius": 23.1, "humidity_percent": 44.5}
        ])";

        const ClimateHistoryPoint point = ClimateHistoryRestClient::parseHistoryResponse(json).first();

        QCOMPARE(point.co2Ppm.min, 712.0);
        QCOMPARE(point.co2Ppm.max, 712.0);
        QCOMPARE(point.temperatureC.min, 23.1);
        QCOMPARE(point.temperatureC.max, 23.1);
        QCOMPARE(point.humidityPct.min, 44.5);
        QCOMPARE(point.humidityPct.max, 44.5);
        QCOMPARE(point.sampleCount, 1);
    }

    void parsesNumericUtcOffsetTimestampFormat()
    {
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T20:08:52.662280+02:00", "co2_ppm": 650,
             "temperature_celsius": 20.5, "humidity_percent": 45.0}
        ])";

        const QVector<ClimateHistoryPoint> points = ClimateHistoryRestClient::parseHistoryResponse(json);

        QCOMPARE(points.size(), 1);
        QVERIFY(points.first().time.isValid());
        QCOMPARE(points.first().time.toUTC().date(), QDate(2026, 8, 9));
        QCOMPARE(points.first().time.toUTC().time().hour(), 18);
        QCOMPARE(points.first().time.toUTC().time().minute(), 8);
        QCOMPARE(points.first().time.toUTC().time().second(), 52);
    }

    void parsesMultiplePointsInOrder()
    {
        const QByteArray json = R"([
            {"room": "living_room", "time": "2026-08-09T18:00:00Z", "co2_ppm": 700,
             "temperature_celsius": 22.0, "humidity_percent": 50.0},
            {"room": "living_room", "time": "2026-08-09T18:15:00Z", "co2_ppm": 710,
             "temperature_celsius": 22.5, "humidity_percent": 51.0}
        ])";

        const QVector<ClimateHistoryPoint> points = ClimateHistoryRestClient::parseHistoryResponse(json);

        QCOMPARE(points.size(), 2);
        QVERIFY(points.first().time < points.last().time);
    }

    void emptyArrayYieldsNoPoints()
    {
        QVERIFY(ClimateHistoryRestClient::parseHistoryResponse("[]").isEmpty());
    }

    void malformedJsonYieldsNoPoints()
    {
        QVERIFY(ClimateHistoryRestClient::parseHistoryResponse("not json").isEmpty());
        QVERIFY(ClimateHistoryRestClient::parseHistoryResponse("{}").isEmpty());
    }

    void entriesWithoutAValidTimeAreSkipped()
    {
        const QByteArray json = R"([{"room": "living_room", "co2_ppm": 700,
             "temperature_celsius": 22.0, "humidity_percent": 50.0}])";

        QVERIFY(ClimateHistoryRestClient::parseHistoryResponse(json).isEmpty());
    }
};

QTEST_MAIN(ClimateHistoryRestClient_test)
#include "ClimateHistoryRestClient_test.moc"
