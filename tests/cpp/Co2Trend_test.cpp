#include <QTest>

#include "models/Co2Trend.h"

namespace
{
    const QDateTime kStart = QDateTime(QDate(2026, 12, 22), QTime(12, 0), QTimeZone::UTC);

    ClimateStation reading(int co2Ppm, int minutesAfterStart, bool online = true,
                           const QString& location = QStringLiteral("living_room"))
    {
        ClimateStation station;
        station.location = location;
        station.co2Ppm = co2Ppm;
        station.readingTime = kStart.addSecs(minutesAfterStart * 60);
        station.online = online;
        return station;
    }

    QString trendAfter(Co2Trend& trend, const QVector<ClimateStation>& readings)
    {
        QString result;
        for (const ClimateStation& station : readings)
            result = trend.apply({station}).first().co2Trend;
        return result;
    }
}

class Co2Trend_test : public QObject
{
    Q_OBJECT

private slots:
    void unknownUntilTenMinutesOfReadings()
    {
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(800, 0), reading(1200, 9)}), QString());
    }

    void risingWhenUpByAtLeast50PpmInTenMinutes()
    {
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(800, 0), reading(850, 10)}), QStringLiteral("rising"));
    }

    void fallingWhenDownByAtLeast50PpmInTenMinutes()
    {
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(1500, 0), reading(1450, 10)}), QStringLiteral("falling"));
    }

    void steadyWithinSensorJitter()
    {
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(800, 0), reading(849, 10)}), QStringLiteral("steady"));
        QCOMPARE(trendAfter(trend, {reading(800, 11), reading(751, 21)}), QStringLiteral("steady"));
    }

    void comparesWithTheNewestReadingAtLeastTenMinutesOlder()
    {
        // 10 min before 12:15 is 12:05 -> compared with 900, not with 600.
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(600, 0), reading(900, 5), reading(920, 15)}),
                 QStringLiteral("steady"));
    }

    void repeatedPollsOfTheSameReadingKeepTheTrend()
    {
        // /rooms/latest is polled every 20s, the node reads every 30s.
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(800, 0), reading(900, 10), reading(900, 10)}),
                 QStringLiteral("rising"));
    }

    void forgetsReadingsOlderThanItNeeds()
    {
        // A gap (node off for an hour) must not compare with old values.
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(500, 0), reading(1200, 60)}), QString());
    }

    void offlineStationShowsNoTrend()
    {
        Co2Trend trend;
        QCOMPARE(trendAfter(trend, {reading(800, 0), reading(900, 10, false)}), QString());
    }

    void tracksRoomsIndependently()
    {
        Co2Trend trend;
        trend.apply({reading(800, 0), reading(1500, 0, true, QStringLiteral("bedroom"))});

        const QVector<ClimateStation> result =
            trend.apply({reading(900, 10), reading(1400, 10, true, QStringLiteral("bedroom"))});

        QCOMPARE(result.at(0).co2Trend, QStringLiteral("rising"));
        QCOMPARE(result.at(1).co2Trend, QStringLiteral("falling"));
    }

    void forgetsRoomsMissingFromAnUpdate()
    {
        Co2Trend trend;
        trend.apply({reading(800, 0)});
        trend.apply({reading(500, 5, true, QStringLiteral("bedroom"))});

        QCOMPARE(trend.apply({reading(900, 10)}).first().co2Trend, QString());
    }

    void readingWithoutTimeShowsNoTrend()
    {
        Co2Trend trend;
        ClimateStation station = reading(800, 0);
        station.readingTime = {};
        QCOMPARE(trend.apply({station}).first().co2Trend, QString());
    }
};

QTEST_MAIN(Co2Trend_test)
#include "Co2Trend_test.moc"
