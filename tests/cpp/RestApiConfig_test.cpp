#include <QTest>

#include "restapi/RestApiConfig.h"

class RestApiConfig_test : public QObject
{
    Q_OBJECT

private slots:
    void cleanup()
    {
        qunsetenv("RESTAPI_URL");
        qunsetenv("RESTAPI_API_KEY");
    }

    void defaultConfigIsInvalid()
    {
        const RestApiConfig config;
        QVERIFY(!config.isValid());
    }

    void fromEnvironmentIsInvalidWhenUrlUnset()
    {
        const RestApiConfig config = RestApiConfig::fromEnvironment();
        QVERIFY(!config.isValid());
    }

    void fromEnvironmentReadsUrlAndApiKey()
    {
        qputenv("RESTAPI_URL", "http://192.168.1.203:8000");
        qputenv("RESTAPI_API_KEY", "secret");

        const RestApiConfig config = RestApiConfig::fromEnvironment();
        QVERIFY(config.isValid());
        QCOMPARE(config.baseUrl, QStringLiteral("http://192.168.1.203:8000"));
        QCOMPARE(config.apiKey, QStringLiteral("secret"));
    }

    void fromEnvironmentStripsTrailingSlash()
    {
        qputenv("RESTAPI_URL", "http://192.168.1.203:8000/");

        const RestApiConfig config = RestApiConfig::fromEnvironment();
        QCOMPARE(config.baseUrl, QStringLiteral("http://192.168.1.203:8000"));
    }

    void fromEnvironmentAllowsMissingApiKey()
    {
        qputenv("RESTAPI_URL", "http://192.168.1.203:8000");

        const RestApiConfig config = RestApiConfig::fromEnvironment();
        QVERIFY(config.isValid());
        QVERIFY(config.apiKey.isEmpty());
    }
};

QTEST_MAIN(RestApiConfig_test)
#include "RestApiConfig_test.moc"
