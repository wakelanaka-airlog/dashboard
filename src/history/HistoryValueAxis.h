#pragma once

#include <QVector>

#include "ClimateHistoryPoint.h"
#include "ClimateHistoryStats.h"
#include "models/Co2Thresholds.h"

struct ValueAxisRange
{
    double min = 0.0;
    double max = 0.0;
    double tickInterval = 1.0; // gridline/label spacing, ticks anchored at 0
};

// Y axis range of the history chart, so every plotted point is visible.
namespace HistoryValueAxis
{
    // CO2 axis ceiling on a normal day: one step above the warn reference
    // line (Co2Thresholds::kWarnPpm, 1400), so that line doesn't sit on the
    // top edge. Data above it raises the ceiling in kCo2CeilingStepPpm steps,
    // always leaving at least kCo2HeadroomPpm above the highest point.
    constexpr double kCo2CeilingStepPpm = 200.0;
    constexpr double kDefaultCo2CeilingPpm = Co2Thresholds::kWarnPpm + kCo2CeilingStepPpm;
    constexpr double kCo2HeadroomPpm = 100.0;

    ValueAxisRange forMetric(HistoryMetric metric, const QVector<ClimateHistoryPoint>& points);

    // Same as forMetric(), from already computed stats - hasData is false for
    // an empty range (stats are then all zero).
    ValueAxisRange forStats(HistoryMetric metric, const HistoryMetricStats& stats, bool hasData);

    // Round tick spacing (1, 2 or 5 x 10^n, at least 1) giving about six
    // steps across [min, max], so each whole-number label sits exactly on
    // its tick - a fixed tick count put labels on values like 20.25.
    double tickIntervalFor(double min, double max);
}
