#pragma once

#include <QDateTime>
#include <QMetaType>

// Outcome of an air-node's CO2 forced recalibration, as the node publishes it
// to wakelanaka-airlog/air-node/<room>/calibration.
struct CalibrationResult
{
    QDateTime time;
    int targetCo2Ppm = 0;
    bool success = false;
    // Correction the sensor applied; 0 when success is false.
    int correctionPpm = 0;
};

Q_DECLARE_METATYPE(CalibrationResult)
