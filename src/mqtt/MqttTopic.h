#pragma once

#include <QString>

namespace MqttTopic
{
    QString roomFromStatusTopic(const QString& topic);
    QString roomFromMeasurementTopic(const QString& topic);
}
