#include <QTest>

#include "history/ClimateHistoryStats.h"

namespace
{
    // A bucket holding exactly one reading per metric.
    ClimateHistoryPoint reading(double temperatureC, double co2Ppm, double humidityPct)
    {
        return {QDateTime::currentDateTimeUtc(), HistoryBucketValue::single(temperatureC),
                HistoryBucketValue::single(co2Ppm), HistoryBucketValue::single(humidityPct), 1};
    }
}

class ClimateHistoryStats_test : public QObject
{
    Q_OBJECT

private slots:
    void emptyRangeYieldsZero()
    {
        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Temperature, {});
        QCOMPARE(stats.min, 0.0);
        QCOMPARE(stats.max, 0.0);
        QCOMPARE(stats.avg, 0.0);
    }

    void computesMinMaxAvgForTemperature()
    {
        const QVector<ClimateHistoryPoint> points{reading(21.2, 800, 50.0), reading(25.6, 900, 55.0),
                                                  reading(23.0, 700, 52.0)};

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Temperature, points);
        QCOMPARE(stats.min, 21.2);
        QCOMPARE(stats.max, 25.6);
        QCOMPARE(stats.avg, (21.2 + 25.6 + 23.0) / 3);
    }

    void computesMinMaxAvgForCo2()
    {
        const QVector<ClimateHistoryPoint> points{reading(21.2, 800, 50.0), reading(25.6, 900, 55.0),
                                                  reading(23.0, 700, 52.0)};

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Co2, points);
        QCOMPARE(stats.min, 700.0);
        QCOMPARE(stats.max, 900.0);
        QCOMPARE(stats.avg, 800.0);
    }

    void computesMinMaxAvgForHumidity()
    {
        const QVector<ClimateHistoryPoint> points{reading(21.2, 800, 50.0), reading(25.6, 900, 55.0),
                                                  reading(23.0, 700, 52.0)};

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Humidity, points);
        QCOMPARE(stats.min, 50.0);
        QCOMPARE(stats.max, 55.0);
        QCOMPARE(stats.avg, (50.0 + 55.0 + 52.0) / 3);
    }

    void minAndMaxAreTheTrueExtremesNotBucketAverages()
    {
        // Peak of 1600 ppm inside a bucket averaging 880 ppm.
        const QVector<ClimateHistoryPoint> points{
            {QDateTime::currentDateTimeUtc(), HistoryBucketValue::single(21), {880, 500, 1600},
             HistoryBucketValue::single(40), 3},
            {QDateTime::currentDateTimeUtc(), HistoryBucketValue::single(21), {700, 650, 760},
             HistoryBucketValue::single(40), 3},
        };

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Co2, points);
        QCOMPARE(stats.min, 500.0);
        QCOMPARE(stats.max, 1600.0);
    }

    void averageIsWeightedByReadingsPerBucket()
    {
        // 9 readings averaging 600, then a gap-shortened bucket of 1 reading at 1200:
        // the mean of all 10 readings is 660, not the bucket mean 900.
        const QVector<ClimateHistoryPoint> points{
            {QDateTime::currentDateTimeUtc(), HistoryBucketValue::single(21), {600, 600, 600},
             HistoryBucketValue::single(40), 9},
            {QDateTime::currentDateTimeUtc(), HistoryBucketValue::single(21), {1200, 1200, 1200},
             HistoryBucketValue::single(40), 1},
        };

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Co2, points);
        QCOMPARE(stats.avg, 660.0);
    }

    void singlePointRangeUsesThatPointForAllStats()
    {
        const HistoryMetricStats stats =
            ClimateHistoryStats::forMetric(HistoryMetric::Temperature, {reading(22.0, 650, 48.0)});
        QCOMPARE(stats.min, 22.0);
        QCOMPARE(stats.max, 22.0);
        QCOMPARE(stats.avg, 22.0);
    }

    void fromIndexMapsZeroToTwoInMockupTabOrder()
    {
        QCOMPARE(HistoryMetricUtil::fromIndex(0), HistoryMetric::Temperature);
        QCOMPARE(HistoryMetricUtil::fromIndex(1), HistoryMetric::Co2);
        QCOMPARE(HistoryMetricUtil::fromIndex(2), HistoryMetric::Humidity);
    }
};

QTEST_MAIN(ClimateHistoryStats_test)
#include "ClimateHistoryStats_test.moc"
