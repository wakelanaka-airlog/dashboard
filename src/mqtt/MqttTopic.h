#pragma once

#include <QString>

namespace MqttTopic
{
    QString roomFromStatusTopic(const QString& topic);
    QString roomFromMeasurementTopic(const QString& topic);
    QString roomFromCalibrationResultTopic(const QString& topic);

    // Topic the air-node subscribes to for CO2 calibration commands (see
    // air-node's AirNodeTopic::calibrationCommandTopic()). Empty if room is
    // empty or contains a topic separator/wildcard.
    QString calibrationCommandTopic(const QString& room);
}
