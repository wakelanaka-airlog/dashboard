#pragma once

#include <QDateTime>

struct ClimateHistoryPoint
{
    QDateTime time;
    double temperatureC = 0.0;
    int co2Ppm = 0;
    double humidityPct = 0.0;
};
