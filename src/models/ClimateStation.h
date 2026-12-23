#pragma once

#include <QDateTime>
#include <QString>

struct ClimateStation
{
    QString name;
    QString location;
    double temperatureC = 0.0;
    int co2Ppm = 0;
    int humidityPct = 0;
    bool online = true;
    QString lastSeenText;
    QDateTime readingTime; // when the node measured these values

    // "rising"/"falling"/"steady", "" if unknown - filled in by Co2Trend.
    QString co2Trend;

    // Humid-room ventilation advice, filled in by HumidityAdvice: "dries"
    // (outdoor air is drier), "humidOutside" (it isn't) or "". The absolute
    // humidities (g/m3) are 0 without advice.
    QString humidityAdvice;
    double indoorAbsoluteHumidity = 0.0;
    double outdoorAbsoluteHumidity = 0.0;

    // "Open a window" reminder, filled in by VentilationReminder.
    bool ventilationNeeded = false;
    bool ventilationUrgent = false;
    int ventilationMinutes = 0; // since the reminder turned on
};
