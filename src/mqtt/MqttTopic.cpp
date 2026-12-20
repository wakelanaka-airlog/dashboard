#include "MqttTopic.h"

#include <QStringList>

namespace
{
    QString roomFromAirNodeTopic(const QString& topic, const QString& expectedSuffix)
    {
        const QStringList segments = topic.split(QLatin1Char('/'));
        if (segments.size() != 4)
            return {};
        if (segments.at(0) != QStringLiteral("wakelanaka-airlog"))
            return {};
        if (segments.at(1) != QStringLiteral("air-node"))
            return {};
        if (segments.at(3) != expectedSuffix)
            return {};
        return segments.at(2);
    }
}

QString MqttTopic::roomFromStatusTopic(const QString& topic)
{
    return roomFromAirNodeTopic(topic, QStringLiteral("status"));
}

QString MqttTopic::roomFromMeasurementTopic(const QString& topic)
{
    return roomFromAirNodeTopic(topic, QStringLiteral("measurement"));
}

QString MqttTopic::roomFromCalibrationResultTopic(const QString& topic)
{
    return roomFromAirNodeTopic(topic, QStringLiteral("calibration"));
}

QString MqttTopic::calibrationCommandTopic(const QString& room)
{
    if (room.isEmpty() || room.contains(QLatin1Char('/')) || room.contains(QLatin1Char('+')) ||
        room.contains(QLatin1Char('#')))
        return {};
    return QStringLiteral("wakelanaka-airlog/air-node/%1/command/calibrate").arg(room);
}
