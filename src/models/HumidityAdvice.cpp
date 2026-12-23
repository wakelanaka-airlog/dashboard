#include "HumidityAdvice.h"

#include <cmath>

#include <QSet>

double HumidityAdvice::absoluteHumidityGm3(const double temperatureC, const double relativeHumidityPct)
{
    const double saturationHpa = 6.112 * std::exp(17.67 * temperatureC / (temperatureC + 243.5));
    return saturationHpa * relativeHumidityPct * 2.1674 / (273.15 + temperatureC);
}

QVector<ClimateStation> HumidityAdvice::apply(QVector<ClimateStation> stations,
                                              const std::optional<OutdoorWeather>& outdoor)
{
    QSet<QString> present;
    for (ClimateStation& station : stations)
    {
        present.insert(station.location);
        station.humidityAdvice.clear();
        station.indoorAbsoluteHumidity = 0.0;
        station.outdoorAbsoluteHumidity = 0.0;
        if (!station.online)
            continue; // stale value - keep the state, show nothing

        bool& humid = m_humidByRoom[station.location];
        if (station.humidityPct > kOnPct)
            humid = true;
        else if (station.humidityPct < kOffPct)
            humid = false;

        if (!humid || !outdoor)
            continue;

        station.indoorAbsoluteHumidity = absoluteHumidityGm3(station.temperatureC, station.humidityPct);
        station.outdoorAbsoluteHumidity = absoluteHumidityGm3(outdoor->temperatureC, outdoor->humidityPct);
        station.humidityAdvice = station.outdoorAbsoluteHumidity <= station.indoorAbsoluteHumidity - kMinDifferenceGm3
                                     ? QStringLiteral("dries")
                                     : QStringLiteral("humidOutside");
    }

    for (auto it = m_humidByRoom.begin(); it != m_humidByRoom.end();)
        it = present.contains(it.key()) ? std::next(it) : m_humidByRoom.erase(it);

    return stations;
}
