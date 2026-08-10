#pragma once

#include <optional>

#include <QString>

struct MqttBrokerConfig
{
    QString host;
    quint16 port = 1883;
    QString username;
    QString password;

    bool isValid() const { return !host.isEmpty(); }
    bool hasCredentials() const { return !username.isEmpty(); }

    static std::optional<MqttBrokerConfig> parseUrl(const QString& url);
    static MqttBrokerConfig fromEnvironment();
};
