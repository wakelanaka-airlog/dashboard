#pragma once

#include <QString>

// Sends a calibration command to an air-node. Implemented by
// MqttConnectionMonitor; faked in CalibrationController's tests.
class CalibrationCommandSender
{
public:
    virtual ~CalibrationCommandSender() = default;

    virtual bool sendCalibrationCommand(const QString& room, int targetCo2Ppm) = 0;
};
