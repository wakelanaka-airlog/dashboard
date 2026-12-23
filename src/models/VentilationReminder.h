#pragma once

#include <QDateTime>
#include <QHash>
#include <QString>
#include <QVector>

#include "ClimateStation.h"
#include "Co2Thresholds.h"

// Per-room "open a window" reminder from the live CO2 value. Stateful: it
// turns on at kOnPpm and only off again below kOffPpm, so readings jittering
// around the threshold don't make it flicker, and it remembers since when it
// has been on.
class VentilationReminder
{
public:
    static constexpr int kOnPpm = Co2Thresholds::kWarnPpm;
    static constexpr int kOffPpm = Co2Thresholds::kVentilationOffPpm;
    static constexpr int kUrgentPpm = Co2Thresholds::kAlarmPpm;

    // Fills each station's ventilation* fields. Offline stations never show
    // the reminder (stale value) but keep its start time, so a short outage
    // doesn't reset the duration. Rooms missing from `stations` are forgotten.
    QVector<ClimateStation> apply(QVector<ClimateStation> stations, const QDateTime& now);

private:
    QHash<QString, QDateTime> m_onSince; // location -> when the reminder turned on
};
