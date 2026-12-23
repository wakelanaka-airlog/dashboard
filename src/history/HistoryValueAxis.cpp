#include "HistoryValueAxis.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Temperature: a margin of 10% of the data's span (at least 0.5 C) so the
    // band doesn't touch the chart's edges, then rounded out to whole degrees.
    constexpr double kTemperatureMarginFraction = 0.1;
    constexpr double kMinimumTemperatureMarginC = 0.5;
    constexpr ValueAxisRange kDefaultTemperatureRange{10.0, 30.0};
    // Relative humidity can't leave 0-100 %, so its full range is always shown.
    constexpr ValueAxisRange kHumidityRange{0.0, 100.0};

    constexpr double kTargetTickSteps = 6.0;
    constexpr double kMinimumTickInterval = 1.0; // axis labels are whole numbers

    ValueAxisRange rangeFor(const HistoryMetric metric, const HistoryMetricStats& stats, const bool hasData)
    {
        switch (metric)
        {
        case HistoryMetric::Temperature:
            {
                if (!hasData)
                    return kDefaultTemperatureRange;
                const double margin =
                    std::max((stats.max - stats.min) * kTemperatureMarginFraction, kMinimumTemperatureMarginC);
                return {std::floor(stats.min - margin), std::ceil(stats.max + margin)};
            }
        case HistoryMetric::Co2:
            {
                const double neededCeiling =
                    std::ceil((stats.max + HistoryValueAxis::kCo2HeadroomPpm) / HistoryValueAxis::kCo2CeilingStepPpm)
                    * HistoryValueAxis::kCo2CeilingStepPpm;
                return {0.0, std::max(HistoryValueAxis::kDefaultCo2CeilingPpm, neededCeiling)};
            }
        case HistoryMetric::Humidity:
            return kHumidityRange;
        }
        return kHumidityRange;
    }
}

double HistoryValueAxis::tickIntervalFor(const double min, const double max)
{
    const double rawStep = (max - min) / kTargetTickSteps;
    if (rawStep <= kMinimumTickInterval)
        return kMinimumTickInterval;

    const double magnitude = std::pow(10.0, std::floor(std::log10(rawStep)));
    for (const double multiple : {1.0, 2.0, 5.0})
    {
        if (multiple * magnitude >= rawStep)
            return multiple * magnitude;
    }
    return 10.0 * magnitude;
}

ValueAxisRange HistoryValueAxis::forMetric(const HistoryMetric metric, const QVector<ClimateHistoryPoint>& points)
{
    return forStats(metric, ClimateHistoryStats::forMetric(metric, points), !points.isEmpty());
}

ValueAxisRange HistoryValueAxis::forStats(const HistoryMetric metric, const HistoryMetricStats& stats,
                                          const bool hasData)
{
    ValueAxisRange range = rangeFor(metric, stats, hasData);
    range.tickInterval = tickIntervalFor(range.min, range.max);
    return range;
}
