#pragma once

#include <chrono>

#include <QDateTime>
#include <QHash>
#include <QString>
#include <QVector>

#include "ClimateStation.h"

// Per-room CO2 trend for the tile's arrow: compares the newest reading with
// the newest one at least kWindow older. Stateful - it keeps each room's
// readings from the /rooms/latest polls (deduplicated by reading time), so a
// trend appears kWindow after the app starts.
class Co2Trend
{
public:
    static constexpr std::chrono::minutes kWindow{10};
    // Single SCD41 readings jitter +-10-20 ppm; a smaller change is "steady".
    static constexpr int kMinChangePpm = 50;

    // Fills each station's co2Trend: "rising", "falling", "steady", or ""
    // (not enough readings yet, no reading time, or offline - a stale value
    // has no trend). Rooms missing from `stations` are forgotten.
    QVector<ClimateStation> apply(QVector<ClimateStation> stations);

private:
    struct Sample
    {
        QDateTime time;
        int co2Ppm = 0;
    };

    QString trendFor(const QVector<Sample>& samples) const;

    QHash<QString, QVector<Sample>> m_samplesByRoom; // oldest first
};
