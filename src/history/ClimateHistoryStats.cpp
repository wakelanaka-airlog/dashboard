#include "ClimateHistoryStats.h"

#include <algorithm>
#include <numeric>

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
    double valueOf(const HistoryMetric metric, const ClimateHistoryPoint& point)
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
        return 0.0;
    }
}

HistoryMetricStats ClimateHistoryStats::forMetric(HistoryMetric metric, const QVector<ClimateHistoryPoint>& points)
{
    if (points.isEmpty())
        return {};

    auto compare = [metric](const ClimateHistoryPoint& a, const ClimateHistoryPoint& b)
    {
        return valueOf(metric, a) < valueOf(metric, b);
    };
    const double min = valueOf(metric, *std::min_element(points.cbegin(), points.cend(), compare));
    const double max = valueOf(metric, *std::max_element(points.cbegin(), points.cend(), compare));
    const double sum = std::accumulate(points.cbegin(), points.cend(), 0.0,
                                       [metric](double acc, const ClimateHistoryPoint& p)
                                       {
                                           return acc + valueOf(metric, p);
                                       });
    return {min, max, sum / points.size()};
}
