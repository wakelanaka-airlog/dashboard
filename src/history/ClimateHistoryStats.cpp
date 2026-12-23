#include "ClimateHistoryStats.h"

#include <algorithm>

HistoryMetric HistoryMetricUtil::fromIndex(int index)
{
    switch (index)
    {
    case 0:
        return HistoryMetric::Temperature;
    case 1:
        return HistoryMetric::Co2;
    default:
        return HistoryMetric::Humidity;
    }
}

namespace
{
    HistoryBucketValue valueOf(const HistoryMetric metric, const ClimateHistoryPoint& point)
    {
        switch (metric)
        {
        case HistoryMetric::Temperature:
            return point.temperatureC;
        case HistoryMetric::Co2:
            return point.co2Ppm;
        case HistoryMetric::Humidity:
            return point.humidityPct;
        }
        return {};
    }
}

HistoryMetricStats ClimateHistoryStats::forMetric(HistoryMetric metric, const QVector<ClimateHistoryPoint>& points)
{
    if (points.isEmpty())
        return {};

    // Min/max are the true extremes of the raw readings (each bucket's own
    // min/max), the average is the mean over all readings: each bucket's
    // average weighted by how many readings it holds.
    HistoryMetricStats stats{valueOf(metric, points.first()).min, valueOf(metric, points.first()).max, 0.0};
    double weightedSum = 0.0;
    qint64 readings = 0;
    for (const ClimateHistoryPoint& point : points)
    {
        const HistoryBucketValue value = valueOf(metric, point);
        const int weight = std::max(1, point.sampleCount);
        stats.min = std::min(stats.min, value.min);
        stats.max = std::max(stats.max, value.max);
        weightedSum += value.avg * weight;
        readings += weight;
    }
    stats.avg = weightedSum / static_cast<double>(readings);
    return stats;
}
