#include "MqttTopic.h"

#include <QStringList>

QString MqttTopic::roomFromStatusTopic(const QString& topic)
{
    const QStringList segments = topic.split(QLatin1Char('/'));
    if (segments.size() != 4)
        return {};
    if (segments.at(0) != QStringLiteral("wakelanaka-airlog"))
        return {};
    if (segments.at(1) != QStringLiteral("air-node"))
        return {};
    if (segments.at(3) != QStringLiteral("status"))
        return {};
    return segments.at(2);
}
