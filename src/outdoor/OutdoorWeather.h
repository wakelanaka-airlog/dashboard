#pragma once

#include <chrono>

#include <QDateTime>

// The hub's latest outdoor reading (GET /outdoor/latest, from Open-Meteo).
struct OutdoorWeather
{
    QDateTime time;
    double temperatureC = 0.0;
    double humidityPct = 0.0;
    int weatherCode = 0; // WMO weather interpretation code
    bool isDay = true;

    // The hub stores a reading every 15 min; one this old means it stopped.
    static constexpr std::chrono::minutes kMaxAge{90};

    bool isFresh(const QDateTime& now) const
    {
        return time.isValid() && time.secsTo(now) <= std::chrono::seconds(kMaxAge).count();
    }
};
