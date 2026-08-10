#pragma once

#include <QVector>

#include "ClimateHistoryPoint.h"

enum class HistoryMetric
{
    Temperature,
    Co2,
    Humidity,
};

namespace HistoryMetricUtil
{
    HistoryMetric fromIndex(int index);
}

struct HistoryMetricStats
{
    double min = 0.0;
    double max = 0.0;
    double avg = 0.0;
};

namespace ClimateHistoryStats
{
    HistoryMetricStats forMetric(HistoryMetric metric, const QVector<ClimateHistoryPoint>& points);
}
