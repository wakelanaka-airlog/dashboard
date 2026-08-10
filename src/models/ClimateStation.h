#pragma once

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
};
