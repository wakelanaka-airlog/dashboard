#include <QTest>

#include "mqtt/MqttBrokerConfig.h"

class MqttBrokerConfig_test : public QObject
{
    Q_OBJECT

private slots:
    void cleanup()
    {
        qunsetenv("MQTT_BROKER_URL");
        qunsetenv("MQTT_USERNAME");
        qunsetenv("MQTT_PASSWORD");
    }

    void parseUrlAcceptsSchemeAndPort()
    {
        const auto config = MqttBrokerConfig::parseUrl(QStringLiteral("mqtt://192.168.1.10:1884"));
        QVERIFY(config.has_value());
        QCOMPARE(config->host, QStringLiteral("192.168.1.10"));
        QCOMPARE(config->port, quint16(1884));
    }

    void parseUrlAcceptsHostAndPortWithoutScheme()
    {
        const auto config = MqttBrokerConfig::parseUrl(QStringLiteral("192.168.1.10:1884"));
        QVERIFY(config.has_value());
        QCOMPARE(config->host, QStringLiteral("192.168.1.10"));
        QCOMPARE(config->port, quint16(1884));
    }

    void parseUrlDefaultsPortWhenMissing()
    {
        const auto config = MqttBrokerConfig::parseUrl(QStringLiteral("broker.local"));
        QVERIFY(config.has_value());
        QCOMPARE(config->host, QStringLiteral("broker.local"));
        QCOMPARE(config->port, quint16(1883));
    }

    void parseUrlRejectsEmptyString()
    {
        QVERIFY(!MqttBrokerConfig::parseUrl(QStringLiteral("")).has_value());
        QVERIFY(!MqttBrokerConfig::parseUrl(QStringLiteral("   ")).has_value());
    }

    void parseUrlRejectsUrlWithoutHost()
    {
        QVERIFY(!MqttBrokerConfig::parseUrl(QStringLiteral("mqtt://")).has_value());
    }

    void defaultConfigIsInvalidAndHasNoCredentials()
    {
        const MqttBrokerConfig config;
        QVERIFY(!config.isValid());
        QVERIFY(!config.hasCredentials());
    }

    void fromEnvironmentIsInvalidWhenUrlUnset()
    {
        const MqttBrokerConfig config = MqttBrokerConfig::fromEnvironment();
        QVERIFY(!config.isValid());
    }

    void fromEnvironmentReadsUrlAndCredentials()
    {
        qputenv("MQTT_BROKER_URL", "mqtt://192.168.1.10:1883");
        qputenv("MQTT_USERNAME", "dashboard");
        qputenv("MQTT_PASSWORD", "secret");

        const MqttBrokerConfig config = MqttBrokerConfig::fromEnvironment();
        QVERIFY(config.isValid());
        QCOMPARE(config.host, QStringLiteral("192.168.1.10"));
        QCOMPARE(config.port, quint16(1883));
        QVERIFY(config.hasCredentials());
        QCOMPARE(config.username, QStringLiteral("dashboard"));
        QCOMPARE(config.password, QStringLiteral("secret"));
    }

    void fromEnvironmentHasNoCredentialsWhenUsernameUnset()
    {
        qputenv("MQTT_BROKER_URL", "mqtt://192.168.1.10:1883");

        const MqttBrokerConfig config = MqttBrokerConfig::fromEnvironment();
        QVERIFY(config.isValid());
        QVERIFY(!config.hasCredentials());
    }
};

QTEST_MAIN(MqttBrokerConfig_test)
#include "MqttBrokerConfig_test.moc"
