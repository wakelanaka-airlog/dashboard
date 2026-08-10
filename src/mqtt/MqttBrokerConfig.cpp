#include "MqttBrokerConfig.h"

#include <QUrl>

namespace
{
    constexpr quint16 kDefaultPort = 1883;
}

std::optional<MqttBrokerConfig> MqttBrokerConfig::parseUrl(const QString& url)
{
    const QString trimmed = url.trimmed();
    if (trimmed.isEmpty())
        return std::nullopt;

    const QUrl parsed = trimmed.contains(QStringLiteral("://"))
                            ? QUrl(trimmed)
                            : QUrl(QStringLiteral("mqtt://") + trimmed);

    if (!parsed.isValid() || parsed.host().isEmpty())
        return std::nullopt;

    MqttBrokerConfig config;
    config.host = parsed.host();
    config.port = parsed.port() > 0 ? static_cast<quint16>(parsed.port()) : kDefaultPort;
    return config;
}

MqttBrokerConfig MqttBrokerConfig::fromEnvironment()
{
    MqttBrokerConfig config;
    if (const auto parsed = parseUrl(qEnvironmentVariable("MQTT_BROKER_URL")))
        config = *parsed;

    config.username = qEnvironmentVariable("MQTT_USERNAME");
    config.password = qEnvironmentVariable("MQTT_PASSWORD");
    return config;
}
