#include <QTest>

#include "history/ClimateHistoryStats.h"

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
        QVector<ClimateHistoryPoint> points;
        points.append({QDateTime::currentDateTimeUtc(), 21.2, 800, 50.0});
        points.append({QDateTime::currentDateTimeUtc(), 25.6, 900, 55.0});
        points.append({QDateTime::currentDateTimeUtc(), 23.0, 700, 52.0});

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Temperature, points);
        QCOMPARE(stats.min, 21.2);
        QCOMPARE(stats.max, 25.6);
        QCOMPARE(stats.avg, (21.2 + 25.6 + 23.0) / 3);
    }

    void computesMinMaxAvgForCo2()
    {
        QVector<ClimateHistoryPoint> points;
        points.append({QDateTime::currentDateTimeUtc(), 21.2, 800, 50.0});
        points.append({QDateTime::currentDateTimeUtc(), 25.6, 900, 55.0});
        points.append({QDateTime::currentDateTimeUtc(), 23.0, 700, 52.0});

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Co2, points);
        QCOMPARE(stats.min, 700.0);
        QCOMPARE(stats.max, 900.0);
        QCOMPARE(stats.avg, 800.0);
    }

    void computesMinMaxAvgForHumidity()
    {
        QVector<ClimateHistoryPoint> points;
        points.append({QDateTime::currentDateTimeUtc(), 21.2, 800, 50.0});
        points.append({QDateTime::currentDateTimeUtc(), 25.6, 900, 55.0});
        points.append({QDateTime::currentDateTimeUtc(), 23.0, 700, 52.0});

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Humidity, points);
        QCOMPARE(stats.min, 50.0);
        QCOMPARE(stats.max, 55.0);
        QCOMPARE(stats.avg, (50.0 + 55.0 + 52.0) / 3);
    }

    void singlePointRangeUsesThatPointForAllStats()
    {
        QVector<ClimateHistoryPoint> points;
        points.append({QDateTime::currentDateTimeUtc(), 22.0, 650, 48.0});

        const HistoryMetricStats stats = ClimateHistoryStats::forMetric(HistoryMetric::Temperature, points);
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
