#pragma once

#include <optional>

#include <QHash>
#include <QString>
#include <QVector>

#include "ClimateStation.h"
#include "HumidityThresholds.h"
#include "outdoor/OutdoorWeather.h"

// Per-room advice for a humid room (> kOnPct), comparing *absolute* humidity:
// cold air at 90 % RH holds far less water than a warm room at 60 %, so
// relative humidity alone can't tell whether ventilating dries the room.
// Stateful only for the on/off hysteresis.
class HumidityAdvice
{
public:
    static constexpr int kOnPct = HumidityThresholds::kHumidPct;
    static constexpr int kOffPct = HumidityThresholds::kAdviceOffPct;
    // Outdoor air must be at least this much drier to make a difference.
    static constexpr double kMinDifferenceGm3 = 1.0;

    // Water vapour in g/m3 (Magnus formula).
    static double absoluteHumidityGm3(double temperatureC, double relativeHumidityPct);

    // Fills humidityAdvice ("dries", "humidOutside" or "") and both absolute
    // humidities. No advice without (fresh) outdoor data or for offline
    // stations; rooms missing from `stations` are forgotten.
    QVector<ClimateStation> apply(QVector<ClimateStation> stations, const std::optional<OutdoorWeather>& outdoor);

private:
    QHash<QString, bool> m_humidByRoom;
};
