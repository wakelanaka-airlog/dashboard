#include <QTest>

#include "history/HistoryValueAxis.h"

namespace
{
    ClimateHistoryPoint point(double temperatureC, double co2Ppm, double humidityPct)
    {
        return {QDateTime::fromMSecsSinceEpoch(0, QTimeZone::UTC), HistoryBucketValue::single(temperatureC),
                HistoryBucketValue::single(co2Ppm), HistoryBucketValue::single(humidityPct), 1};
    }
}

class HistoryValueAxis_test : public QObject
{
    Q_OBJECT

private slots:
    void co2KeepsDefaultCeilingOnNormalDays()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Co2, {point(21, 600, 50), point(21, 1250, 50)});

        QCOMPARE(range.min, 0.0);
        QCOMPARE(range.max, 1600.0); // above the 1400 ppm reference line, so it doesn't sit on the edge
    }

    void co2CeilingGrowsToShowPointsAboveDefault()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Co2, {point(21, 600, 50), point(21, 1530, 50)});

        QVERIFY(range.max > 1530.0);
        QCOMPARE(range.max, 1800.0);
    }

    void co2CeilingLeavesHeadroomAbovePeak()
    {
        // A peak exactly on the default ceiling would touch the chart's top edge.
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Co2, {point(21, 1600, 50)});

        QCOMPARE(range.max, 1800.0);
    }

    void co2CeilingHandlesVeryHighValues()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Co2, {point(21, 4870, 50)});

        QVERIFY(range.max > 4870.0);
        QCOMPARE(range.max, 5000.0); // 4870 + 100 headroom, rounded up to a 200 step
    }

    void co2WithoutDataUsesDefaultRange()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Co2, {});

        QCOMPARE(range.min, 0.0);
        QCOMPARE(range.max, 1600.0);
    }

    void temperatureFollowsTheDataWithASmallMargin()
    {
        // 21.2-25.6 C: margin max(10% of 4.4, 0.5) = 0.5, then whole degrees.
        const auto range =
            HistoryValueAxis::forMetric(HistoryMetric::Temperature, {point(21.2, 600, 50), point(25.6, 600, 50)});

        QCOMPARE(range.min, 20.0);
        QCOMPARE(range.max, 27.0);
    }

    void temperatureMarginGrowsWithTheSpan()
    {
        // 5-25 C: margin 10% of 20 = 2.
        const auto range =
            HistoryValueAxis::forMetric(HistoryMetric::Temperature, {point(5, 600, 50), point(25, 600, 50)});

        QCOMPARE(range.min, 3.0);
        QCOMPARE(range.max, 27.0);
    }

    void temperatureAxisUsesTrueExtremesNotAverages()
    {
        const QVector<ClimateHistoryPoint> points{
            {QDateTime::fromMSecsSinceEpoch(0, QTimeZone::UTC), {21.0, 17.2, 26.8},
             HistoryBucketValue::single(600), HistoryBucketValue::single(50), 20},
        };

        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Temperature, points);

        QCOMPARE(range.min, 16.0);
        QCOMPARE(range.max, 28.0);
    }

    void co2AxisUsesTrueMaximumNotAverage()
    {
        const QVector<ClimateHistoryPoint> points{
            {QDateTime::fromMSecsSinceEpoch(0, QTimeZone::UTC), HistoryBucketValue::single(21), {880, 500, 1600},
             HistoryBucketValue::single(50), 3},
        };

        QCOMPARE(HistoryValueAxis::forMetric(HistoryMetric::Co2, points).max, 1800.0);
    }

    void temperatureWithoutDataUsesDefaultRange()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Temperature, {});

        QCOMPARE(range.min, 10.0);
        QCOMPARE(range.max, 30.0);
    }

    void humidityAlwaysShowsFullPercentRange()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Humidity, {point(21, 600, 99.5)});

        QCOMPARE(range.min, 0.0);
        QCOMPARE(range.max, 100.0);
    }

    void tickIntervalIsARoundNumberGivingAboutSixSteps()
    {
        // 19-24 C: whole degrees, so every label is a real tick value.
        QCOMPARE(HistoryValueAxis::tickIntervalFor(19, 24), 1.0);
        QCOMPARE(HistoryValueAxis::tickIntervalFor(16, 28), 2.0);
        QCOMPARE(HistoryValueAxis::tickIntervalFor(0, 1600), 500.0);
        QCOMPARE(HistoryValueAxis::tickIntervalFor(0, 2200), 500.0);
        QCOMPARE(HistoryValueAxis::tickIntervalFor(0, 5200), 1000.0);
        QCOMPARE(HistoryValueAxis::tickIntervalFor(0, 100), 20.0);
    }

    void tickIntervalIsNeverBelowOneUnit()
    {
        // Labels are whole numbers - a 0.5 step would show "20" twice.
        QCOMPARE(HistoryValueAxis::tickIntervalFor(20, 22), 1.0);
        QCOMPARE(HistoryValueAxis::tickIntervalFor(20, 20), 1.0);
    }

    void rangeCarriesItsTickInterval()
    {
        const auto range = HistoryValueAxis::forMetric(HistoryMetric::Humidity, {});
        QCOMPARE(range.tickInterval, 20.0);
    }

    void forStatsMatchesForMetric()
    {
        // The controller computes the stats once and derives the axis from them.
        const QVector<ClimateHistoryPoint> points{point(-3.4, 420, 12), point(31.9, 2333, 88)};
        for (const auto metric : {HistoryMetric::Temperature, HistoryMetric::Co2, HistoryMetric::Humidity})
        {
            const auto expected = HistoryValueAxis::forMetric(metric, points);
            const auto actual =
                HistoryValueAxis::forStats(metric, ClimateHistoryStats::forMetric(metric, points), true);
            QCOMPARE(actual.min, expected.min);
            QCOMPARE(actual.max, expected.max);
            QCOMPARE(actual.tickInterval, expected.tickInterval);
        }
        QCOMPARE(HistoryValueAxis::forStats(HistoryMetric::Temperature, {}, false).min,
                 HistoryValueAxis::forMetric(HistoryMetric::Temperature, {}).min);
    }

    void everyPointLiesWithinTheRange()
    {
        const QVector<ClimateHistoryPoint> points{point(-3.4, 420, 12), point(31.9, 2333, 88)};
        for (const auto metric : {HistoryMetric::Temperature, HistoryMetric::Co2, HistoryMetric::Humidity})
        {
            const auto range = HistoryValueAxis::forMetric(metric, points);
            const auto stats = ClimateHistoryStats::forMetric(metric, points);
            QVERIFY(range.min < stats.min);
            QVERIFY(range.max > stats.max);
        }
    }
};

QTEST_MAIN(HistoryValueAxis_test)
#include "HistoryValueAxis_test.moc"
